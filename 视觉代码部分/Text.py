import cv2 as cv
import numpy as np
import os
import pyperclip

class HsvSelector(object):
    def __init__(self, input_source, cap_index=None, img_path=None, video_path=None) -> None:
        """
        input_source: 0 代表摄像头，1代表图片，2代表视频
        """
        self.input_source = input_source
        self.display_type = "img" if input_source == 1 else "video"
        
        if input_source == 0:
            assert cap_index != None, "请指定摄像头标号"
            self.cap = cv.VideoCapture(cap_index)
            assert self.cap.isOpened(), "摄像头未打开"
        elif input_source == 1:
            assert img_path != None, "请指定图片路径"
            assert os.path.exists(img_path), f"{img_path}路径下没有图片"
            self.image = cv.imread(img_path)
        elif input_source == 2:
            assert video_path != None, "请指定视频路径"
            assert os.path.exists(video_path), f"{video_path}路径下没有视频"
            self.cap = cv.VideoCapture(video_path)
            assert self.cap.isOpened(), "视频文件未成功加载"
        else:
            raise ValueError("不支持此输入类型")

    def nothing(self, x):
        pass

    def start(self):
        window_name = "hsv_selector"
        cv.namedWindow(window_name)
        cv.createTrackbar("h_low", window_name, 0, 180, self.nothing)
        cv.createTrackbar("h_high", window_name, 180, 180, self.nothing)
        cv.createTrackbar("s_low", window_name, 0, 255, self.nothing)
        cv.createTrackbar("s_high", window_name, 255, 255, self.nothing)
        cv.createTrackbar("v_low", window_name, 0, 255, self.nothing)
        cv.createTrackbar("v_high", window_name, 255, 255, self.nothing)

        while True:
            h_low = cv.getTrackbarPos("h_low", window_name)
            h_high = cv.getTrackbarPos("h_high", window_name)
            s_low = cv.getTrackbarPos("s_low", window_name)
            s_high = cv.getTrackbarPos("s_high", window_name)
            v_low = cv.getTrackbarPos("v_low", window_name)
            v_high = cv.getTrackbarPos("v_high", window_name)

            color_low = np.array([h_low, s_low, v_low])
            color_high = np.array([h_high, s_high, v_high])

            if self.display_type == "img":
                img = self.image
            elif self.display_type == "video":
                _, img = self.cap.read()
            
            hsv_img = cv.cvtColor(img, cv.COLOR_BGR2HSV)  # 修正：RGB2HSV应为BGR2HSV
            mask = cv.inRange(hsv_img, color_low, color_high)  # 修正：innRange应为inRange
            result_img = cv.bitwise_and(img, img, mask=mask)

            cv.imshow("res", result_img)
            k = cv.waitKey(1) & 0xFF

            if k == 27:  # ESC键退出
                break
            elif k == ord("s"):  # 修正：分号应为冒号
                text_low = "low_thresh = [{0}, {1}, {2}]".format(h_low, s_low, v_low)  # 修正：格式字符串错误
                text_high = "high_thresh = [{0}, {1}, {2}]".format(h_high, s_high, v_high)
                pyperclip.copy(text_low + "\n" + text_high)
                print("HSV数组已复制到粘贴板")

    def __del__(self):
        if hasattr(self, 'cap'):
            self.cap.release()
        cv.destroyAllWindows()


# 使用示例
if __name__ == "__main__":
    # 从摄像头捕获
    # selector = HsvSelector(input_source=0, cap_index=0)
    
    # 从图片处理
    # selector = HsvSelector(input_source=1, img_path="test.jpg")
    
    # 从视频处理
    # selector = HsvSelector(input_source=2, video_path="test.mp4")
    
    selector.start()