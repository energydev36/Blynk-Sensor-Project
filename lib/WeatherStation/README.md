# WeatherStation Library

ไลบรารี่สำหรับอ่านและประมวลผลข้อมูลจากสถานีตรวจวัดสภาพอากาศผ่าน MAX485 (RS485)

## คุณสมบัติ

- รองรับการสื่อสารผ่าน RS485 (MAX485)
- อ่านข้อมูลสภาพอากาศหลากหลายประเภท:
  - อุณหภูมิ (Temperature)
  - ความชื้น (Humidity)
  - ความเร็วลม (Wind Speed)
  - ทิศทางลม (Wind Direction)
  - ปริมาณฝน (Rainfall)
  - ความกดอากาศ (Pressure)
  - ความเข้มแสง (Light)
  - UV
- แปลงข้อมูลอัตโนมัติและจัดรูปแบบข้อความรายงาน
- ตรวจสอบความถูกต้องของข้อมูล

## การติดตั้ง

วางโฟลเดอร์ `WeatherStation` ไว้ใน `lib/` ของโปรเจค PlatformIO

## การใช้งาน

### 1. Include Library

```cpp
#include <WeatherStation.h>
#include <HardwareSerial.h>
```

### 2. สร้าง Object

```cpp
HardwareSerial Node(1);
// พารามิเตอร์: (Serial, RX_PIN, TX_PIN, RE_PIN, DE_PIN)
WeatherStation weatherStation(Node, 17, 16, 5, 18);
```

### 3. เริ่มต้นการทำงาน

```cpp
void setup() {
  Serial.begin(115200);
  weatherStation.begin(); // จะจัดการ Serial และ RE/DE pins เอง
}
```

### 4. อ่านข้อมูล

```cpp
void loop() {
  // อ่านข้อมูลจาก Serial
  weatherStation.readData();
  
  // ตรวจสอบว่ามีข้อมูลที่ถูกต้องหรือไม่
  if (weatherStation.hasValidData()) {
    // ดึงข้อมูลสภาพอากาศ
    WeatherData data = weatherStation.getLatestWeatherData();
    
    if (data.isValid) {
      // ใช้ข้อมูล
      Serial.printf("อุณหภูมิ: %.1f°C\n", data.temperature);
      Serial.printf("ความชื้น: %d%%\n", data.humidity);
      
      // หรือสร้างข้อความรายงานแบบสมบูรณ์
      String report = weatherStation.formatWeatherReport(data);
      Serial.println(report);
    }
  }
}
```

## โครงสร้างข้อมูล WeatherData

```cpp
struct WeatherData {
  float temperature;           // อุณหภูมิ (°C)
  int humidity;               // ความชื้น (%)
  float windSpeed;            // ความเร็วลม (m/s)
  float gustSpeed;            // ความเร็วลมกระโชก (m/s)
  float rainfall;             // ปริมาณฝน (mm)
  int windDirection;          // ทิศทางลม (องศา)
  String windDirectionText;   // ทิศทางลม (ข้อความ)
  String windDirectionIcon;   // ไอคอนทิศทางลม
  int uv;                     // UV (uW/cm²)
  float light;                // แสง (Lux)
  float pressure;             // ความกดอากาศ (hPa)
  bool isValid;               // ข้อมูลถูกต้องหรือไม่
};
```

## ฟังก์ชันหลัก

### begin()
เริ่มต้นการทำงานของ Serial และตั้งค่า RE/DE pins

### readData()
อ่านข้อมูลจาก Serial และตรวจสอบความถูกต้อง
- คืนค่า: `bool` - true ถ้าได้รับข้อมูล

### hasValidData()
ตรวจสอบว่ามีข้อมูลที่ถูกต้องหรือไม่
- คืนค่า: `bool`

### getLatestWeatherData()
ดึงข้อมูลสภาพอากาศล่าสุดที่ถูกต้อง
- คืนค่า: `WeatherData`

### formatWeatherReport(data)
สร้างข้อความรายงานสภาพอากาศ
- พารามิเตอร์: `WeatherData` - ข้อมูลสภาพอากาศ
- คืนค่า: `String` - ข้อความรายงาน

## การต่อสายไฟ

```
ESP32         MAX485
--------------------
GPIO17   ->   RO (Receiver Output)
GPIO16   ->   DI (Driver Input)
GPIO5    ->   RE (Receive Enable)
GPIO18   ->   DE (Driver Enable)
3.3V     ->   VCC
GND      ->   GND

MAX485        Weather Station
----------------------------
A        ->   A
B        ->   B
```

## ตัวอย่างแบบเต็ม

ดูตัวอย่างการใช้งานใน `src/main.cpp`

## หมายเหตุ

- ไลบรารี่นี้ใช้ `HardwareSerial` port 1
- การสื่อสารใช้ 9600 baud, 8N1
- RE และ DE pins จะถูกตั้งเป็น LOW (โหมดรับข้อมูล) โดยอัตโนมัติ
- ข้อมูลที่ถูกต้องต้องเริ่มต้นด้วย 0x24

## License

MIT
