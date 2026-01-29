#ifndef PMS7003_H
#define PMS7003_H

#include <Arduino.h>
#include <Stream.h>

class PMS7003 {
public:
    // Constructor
    PMS7003(Stream *serial);
    
    // อ่านข้อมูลจากเซนเซอร์
    bool read();
    
    // ดึงค่า PM ที่อ่านได้
    uint16_t getPM1_0() { return pm1_0; }
    uint16_t getPM2_5() { return pm2_5; }
    uint16_t getPM10() { return pm10; }
    
    // ดึงค่า PM แบบ Atmospheric Environment (ใช้ในบรรยากาศ)
    uint16_t getPM1_0_atm() { return pm1_0_atm; }
    uint16_t getPM2_5_atm() { return pm2_5_atm; }
    uint16_t getPM10_atm() { return pm10_atm; }

private:
    Stream *_serial;
    
    // ค่า PM แบบ Standard Particle
    uint16_t pm1_0;
    uint16_t pm2_5;
    uint16_t pm10;
    
    // ค่า PM แบบ Atmospheric Environment
    uint16_t pm1_0_atm;
    uint16_t pm2_5_atm;
    uint16_t pm10_atm;
};

#endif
