#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <BH1750.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ==========================================
// ตั้งค่าชื่อ WiFi (SSID) และ รหัสผ่าน (PASSWORD)
// ==========================================
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

ESP8266WebServer server(80); // สร้าง Web Server ที่พอร์ต 80 (พอร์ตมาตรฐานของ HTTP)

Adafruit_BME280 bme;
BH1750 lightMeter;

// ตัวแปรเก็บค่าเซ็นเซอร์
float temperature = 0.0;
float humidity = 0.0;
float pressure = 0.0;
float lux = 0.0;

unsigned long previousMillis = 0;
const long interval = 2000; // อัปเดตค่าทุกๆ 2 วินาที (2000 มิลลิวินาที)

// ฟังก์ชันสร้างหน้าเว็บ (HTML)
void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta charset=\"UTF-8\">";
  html += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">";
  html += "<title>ESP8266 Sensor Monitor</title>";
  html += "<style>";
  html += "body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background-color: #f4f7f6; color: #333; text-align: center; margin: 0; padding: 20px; }";
  html += ".container { max-width: 600px; margin: auto; }";
  html += ".card { background-color: #fff; padding: 20px; margin-top: 20px; border-radius: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); }";
  html += "h1 { color: #0056b3; }";
  html += ".data-item { font-size: 24px; margin: 15px 0; padding-bottom: 10px; border-bottom: 1px solid #eee; }";
  html += ".data-item span { font-weight: bold; color: #d9534f; }";
  html += ".footer { margin-top: 30px; font-size: 12px; color: #777; }";
  html += "</style>";
  html += "<meta http-equiv=\"refresh\" content=\"5\">"; // รีเฟรชหน้าเว็บอัตโนมัติทุก 5 วินาที
  html += "</head><body>";
  
  html += "<div class=\"container\">";
  html += "<h1>ESP8266 Weather Station</h1>";
  html += "<div class=\"card\">";
  
  html += "<div class=\"data-item\">อุณหภูมิ: <span>" + String(temperature, 1) + "</span> &deg;C</div>";
  html += "<div class=\"data-item\">ความชื้น: <span>" + String(humidity, 1) + "</span> %</div>";
  html += "<div class=\"data-item\">ความกดอากาศ: <span>" + String(pressure, 1) + "</span> hPa</div>";
  html += "<div class=\"data-item\">ความเข้มแสง: <span>" + String(lux, 1) + "</span> lx</div>";
  
  html += "</div>";
  html += "<div class=\"footer\">อัปเดตข้อมูลอัตโนมัติทุก 5 วินาที</div>";
  html += "</div>";
  html += "</body></html>";

  server.send(200, "text/html", html); // ส่งหน้าเว็บกลับไปให้เบราว์เซอร์
}

void setup() {
  Serial.begin(115200);
  Wire.begin(); 
  
  Serial.println(F("\n--- เริ่มต้นระบบ ESP8266 Web Server ---"));

  // 1. เริ่มต้นการเชื่อมต่อ WiFi
  Serial.print(F("กำลังเชื่อมต่อ WiFi: "));
  Serial.println(ssid);
  
  WiFi.mode(WIFI_STA); // ตั้งให้เป็นโหมดลูกข่าย (Station)
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println(F("\nเชื่อมต่อ WiFi สำเร็จ!"));
  Serial.print(F("IP Address สำหรับเข้าดูหน้าเว็บคือ: "));
  Serial.println(WiFi.localIP());

  // 2. เริ่มต้นเซ็นเซอร์
  bool bme_status = bme.begin(0x76); 
  if (!bme_status) {
    bme_status = bme.begin(0x77);
  }
  if (!bme_status) {
    Serial.println(F("ข้อผิดพลาด: ไม่พบเซ็นเซอร์ BME280"));
  } else {
    Serial.println(F("BME280 พร้อมทำงาน"));
  }

  if (!lightMeter.begin()) {
    Serial.println(F("ข้อผิดพลาด: ไม่พบเซ็นเซอร์ BH1750"));
  } else {
    Serial.println(F("BH1750 พร้อมทำงาน"));
  }
  
  // 3. ตั้งค่าเส้นทาง (Route) สำหรับ Web Server
  server.on("/", handleRoot); // เมื่อเข้า IP ตรงๆ ให้เรียกฟังก์ชัน handleRoot
  server.begin(); // เริ่มทำงาน Web Server
  Serial.println(F("Web Server พร้อมให้บริการแล้ว"));
  Serial.println(F("---------------------------------------------"));
}

void loop() {
  // 1. จัดการคำขอจากผู้ใช้งาน (เช่น เวลามีคนเปิดหน้าเว็บ)
  server.handleClient(); 
  
  // 2. อ่านค่าเซ็นเซอร์ตามรอบเวลา (ไม่ใช้ delay เพื่อไม่ให้ Web Server ค้าง)
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    
    // อัปเดตตัวแปรเก็บค่าเซ็นเซอร์
    temperature = bme.readTemperature();
    humidity = bme.readHumidity();
    pressure = bme.readPressure() / 100.0F;
    lux = lightMeter.readLightLevel();
    
    // พิมพ์ออก Serial Monitor เพื่อตรวจสอบด้วย
    Serial.print(F("Temp: ")); Serial.print(temperature, 1);
    Serial.print(F(" C, Hum: ")); Serial.print(humidity, 1);
    Serial.print(F(" %, Press: ")); Serial.print(pressure, 1);
    Serial.print(F(" hPa, Light: ")); Serial.print(lux, 1);
    Serial.println(F(" lx"));
  }
}
