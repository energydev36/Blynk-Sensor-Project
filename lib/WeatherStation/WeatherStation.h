#ifndef WEATHERSTATION_H
#define WEATHERSTATION_H

#include <Arduino.h>
#include <HardwareSerial.h>

// โครงสร้างข้อมูลสภาพอากาศ
struct WeatherData {
  float temperature;      // อุณหภูมิ (°C)
  int humidity;          // ความชื้น (%)
  float windSpeed;       // ความเร็วลม (m/s)
  float gustSpeed;       // ความเร็วลมกระโชก (m/s)
  float rainfall;        // ปริมาณฝน (mm)
  int windDirection;     // ทิศทางลม (องศา)
  String windDirectionText; // ทิศทางลม (ข้อความ)
  String windDirectionIcon; // ไอคอนทิศทางลม
  int uv;               // UV (uW/cm²)
  float light;          // แสง (Lux)
  float pressure;       // ความกดอากาศ (hPa)
  bool isValid;         // ข้อมูลถูกต้องหรือไม่
};

class WeatherStation {
public:
  // Constructor
  WeatherStation(HardwareSerial& serial, int rxPin, int txPin, int rePin, int dePin);
  
  // เริ่มต้นการทำงาน
  void begin();
  
  // อ่านข้อมูลจาก Serial และอัพเดท buffer
  bool readData();
  
  // แปลง buffer เป็นข้อมูลสภาพอากาศ
  WeatherData parseWeatherData();
  
  // ดึงข้อมูลสภาพอากาศล่าสุดที่ถูกต้อง
  WeatherData getLatestWeatherData();
  
  // ตรวจสอบว่ามีข้อมูลที่ถูกต้องหรือไม่
  bool hasValidData();
  
  // สร้างข้อความรายงานสภาพอากาศ
  String formatWeatherReport(const WeatherData& data);
  
  // ดึง buffer ล่าสุด (สำหรับ debug)
  void getBuffer(uint8_t* outputBuffer, size_t& length);

private:
  HardwareSerial& _serial;
  int _rxPin;
  int _txPin;
  int _rePin;  // RE pin สำหรับ MAX485
  int _dePin;  // DE pin สำหรับ MAX485
  
  static const size_t BUFFER_SIZE = 30;
  uint8_t _buffer[BUFFER_SIZE];
  int _bufferIndex;
  
  uint8_t _lastValidBuffer[BUFFER_SIZE];
  size_t _lastValidBufferLength;
  bool _hasValidData;
  
  // ฟังก์ชันภายใน
  bool validateBuffer(const uint8_t* buffer, size_t length);
  String getWindDirection(int degree, String& icon);
};

#endif // WEATHERSTATION_H
