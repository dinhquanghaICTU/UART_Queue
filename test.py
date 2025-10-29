import serial
import time

# ⚙️ Cấu hình cổng serial — nhớ đổi đúng cổng
ser = serial.Serial('/dev/ttyUSB0', 9600, timeout=1)


print("Đang lắng nghe dữ liệu từ STM32...")

while True:
    if ser.in_waiting > 0:
        data = ser.readline().decode(errors='ignore').strip()
        if data:
            print(f"Nhận được: {data}")
    time.sleep(0.1)
