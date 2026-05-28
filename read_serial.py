import serial
import time
import sys

sys.stdout.reconfigure(encoding='utf-8')

try:
    ser = serial.Serial()
    ser.port = 'COM7'
    ser.baudrate = 115200
    ser.timeout = 5
    ser.setDTR(False)
    ser.setRTS(False)
    ser.open()
    
    print("Listening on COM7...")
    start_time = time.time()
    while time.time() - start_time < 8:
        line = ser.readline()
        if line:
            print(line.decode('utf-8', errors='ignore').strip())
            
    ser.close()
except Exception as e:
    print(f"Error: {e}")
