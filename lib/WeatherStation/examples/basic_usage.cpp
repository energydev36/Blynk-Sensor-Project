/*
  ตัวอย่างการใช้งาน WeatherStation Library
  
  แสดงวิธีการอ่านข้อมูลสภาพอากาศและแสดงผลแบบง่าย
*/

#include <Arduino.h>
#include <HardwareSerial.h>
#include <WeatherStation.h>

// สร้าง Serial object สำหรับ RS485
HardwareSerial Node(1);

// สร้าง WeatherStation object
// พารามิเตอร์: (Serial, RX_PIN, TX_PIN, RE_PIN, DE_PIN)
WeatherStation weatherStation(Node, 17, 16, 5, 18);

// ตัวแปรสำหรับควบคุมการแสดงผล
unsigned long lastDisplayTime = 0;
const unsigned long displayInterval = 5000; // แสดงผลทุก 5 วินาที

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("=================================");
  Serial.println("  Weather Station Example");
  Serial.println("=================================");
  
  // เริ่มต้น WeatherStation
  weatherStation.begin();
  
  Serial.println("เริ่มต้นการทำงานเรียบร้อย");
  Serial.println("รอข้อมูลจากสถานีอากาศ...\n");
}

void loop() {
  unsigned long currentTime = millis();
  
  // อ่านข้อมูลจาก Weather Station
  weatherStation.readData();
  
  // แสดงข้อมูลทุกๆ 5 วินาที
  if (weatherStation.hasValidData() && 
      (currentTime - lastDisplayTime >= displayInterval)) {
    
    // ดึงข้อมูลสภาพอากาศล่าสุด
    WeatherData data = weatherStation.getLatestWeatherData();
    
    if (data.isValid) {
      Serial.println("=================================");
      Serial.println("        ข้อมูลสภาพอากาศ");
      Serial.println("=================================");
      
      // แสดงข้อมูลแต่ละรายการ
      Serial.printf("อุณหภูมิ:           %.1f °C\n", data.temperature);
      Serial.printf("ความชื้น:           %d %%\n", data.humidity);
      Serial.printf("ทิศทางลม:          %d° %s %s\n", 
                    data.windDirection, 
                    data.windDirectionIcon.c_str(), 
                    data.windDirectionText.c_str());
      Serial.printf("ความเร็วลม:        %.2f m/s\n", data.windSpeed);
      Serial.printf("ความเร็วลมกระโชก:  %.2f m/s\n", data.gustSpeed);
      Serial.printf("ปริมาณฝน:          %.2f mm\n", data.rainfall);
      Serial.printf("UV:                 %d uW/cm²\n", data.uv);
      Serial.printf("แสง:               %.1f Lux\n", data.light);
      Serial.printf("ความกดอากาศ:       %.2f hPa\n", data.pressure);
      Serial.println("=================================\n");
      
      // หรือใช้ฟังก์ชัน formatWeatherReport() เพื่อสร้างข้อความแบบสมบูรณ์
      // String report = weatherStation.formatWeatherReport(data);
      // Serial.println(report);
    }
    
    lastDisplayTime = currentTime;
  }
  
  delay(100); // หน่วงเวลาเล็กน้อย
}
