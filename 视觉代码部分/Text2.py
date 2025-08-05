#!/usr/bin/env python3
# Unified_Detector_serial.py
# Raspberry Pi — OpenCV视觉处理 + 串口通信（包头0xFF, 包尾0xFE）
# 新增：当 STM32 发送 FF 03 FE（控制字节=3）时安全退出

import cv2
import numpy as np
import serial
from collections import Counter

SERIAL_PORT = "/dev/ttyS0"   # 或 /dev/serial0
BAUD_RATE   = 9600
CAM_ID      = 0

COLOR_IDS = {'red': 1, 'green': 2, 'blue': 3, 'black': 4}

COLOR_RANGES = {
    'red' :  ([0, 100, 100], [10, 255, 255]),
    'red2':  ([160, 100, 100], [180, 255, 255]),
    'green': ([40,  50,  50], [80,  255, 255]),
    'blue':  ([92,  55,  26], [130, 255, 255]),
    'black': ([0,   0,   0],  [180, 85,  64]),
}

# ─────────────────────────────────────────────
def make_packet(mode: int, data: list[int]) -> bytes:
    """0xFF + mode + (每个数据16位LE) + 0xFE"""
    pkt = bytearray([0xFF, mode])
    for v in data:
        v = max(0, min(v, 0xFFFF))
        pkt += bytes([v & 0xFF, v >> 8])
    pkt.append(0xFE)
    return bytes(pkt)

def read_command(ser: serial.Serial) -> int:
    """
    阻塞读取完整指令包:
      0xFF <mode> 0xFE
    返回 mode (int)。若读取失败继续等待。
    """
    while True:
        if ser.read() == b'\xFF':
            mode = ser.read()          # 控制字节
            if not mode:
                continue
            if ser.read() == b'\xFE':  # 帧尾
                return mode[0]

# ─────────────────────────────────────────────
def detect_circle(frame):
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    blur = cv2.GaussianBlur(gray, (9, 9), 2)
    th   = cv2.adaptiveThreshold(blur, 255,
                                 cv2.ADAPTIVE_THRESH_GAUSSIAN_C,
                                 cv2.THRESH_BINARY_INV, 11, 2)
    edge = cv2.Canny(th, 50, 150)
    edge = cv2.morphologyEx(edge, cv2.MORPH_CLOSE, np.ones((3, 3), np.uint8))
    cnts, _ = cv2.findContours(edge, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

    best = None
    for c in cnts:
        if len(c) < 30:
            continue
        peri = cv2.arcLength(c, True)
        area = cv2.contourArea(c)
        if peri == 0:
            continue
        circ = 4 * np.pi * area / (peri**2)
        if 0.7 < circ < 1.3:
            (x, y), r = cv2.minEnclosingCircle(c)
            if best is None or r > best[2]:
                best = (int(x), int(y), int(r))
    return best

def detect_color(frame):
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
    cand = []
    for name, (lo, hi) in COLOR_RANGES.items():
        mask = cv2.inRange(hsv, np.array(lo, np.uint8), np.array(hi, np.uint8))
        k    = np.ones((5,5), np.uint8)
        mask = cv2.morphologyEx(mask, cv2.MORPH_OPEN,  k)
        mask = cv2.morphologyEx(mask, cv2.MORPH_CLOSE, k)
        cnts, _ = cv2.findContours(mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
        for c in cnts:
            area = cv2.contourArea(c)
            if area < 500:
                continue
            peri = cv2.arcLength(c, True)
            circ = 4 * np.pi * area / (peri**2) if peri else 0
            if circ < 0.6:
                continue
            M  = cv2.moments(c)
            cx = int(M["m10"]/M["m00"]) if M["m00"] else 0
            cy = int(M["m01"]/M["m00"]) if M["m00"] else 0
            cand.append((area, name, cx, cy))

    if not cand:
        return None
    _, name, cx, cy = max(cand, key=lambda x: x[0])
    key = 'red' if name in ('red', 'red2') else name
    cid = COLOR_IDS.get(key, 0)
    return key, cid, cx, cy

# ─────────────────────────────────────────────
def handle_circle(cap, ser):
    centers = []
    while len(centers) < 20:
        ok, frame = cap.read()
        if not ok:
            continue
        res = detect_circle(frame)
        if res:
            x, y, _ = res
            centers.append((x, y))
    ax = sum(c[0] for c in centers)//len(centers)
    ay = sum(c[1] for c in centers)//len(centers)
    ser.write(make_packet(0x01, [ax, ay]))
    ser.flush()

def handle_color(cap, ser):
    counts = Counter()
    recs   = []
    while len(recs) < 15:
        ok, frame = cap.read()
        if not ok:
            continue
        res = detect_color(frame)
        if res:
            _, cid, x, y = res
            counts[cid] += 1
            recs.append((cid, x, y))
    if not recs:
        ser.write(make_packet(0x02, [0,0,0]))
        return
    major = counts.most_common(1)[0][0]
    for cid, x, y in reversed(recs):
        if cid == major:
            ser.write(make_packet(0x02, [cid, x, y]))
            ser.flush()
            return

# ─────────────────────────────────────────────
def main():
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.1)
    cap = cv2.VideoCapture(CAM_ID)
    cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
    cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)
    if not cap.isOpened():
        raise RuntimeError("无法打开摄像头")

    print("▶ 等待 STM32 指令... (01=Circle, 02=Color, 03=Exit)")

    try:
        while True:
            mode = read_command(ser)

            # === 新增退出逻辑 ===
            if mode == 0x03:
                print("收到退出指令 0x03 → 程序即将结束")
                break

            if mode == 0x01:
                handle_circle(cap, ser)
            elif mode == 0x02:
                handle_color(cap, ser)
            # 其余模式可在此扩展
    except KeyboardInterrupt:
        print("已被键盘中断")
    finally:
        cap.release()
        ser.close()
        print("资源已释放，脚本退出")

# ─────────────────────────────────────────────
if __name__ == "__main__":
    main()