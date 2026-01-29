#include "WeatherStation.h"

WeatherStation::WeatherStation(HardwareSerial& serial, int rxPin, int txPin, int rePin, int dePin)
  : _serial(serial), _rxPin(rxPin), _txPin(txPin), _rePin(rePin), _dePin(dePin),
    _bufferIndex(0), _lastValidBufferLength(0), _hasValidData(false) {
}

void WeatherStation::begin() {
  // ตั้งค่า Serial สำหรับ MAX485
  _serial.begin(9600, SERIAL_8N1, _rxPin, _txPin); // RX, TX
  
  // ตั้งค่า RE และ DE pin
  pinMode(_rePin, OUTPUT);
  pinMode(_dePin, OUTPUT);
  
  // ตั้งเป็นโหมดรับข้อมูล (RE = LOW, DE = LOW)
  digitalWrite(_rePin, LOW);
  digitalWrite(_dePin, LOW);
  
  Serial.println("WeatherStation: เริ่มต้นการทำงาน");
  Serial.printf("WeatherStation: RX=%d, TX=%d, RE=%d, DE=%d\n", _rxPin, _txPin, _rePin, _dePin);
}

bool WeatherStation::readData() {
  bool dataReceived = false;
  
  while (_serial.available()) {
    byte b = _serial.read();
    if (_bufferIndex < BUFFER_SIZE) {
      _buffer[_bufferIndex++] = b;
      dataReceived = true;
    }
  }
  
  if (_bufferIndex > 0 && !_serial.available()) {
    // พิมพ์ข้อมูลที่ได้ (สำหรับ debug)
    Serial.print("WeatherStation: ได้รับข้อมูล: ");
    for (int i = 0; i < _bufferIndex; i++) {
      Serial.print("0x");
      if (_buffer[i] < 0x10) Serial.print("0");
      Serial.print(_buffer[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
    
    // ตรวจสอบและเก็บข้อมูลที่ถูกต้อง
    if (validateBuffer(_buffer, _bufferIndex)) {
      memcpy(_lastValidBuffer, _buffer, _bufferIndex);
      _lastValidBufferLength = _bufferIndex;
      _hasValidData = true;
      Serial.println("WeatherStation: ข้อมูลถูกต้อง");
    } else {
      Serial.println("WeatherStation: ข้อมูลไม่ถูกต้อง");
    }
    
    _bufferIndex = 0;
    return true;
  }
  
  return dataReceived;
}

bool WeatherStation::validateBuffer(const uint8_t* buffer, size_t length) {
  // ตรวจสอบว่าข้อมูลขึ้นต้นด้วย 0x24 หรือไม่
  if (length > 0 && buffer[0] == 0x24) {
    return true;
  }
  return false;
}

WeatherData WeatherStation::parseWeatherData() {
  WeatherData data;
  data.isValid = false;
  
  if (!_hasValidData || _lastValidBufferLength == 0) {
    Serial.println("WeatherStation: ไม่มีข้อมูลที่ถูกต้อง");
    return data;
  }
  
  // แปลง buffer เป็น string hex
  String hexString = "";
  for (size_t i = 0; i < _lastValidBufferLength; i++) {
    if (_lastValidBuffer[i] < 0x10)
      hexString += "0";
    hexString += String(_lastValidBuffer[i], HEX);
  }
  hexString.toUpperCase();
  
  // Temperature (ตำแหน่ง 7-9)
  if (hexString.length() >= 10) {
    int tempHex = strtol(hexString.substring(7, 10).c_str(), NULL, 16);
    data.temperature = (tempHex - 400) / 10.0;
  }
  
  // Wind Direction (ตำแหน่ง 4-6)
  if (hexString.length() >= 7) {
    int windInt = strtol(hexString.substring(4, 7).c_str(), NULL, 16);
    
    int wind1 = (windInt >> 3) & 1;
    int wind2 = (windInt >> 11) & 1;
    int wind3 = (windInt >> 10) & 1;
    int wind4 = (windInt >> 9) & 1;
    int wind5 = (windInt >> 8) & 1;
    int wind6 = (windInt >> 7) & 1;
    int wind7 = (windInt >> 6) & 1;
    int wind8 = (windInt >> 5) & 1;
    int wind9 = (windInt >> 4) & 1;
    
    String windBinary = String(wind1) + String(wind2) + String(wind3) + String(wind4) +
                        String(wind5) + String(wind6) + String(wind7) + String(wind8) +
                        String(wind9);
    data.windDirection = strtol(windBinary.c_str(), NULL, 2);
    data.windDirectionText = getWindDirection(data.windDirection, data.windDirectionIcon);
  }
  
  // Humidity (ตำแหน่ง 10-11)
  if (hexString.length() >= 12) {
    data.humidity = strtol(hexString.substring(10, 12).c_str(), NULL, 16);
  }
  
  // Wind Speed (ตำแหน่ง 12-13)
  if (hexString.length() >= 14) {
    data.windSpeed = (strtol(hexString.substring(12, 14).c_str(), NULL, 16)) / 8.0 * 0.51;
  }
  
  // Gust Speed (ตำแหน่ง 14-15)
  if (hexString.length() >= 16) {
    data.gustSpeed = (strtol(hexString.substring(14, 16).c_str(), NULL, 16)) * 0.51;
  }
  
  // Rainfall (ตำแหน่ง 16-19)
  if (hexString.length() >= 20) {
    data.rainfall = (strtol(hexString.substring(16, 20).c_str(), NULL, 16)) * 0.254;
  }
  
  // UV (ตำแหน่ง 20-23)
  if (hexString.length() >= 24) {
    data.uv = strtol(hexString.substring(20, 24).c_str(), NULL, 16);
  }
  
  // Light (ตำแหน่ง 24-29)
  if (hexString.length() >= 30) {
    data.light = (strtol(hexString.substring(24, 30).c_str(), NULL, 16)) / 10.0;
  }
  
  // Pressure (ตำแหน่ง 34-39)
  if (hexString.length() >= 40) {
    data.pressure = (strtol(hexString.substring(34, 40).c_str(), NULL, 16)) / 100.0;
  }
  
  data.isValid = true;
  return data;
}

WeatherData WeatherStation::getLatestWeatherData() {
  return parseWeatherData();
}

bool WeatherStation::hasValidData() {
  return _hasValidData;
}

String WeatherStation::getWindDirection(int degree, String& icon) {
  String direction = "";
  
  if (degree >= 337.5 || degree < 22.5) {
    direction = "เหนือ";
    icon = "↑";
  } else if (degree >= 22.5 && degree < 67.5) {
    direction = "ตะวันออกเฉียงเหนือ";
    icon = "↗";
  } else if (degree >= 67.5 && degree < 112.5) {
    direction = "ตะวันออก";
    icon = "→";
  } else if (degree >= 112.5 && degree < 157.5) {
    direction = "ตะวันออกเฉียงใต้";
    icon = "↘";
  } else if (degree >= 157.5 && degree < 202.5) {
    direction = "ใต้";
    icon = "↓";
  } else if (degree >= 202.5 && degree < 247.5) {
    direction = "ตะวันตกเฉียงใต้";
    icon = "↙";
  } else if (degree >= 247.5 && degree < 292.5) {
    direction = "ตะวันตก";
    icon = "←";
  } else if (degree >= 292.5 && degree < 337.5) {
    direction = "ตะวันตกเฉียงเหนือ";
    icon = "↖";
  }
  
  return direction;
}

String WeatherStation::formatWeatherReport(const WeatherData& data) {
  if (!data.isValid) {
    return "❌ ไม่มีข้อมูลสภาพอากาศที่ถูกต้อง";
  }
  
  char msgBuf[512];
  String windDirectionDisplay = data.windDirectionIcon + " " + data.windDirectionText;
  
  snprintf(msgBuf, sizeof(msgBuf),
           "🌤️ ข้อมูลสภาพอากาศ\n\n"
           "🧭 ทิศทางลม: %d° %s\n"
           "🌡️ อุณหภูมิ: %.1f°C\n"
           "💧 ความชื้น: %d%%\n"
           "💨 ความเร็วลม: %.2f m/s\n"
           "🌪️ ความเร็วลมกระโชก: %.2f m/s\n"
           "🌧️ ปริมาณฝน: %.2f mm\n"
           "☀️ UV: %d uW/cm²\n"
           "💡 แสง: %.1f Lux\n"
           "🌍 ความกดอากาศ: %.2f hPa",
           data.windDirection, windDirectionDisplay.c_str(), 
           data.temperature, data.humidity, 
           data.windSpeed, data.gustSpeed, 
           data.rainfall, data.uv, 
           data.light, data.pressure);
  
  return String(msgBuf);
}

void WeatherStation::getBuffer(uint8_t* outputBuffer, size_t& length) {
  if (_hasValidData && outputBuffer != nullptr) {
    memcpy(outputBuffer, _lastValidBuffer, _lastValidBufferLength);
    length = _lastValidBufferLength;
  } else {
    length = 0;
  }
}
