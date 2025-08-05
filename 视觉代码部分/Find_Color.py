import cv2
import numpy as np


def detect_colors_no_white():
    cap = cv2.VideoCapture(0)
    if not cap.isOpened():
        print("无法打开摄像头")
        return

    # 设置摄像头分辨率
    cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
    cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

    # 定义颜色范围 (HSV色彩空间) - 已移除白色
    color_ranges = {
        'red': ([0, 100, 100], [10, 255, 255], (0, 0, 255)),  # 红色范围1
        'red2': ([160, 100, 100], [180, 255, 255], (0, 0, 255)),  # 红色范围2
        'blue': ([92, 55, 26], [180, 255, 229], (255, 0, 0)),  # 蓝色
        'green': ([40, 50, 50], [80, 255, 255], (0, 255, 0)),  # 绿色
        'black': ([0, 0, 0], [180, 85, 64], (0, 0, 0))  # 黑色
    }

    # 创建调参窗口
    cv2.namedWindow('Adjustments')
    cv2.createTrackbar('Black Max V', 'Adjustments', 50, 255, lambda x: None)

    while True:
        ret, frame = cap.read()
        if not ret:
            print("无法获取帧")
            break

        # 转换为HSV色彩空间
        hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)

        # 动态获取黑色阈值
        black_max_v = cv2.getTrackbarPos('Black Max V', 'Adjustments')
        color_ranges['black'] = ([0, 0, 0], [180, 255, black_max_v], (0, 0, 0))

        # 检测每种颜色
        detected_objects = []

        for color_name, (lower, upper, bgr_color) in color_ranges.items():
            # 创建颜色掩膜
            lower = np.array(lower, dtype=np.uint8)
            upper = np.array(upper, dtype=np.uint8)
            mask = cv2.inRange(hsv, lower, upper)

            # 形态学操作去除噪声
            kernel = np.ones((5, 5), np.uint8)
            mask = cv2.morphologyEx(mask, cv2.MORPH_OPEN, kernel)
            mask = cv2.morphologyEx(mask, cv2.MORPH_CLOSE, kernel)

            # 查找轮廓
            contours, _ = cv2.findContours(mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

            # 处理找到的轮廓
            for cnt in contours:
                area = cv2.contourArea(cnt)
                if area > 500:  # 忽略小面积区域
                    x, y, w, h = cv2.boundingRect(cnt)

                    # 计算轮廓的中心位置
                    M = cv2.moments(cnt)
                    if M["m00"] != 0:
                        cX = int(M["m10"] / M["m00"])
                        cY = int(M["m01"] / M["m00"])
                    else:
                        cX, cY = x + w // 2, y + h // 2

                    # 计算圆形度过滤非圆形物体
                    perimeter = cv2.arcLength(cnt, True)
                    circularity = 4 * np.pi * area / (perimeter ** 2) if perimeter > 0 else 0

                    if circularity > 0.6:  # 只保留较圆的物体
                        detected_objects.append({
                            'color': color_name,
                            'position': (cX, cY),
                            'size': (w, h),
                            'contour': cnt,
                            'bgr_color': bgr_color,
                            'area': area
                        })

        # 合并红色范围1和范围2的结果
        red_objects = [obj for obj in detected_objects if obj['color'] in ['red', 'red2']]
        other_objects = [obj for obj in detected_objects if obj['color'] not in ['red', 'red2']]
        detected_objects = red_objects + other_objects

        # 绘制检测结果
        for obj in detected_objects:
            # 绘制轮廓
            cv2.drawContours(frame, [obj['contour']], -1, obj['bgr_color'], 2)

            # 绘制中心点和文字标签
            cv2.circle(frame, obj['position'], 5, (0, 0, 0), -1)
            label = f"{obj['color']} ({obj['position'][0]}, {obj['position'][1]})"
            cv2.putText(frame, label,
                        (obj['position'][0] - 50, obj['position'][1] - 20),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 2)

            # 显示面积信息
            cv2.putText(frame, f"Area: {obj['area']}",
                        (obj['position'][0] - 50, obj['position'][1] + 20),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)

        # 显示结果
        cv2.imshow('Color Detection (No White)', frame)

        # 按'q'键退出
        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    cap.release()
    cv2.destroyAllWindows()


if __name__ == "__main__":
    detect_colors_no_white()
