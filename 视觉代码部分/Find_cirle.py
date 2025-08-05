import cv2
import numpy as np


def stable_circle_detection():
    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("无法打开摄像头")
        return

    # 设置摄像头参数
    cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
    cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

    # 创建稳定检测的缓冲区
    circle_buffer = []
    buffer_size = 5

    while True:
        ret, frame = cap.read()
        if not ret:
            print("无法获取帧")
            break

        # 1. 预处理
        gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
        blurred = cv2.GaussianBlur(gray, (9, 9), 2)

        # 2. 自适应二值化 - 比固定阈值更鲁棒
        binary = cv2.adaptiveThreshold(blurred, 255,
                                       cv2.ADAPTIVE_THRESH_GAUSSIAN_C,
                                       cv2.THRESH_BINARY_INV, 11, 2)

        # 3. 边缘检测（比霍夫变换更精确）
        edges = cv2.Canny(binary, 50, 150)

        # 4. 形态学操作增强边缘连续性
        kernel = np.ones((3, 3), np.uint8)
        edges = cv2.morphologyEx(edges, cv2.MORPH_CLOSE, kernel)

        # 5. 轮廓检测替代霍夫变换
        contours, _ = cv2.findContours(edges, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

        # 6. 筛选圆形轮廓
        circles = []
        for cnt in contours:
            if len(cnt) < 30:  # 忽略小轮廓
                continue

            # 计算轮廓的圆形度
            perimeter = cv2.arcLength(cnt, True)
            area = cv2.contourArea(cnt)
            circularity = 4 * np.pi * area / (perimeter * perimeter)

            if 0.7 < circularity < 1.3:  # 接近1表示更接近圆形
                (x, y), radius = cv2.minEnclosingCircle(cnt)
                circles.append((int(x), int(y), int(radius)))

        # 7. 选择最佳圆并稳定输出
        if circles:
            # 按半径排序选择最大的圆
            circles.sort(key=lambda x: x[2], reverse=True)
            main_circle = circles[0]

            # 使用缓冲区平滑结果
            circle_buffer.append(main_circle)
            if len(circle_buffer) > buffer_size:
                circle_buffer.pop(0)

            # 计算缓冲区的平均值
            avg_x = int(np.mean([c[0] for c in circle_buffer]))
            avg_y = int(np.mean([c[1] for c in circle_buffer]))
            avg_r = int(np.mean([c[2] for c in circle_buffer]))

            # 绘制稳定的圆
            cv2.circle(frame, (avg_x, avg_y), avg_r, (0, 255, 0), 3)
            cv2.circle(frame, (avg_x, avg_y), 2, (0, 0, 255), 5)

            # 显示信息
            info = f"Stable Circle: ({avg_x}, {avg_y}) R: {avg_r}"
            cv2.putText(frame, info, (20, 30),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.7, (255, 255, 0), 2)

        # 显示处理过程（调试用）
        debug = np.hstack([binary, edges])
        cv2.imshow('Processing', debug)
        cv2.imshow('Circle Detection', frame)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()


if __name__ == "__main__":
    stable_circle_detection()
