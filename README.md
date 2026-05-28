# ESP8266 Weather Station 🌤️

โปรเจกต์สถานีตรวจวัดสภาพอากาศขนาดเล็กด้วยบอร์ดไมโครคอนโทรลเลอร์ **ESP8266 (NodeMCU / ESP-12E)** โดยจะอ่านค่าจากเซ็นเซอร์ **BME280** (อุณหภูมิ, ความชื้น, ความกดอากาศ) และ **BH1750** (ความเข้มแสง) จากนั้นนำข้อมูลทั้งหมดมาแสดงผลผ่าน **Web Server** บนเครือข่าย Wi-Fi ท้องถิ่น (Local Network) ให้คุณสามารถดูค่าเซ็นเซอร์ได้ง่ายๆ ผ่านเว็บเบราว์เซอร์

## ✨ คุณสมบัติ (Features)
- 🌡️ **วัดอุณหภูมิ (Temperature):** แสดงผลเป็นองศาเซลเซียส (°C)
- 💧 **วัดความชื้น (Humidity):** แสดงผลเป็นเปอร์เซ็นต์ (%)
- 🌪️ **วัดความกดอากาศ (Pressure):** แสดงผลเป็นเฮกโตปาสคาล (hPa)
- ☀️ **วัดความเข้มแสง (Light Intensity):** แสดงผลเป็นลักซ์ (lux)
- 🌐 **Local Web Server:** แสดงผลข้อมูลแบบ Real-time บนหน้าเว็บเพจสวยงาม พร้อมฟังก์ชันรีเฟรชหน้าเว็บอัตโนมัติทุกๆ 5 วินาที

## 🛠️ อุปกรณ์ที่ใช้ (Hardware Requirements)
1. บอร์ด **ESP8266** (แนะนำรุ่น NodeMCU V2/V3 หรือ ESP-12E)
2. เซ็นเซอร์ **BME280** (Temperature, Humidity, Pressure Sensor)
3. เซ็นเซอร์ **BH1750** (Light Sensor)
4. สายแพจัมเปอร์ (Jumper Wires)
5. สาย Micro USB สำหรับอัปโหลดโปรแกรมและจ่ายไฟ

## 🔌 การต่อวงจร (Wiring Diagram)
เซ็นเซอร์ทั้ง 2 ตัวทำงานผ่านบัสการเชื่อมต่อแบบ **I2C** โดยสามารถต่อสายเข้ากับบอร์ด ESP8266 ได้ดังนี้:

| โมดูล (Sensor) | ขาบนบอร์ด (Pin) | การเชื่อมต่อกับ ESP8266 (NodeMCU) |
| --- | --- | --- |
| **BME280** | VCC | 3.3V (3V3) |
| | GND | GND (G) |
| | SCL | D1 (GPIO 5) |
| | SDA | D2 (GPIO 4) |
| **BH1750** | VCC | 3.3V (3V3) |
| | GND | GND (G) |
| | SCL | D1 (GPIO 5) |
| | SDA | D2 (GPIO 4) |

*หมายเหตุ: สามารถต่อขา SCL และ SDA ของเซ็นเซอร์ทั้งสองตัวขนานกันเข้ากับขา D1 และ D2 ของบอร์ด ESP8266 ได้เลย*

## 💻 การติดตั้งและใช้งาน (Installation & Setup)
โปรเจกต์นี้ถูกพัฒนาด้วย **PlatformIO** บน VS Code:

1. **โคลนโปรเจกต์:**
   ```bash
   git clone https://github.com/your-username/your-repo-name.git
   ```
2. **เปิดโปรเจกต์:** เปิดโฟลเดอร์โปรเจกต์ด้วย VS Code ที่ติดตั้ง Extension PlatformIO เรียบร้อยแล้ว
3. **ตั้งค่า Wi-Fi:** 
   เข้าไปที่ไฟล์ `src/main.cpp` แล้วแก้ไขบรรทัดต่อไปนี้ให้ตรงกับข้อมูล Wi-Fi ของคุณ:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";     // เปลี่ยนเป็นชื่อ Wi-Fi ของคุณ
   const char* password = "YOUR_WIFI_PASSWORD"; // เปลี่ยนเป็นรหัสผ่าน Wi-Fi ของคุณ
   ```
4. **อัปโหลดโปรแกรม:** กดปุ่ม **Upload** บน PlatformIO
5. **ดูผลลัพธ์:** เปิด **Serial Monitor** (Baud rate 115200) เพื่อดู IP Address ที่บอร์ดได้รับ (เช่น `192.168.1.100`) จากนั้นนำ IP Address นี้ไปเปิดในเว็บเบราว์เซอร์ของคุณ (ต้องใช้ Wi-Fi วงเดียวกัน)

## 📚 ไลบรารีที่ใช้ (Dependencies)
ไลบรารีเหล่านี้ถูกตั้งค่าไว้แล้วใน `platformio.ini` โดย PlatformIO จะดาวน์โหลดให้อัตโนมัติ:
- `adafruit/Adafruit BME280 Library`
- `adafruit/Adafruit Unified Sensor`
- `claws/BH1750`

---
*พัฒนาโดยใช้แพลตฟอร์ม ESP8266 และ Arduino Framework*
