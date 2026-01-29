#include "PMS7003.h"

PMS7003::PMS7003(Stream *serial) {
    _serial = serial;
    pm1_0 = 0;
    pm2_5 = 0;
    pm10 = 0;
    pm1_0_atm = 0;
    pm2_5_atm = 0;
    pm10_atm = 0;
}

bool PMS7003::read() {
    if (!_serial->available()) {
        return false;
    }
    
    // อ่านข้อมูลจนกว่าจะเจอ start bytes (0x42, 0x4d)
    if (_serial->peek() != 0x42) {
        _serial->read();
        return false;
    }
    
    // ตรวจสอบว่ามีข้อมูลครบ 32 bytes หรือไม่
    if (_serial->available() < 32) {
        return false;
    }
    
    uint8_t buffer[32];
    uint16_t sum = 0;
    _serial->readBytes(buffer, 32);
    
    // ตรวจสอบ start bytes
    if (buffer[0] != 0x42 || buffer[1] != 0x4d) {
        return false;
    }
    
    // คำนวณ checksum
    for (uint8_t i = 0; i < 30; i++) {
        sum += buffer[i];
    }
    
    uint16_t checksum = (buffer[30] << 8) | buffer[31];
    if (sum != checksum) {
        return false;
    }
    
    // แปลงข้อมูล PM (Standard Particle - CF=1)
    pm1_0 = (buffer[4] << 8) | buffer[5];
    pm2_5 = (buffer[6] << 8) | buffer[7];
    pm10 = (buffer[8] << 8) | buffer[9];
    
    // แปลงข้อมูล PM (Atmospheric Environment)
    pm1_0_atm = (buffer[10] << 8) | buffer[11];
    pm2_5_atm = (buffer[12] << 8) | buffer[13];
    pm10_atm = (buffer[14] << 8) | buffer[15];
    
    return true;
}
