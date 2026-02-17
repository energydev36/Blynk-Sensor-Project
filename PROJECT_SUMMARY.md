# 📘 สรุปโครงสร้างและการทำงานของโปรเจค
# ระบบตรวจวัดคุณภาพอากาศและสภาพอากาศ ด้วย ESP32 ผ่าน Blynk IoT

---

## สารบัญ

1. [ภาพรวมโปรเจค](#1-ภาพรวมโปรเจค)
2. [โครงสร้างโปรเจค](#2-โครงสร้างโปรเจค)
3. [อุปกรณ์และเครื่องมือที่ใช้ (Hardware & Software)](#3-อุปกรณ์และเครื่องมือที่ใช้)
4. [ไลบรารีที่ใช้งาน (Dependencies)](#4-ไลบรารีที่ใช้งาน)
5. [อธิบายโค้ดแต่ละไฟล์](#5-อธิบายโค้ดแต่ละไฟล์)
   - 5.1 [platformio.ini — ไฟล์ตั้งค่าโปรเจค](#51-platformioini--ไฟล์ตั้งค่าโปรเจค)
   - 5.2 [src/main.cpp — โปรแกรมหลัก](#52-srcmaincpp--โปรแกรมหลัก)
   - 5.3 [lib/PMS7003/ — ไลบรารีเซนเซอร์ฝุ่น PMS7003](#53-libpms7003--ไลบรารีเซนเซอร์ฝุ่น-pms7003)
   - 5.4 [lib/WeatherStation/ — ไลบรารีสถานีตรวจวัดสภาพอากาศ](#54-libweatherstation--ไลบรารีสถานีตรวจวัดสภาพอากาศ)
6. [การสื่อสารและโปรโตคอล](#6-การสื่อสารและโปรโตคอล)
7. [ขั้นตอนการทำงาน (Flow Chart)](#7-ขั้นตอนการทำงาน)
8. [การส่งข้อมูลไป Blynk (Virtual Pins)](#8-การส่งข้อมูลไป-blynk)
9. [แผนผังการเชื่อมต่อ (Pin Mapping)](#9-แผนผังการเชื่อมต่อ)

---

## 1. ภาพรวมโปรเจค

โปรเจคนี้เป็น **ระบบตรวจวัดคุณภาพอากาศและสภาพอากาศแบบ IoT** โดยใช้ไมโครคอนโทรลเลอร์ **ESP32** เป็นตัวประมวลผลหลัก ทำหน้าที่:

1. **อ่านค่าฝุ่นละออง** (PM1.0, PM2.5, PM10) จากเซนเซอร์ **PMS7003**
2. **อ่านข้อมูลสภาพอากาศ** (อุณหภูมิ, ความชื้น, ความเร็วลม, ทิศทางลม, ปริมาณฝน, ความเข้มแสง) จาก **สถานีตรวจวัดสภาพอากาศ** ผ่าน RS485
3. **ส่งข้อมูลไปแสดงผลบน Blynk IoT Platform** ผ่าน WiFi เพื่อให้ผู้ใช้สามารถดูข้อมูลแบบ Real-time ผ่านแอปพลิเคชัน
4. **ส่งข้อมูลไปยังอุปกรณ์แสดงผล** ผ่านโปรโตคอล **ESP-NOW** สำหรับการแสดงผลบนหน้าจอ

---

## 2. โครงสร้างโปรเจค

```
test new blynk/
├── platformio.ini              ← ไฟล์ตั้งค่าโปรเจค PlatformIO
├── src/
│   └── main.cpp                ← โปรแกรมหลัก (จุดเริ่มต้นการทำงาน)
├── lib/
│   ├── PMS7003/                ← ไลบรารีที่เขียนขึ้นเอง สำหรับเซนเซอร์ฝุ่น
│   │   ├── PMS7003.h           ← Header file (ประกาศ class)
│   │   └── PMS7003.cpp         ← Source file (โค้ดการทำงาน)
│   └── WeatherStation/         ← ไลบรารีที่เขียนขึ้นเอง สำหรับสถานีอากาศ
│       ├── WeatherStation.h    ← Header file (ประกาศ class และ struct)
│       ├── WeatherStation.cpp  ← Source file (โค้ดการทำงาน)
│       ├── README.md           ← เอกสารอธิบายไลบรารี
│       └── examples/
│           └── basic_usage.cpp ← ตัวอย่างการใช้งาน
├── include/                    ← โฟลเดอร์สำหรับ header files เพิ่มเติม
└── test/                       ← โฟลเดอร์สำหรับ unit test
```

---

## 3. อุปกรณ์และเครื่องมือที่ใช้

### ฮาร์ดแวร์ (Hardware)

| ลำดับ | อุปกรณ์ | หน้าที่ |
|:---:|---|---|
| 1 | **ESP32 DOIT DevKit V1** | ไมโครคอนโทรลเลอร์หลัก ทำหน้าที่ประมวลผล เชื่อมต่อ WiFi และ ESP-NOW |
| 2 | **PMS7003** | เซนเซอร์ตรวจวัดฝุ่นละออง PM1.0, PM2.5, PM10 |
| 3 | **สถานีตรวจวัดสภาพอากาศ (Weather Station)** | ตรวจวัดอุณหภูมิ ความชื้น ลม ฝน แสง UV ความกดอากาศ |
| 4 | **MAX485 Module** | โมดูลแปลงสัญญาณ Serial เป็น RS485 สำหรับสื่อสารกับสถานีอากาศ |

### ซอฟต์แวร์ (Software)

| ลำดับ | ซอฟต์แวร์ | หน้าที่ |
|:---:|---|---|
| 1 | **PlatformIO IDE** | เครื่องมือพัฒนาโปรแกรม (IDE) |
| 2 | **Arduino Framework** | เฟรมเวิร์กสำหรับเขียนโปรแกรม ESP32 |
| 3 | **Blynk IoT Platform** | แพลตฟอร์มแสดงผลข้อมูลผ่านแอปพลิเคชัน |

---

## 4. ไลบรารีที่ใช้งาน

ไลบรารีที่ใช้ถูกกำหนดไว้ในไฟล์ `platformio.ini`:

| ลำดับ | ไลบรารี | เวอร์ชัน | หน้าที่ |
|:---:|---|:---:|---|
| 1 | `blynkkk/Blynk` | ^1.3.2 | ไลบรารี Blynk สำหรับส่งข้อมูลไปแสดงบนแอป |
| 2 | `plerup/EspSoftwareSerial` | ^8.2.0 | Software Serial สำหรับ ESP32 ใช้สื่อสารกับ PMS7003 |
| 3 | `fu-hsi/PMS Library` | ^1.1.0 | ไลบรารีอ้างอิงสำหรับเซนเซอร์ PMS (ใช้ไลบรารีที่เขียนเองแทน) |
| 4 | `adafruit/DHT sensor library` | ^1.4.6 | ไลบรารีสำหรับเซนเซอร์ DHT (สำรอง) |
| 5 | `adafruit/Adafruit Unified Sensor` | ^1.1.14 | ไลบรารีพื้นฐานของ Adafruit Sensor |

### ไลบรารีที่เขียนขึ้นเอง (Custom Libraries)

| ลำดับ | ไลบรารี | หน้าที่ |
|:---:|---|---|
| 1 | `PMS7003` | อ่านและถอดรหัสข้อมูลจากเซนเซอร์ฝุ่น PMS7003 |
| 2 | `WeatherStation` | อ่านและแปลงข้อมูลจากสถานีตรวจวัดสภาพอากาศผ่าน RS485 |

---

## 5. อธิบายโค้ดแต่ละไฟล์

---

### 5.1 `platformio.ini` — ไฟล์ตั้งค่าโปรเจค

ไฟล์นี้เป็น **ไฟล์ตั้งค่าหลักของ PlatformIO** ใช้กำหนดค่าต่าง ๆ ของโปรเจค:

```ini
[env:esp32doit-devkit-v1]
platform = espressif32          ; ใช้แพลตฟอร์ม ESP32
board = esp32doit-devkit-v1     ; บอร์ด ESP32 DOIT DevKit V1
framework = arduino             ; ใช้ Arduino Framework
monitor_speed = 115200          ; ความเร็ว Serial Monitor
lib_deps =                      ; รายการไลบรารีที่ต้องติดตั้ง
    blynkkk/Blynk@^1.3.2
    plerup/EspSoftwareSerial@^8.2.0
    fu-hsi/PMS Library@^1.1.0
    adafruit/DHT sensor library@^1.4.6
    adafruit/Adafruit Unified Sensor@^1.1.14
```

**คำอธิบาย:**
- `platform` — ระบุแพลตฟอร์มของชิป ในที่นี้คือ ESP32
- `board` — ระบุรุ่นบอร์ดที่ใช้
- `framework` — ระบุเฟรมเวิร์กในการเขียนโปรแกรม
- `monitor_speed` — กำหนดความเร็ว Baud Rate สำหรับ Serial Monitor
- `lib_deps` — รายการไลบรารีภายนอกที่ PlatformIO จะดาวน์โหลดและติดตั้งให้อัตโนมัติ

---

### 5.2 `src/main.cpp` — โปรแกรมหลัก

ไฟล์นี้เป็น **จุดเริ่มต้นการทำงานของโปรแกรม** ประกอบด้วยส่วนต่าง ๆ ดังนี้:

#### 5.2.1 การตั้งค่าเริ่มต้น (Definitions & Includes)

```cpp
#define BLYNK_TEMPLATE_ID "TMPL64q_ygDgE"
#define BLYNK_TEMPLATE_NAME "test"
#define BLYNK_AUTH_TOKEN "tRNFLzLrCcCUk8SC3ZiuyE_JxML8beux"

char ssid[] = "PiiiPO";
char pass[] = "212224236";

#define SEND_DATA 0.1  // ส่งข้อมูลทุก 0.1 นาที (6 วินาที)
```

**คำอธิบาย:**
- กำหนด **Blynk Template ID** และ **Auth Token** สำหรับเชื่อมต่อกับ Blynk IoT Platform
- กำหนด **ชื่อ WiFi** และ **รหัสผ่าน** สำหรับเชื่อมต่ออินเทอร์เน็ต
- กำหนด **ความถี่ในการส่งข้อมูล** (หน่วยเป็นนาที)

#### 5.2.2 โครงสร้างข้อมูล ESP-NOW (EspNowPayload)

```cpp
struct EspNowPayload {
  float pm2_5;
  float temperature;
  int humidity;
  float windSpeed;
  int windDirection;
  char windDirectionText[20];
  float rainfall;
  float light;
} __attribute__((packed));
```

**คำอธิบาย:**
- กำหนดโครงสร้างข้อมูลแบบ `struct` สำหรับส่งข้อมูลผ่าน ESP-NOW
- `__attribute__((packed))` — บังคับให้ compiler ไม่เพิ่ม padding ทำให้ขนาดข้อมูลแน่นอน เหมาะกับการส่งข้อมูลระหว่างอุปกรณ์

#### 5.2.3 การสร้าง Object ของเซนเซอร์

```cpp
SoftwareSerial mySerial(19, 13);        // Software Serial สำหรับ PMS7003
PMS7003 pms(&mySerial);                 // Object เซนเซอร์ฝุ่น
WeatherStation weatherStation(Serial2, 18, 17, 21, 22);  // Object สถานีอากาศ
BlynkTimer timer;                       // Timer สำหรับตั้งเวลาทำงานซ้ำ
```

**คำอธิบาย:**
- `mySerial(19, 13)` — สร้าง Software Serial โดยกำหนด RX = GPIO 19, TX = GPIO 13 สำหรับสื่อสารกับ PMS7003
- `pms(&mySerial)` — สร้าง PMS7003 object โดยส่ง pointer ของ Serial ไป
- `weatherStation(Serial2, 18, 17, 21, 22)` — สร้าง WeatherStation object โดยใช้ Hardware Serial2, RX = 18, TX = 17, RE = 21, DE = 22
- `BlynkTimer timer` — สร้าง timer สำหรับตั้งเวลาเรียกฟังก์ชันซ้ำอัตโนมัติ

#### 5.2.4 ฟังก์ชัน ESP-NOW

| ฟังก์ชัน | หน้าที่ |
|---|---|
| `onEspNowSent()` | Callback เมื่อส่งข้อมูล ESP-NOW สำเร็จ/ล้มเหลว |
| `initEspNow()` | เริ่มต้น ESP-NOW, ลงทะเบียน peer (Broadcast) |
| `sendEspNowPacket()` | ส่งข้อมูล payload ไปยัง peer ที่กำหนด |

**หลักการทำงาน:**
- ESP-NOW ใช้ที่อยู่ MAC `FF:FF:FF:FF:FF:FF` (Broadcast) เพื่อส่งข้อมูลไปยังทุกอุปกรณ์ที่รับฟัง
- ใช้สำหรับส่งข้อมูลไปแสดงบนจอแสดงผลภายนอก

#### 5.2.5 ฟังก์ชัน `sendSensorData()` — อ่านและส่งข้อมูลเซนเซอร์

ฟังก์ชันหลักที่ทำหน้าที่ **อ่านข้อมูลจากเซนเซอร์ทั้งหมด** และ **ส่งไป Blynk**:

```
sendSensorData()
├── อ่านค่าจาก PMS7003
│   ├── pms.read()               → อ่าน Serial data จากเซนเซอร์
│   ├── pms.getPM1_0()           → ดึงค่า PM1.0
│   ├── pms.getPM2_5()           → ดึงค่า PM2.5
│   ├── pms.getPM10()            → ดึงค่า PM10
│   └── Blynk.virtualWrite()    → ส่งค่าไป V0, V1, V2
│
└── อ่านข้อมูลจาก WeatherStation
    ├── weatherStation.readData()         → อ่านข้อมูล RS485
    ├── weatherStation.parseWeatherData() → แปลงข้อมูลดิบ
    └── Blynk.virtualWrite()             → ส่งค่าไป V3–V9
```

#### 5.2.6 ฟังก์ชัน `sendEspNowData()` — ส่งข้อมูลผ่าน ESP-NOW

- ถูกเรียกทุก **5 วินาที** จาก BlynkTimer
- ส่งข้อมูล `payload` ที่อัพเดทล่าสุดไปยังอุปกรณ์แสดงผลภายนอก

#### 5.2.7 ฟังก์ชัน `setup()` — การตั้งค่าเริ่มต้น

ลำดับการทำงานของ `setup()`:

| ลำดับ | การทำงาน | คำอธิบาย |
|:---:|---|---|
| 1 | `Serial.begin(115200)` | เริ่มต้น Serial Monitor |
| 2 | `weatherStation.begin()` | เริ่มต้น WeatherStation (RS485) |
| 3 | `mySerial.begin(9600)` | เริ่มต้น Software Serial สำหรับ PMS7003 |
| 4 | `Blynk.begin(...)` | เชื่อมต่อ WiFi และ Blynk |
| 5 | `initEspNow()` | เริ่มต้น ESP-NOW |
| 6 | `timer.setInterval(...)` | ตั้ง Timer ส่งข้อมูล Blynk ทุก 0.1 นาที |
| 7 | `timer.setInterval(5000L, ...)` | ตั้ง Timer ส่ง ESP-NOW ทุก 5 วินาที |
| 8 | `sendSensorData()` | อ่านข้อมูลครั้งแรกทันที |

#### 5.2.8 ฟังก์ชัน `loop()` — วนลูปหลัก

```cpp
void loop() {
  Blynk.run();   // ดูแลการเชื่อมต่อ Blynk
  timer.run();   // ตรวจสอบและเรียกฟังก์ชันตาม Timer
}
```

- `Blynk.run()` — จัดการการสื่อสารกับ Blynk Server
- `timer.run()` — ตรวจสอบว่าถึงเวลาเรียกฟังก์ชัน `sendSensorData()` หรือ `sendEspNowData()` หรือยัง

---

### 5.3 `lib/PMS7003/` — ไลบรารีเซนเซอร์ฝุ่น PMS7003

ไลบรารีที่ **เขียนขึ้นเอง** สำหรับอ่านข้อมูลจากเซนเซอร์ฝุ่น PMS7003

#### 5.3.1 `PMS7003.h` — Header File

ประกาศ **class PMS7003** ซึ่งประกอบด้วย:

| ส่วน | รายละเอียด |
|---|---|
| **Constructor** | `PMS7003(Stream *serial)` — รับ pointer ของ Serial สำหรับสื่อสาร |
| **ฟังก์ชัน Public** | `read()` — อ่านข้อมูลจากเซนเซอร์ |
| | `getPM1_0()` — คืนค่า PM1.0 (µg/m³) |
| | `getPM2_5()` — คืนค่า PM2.5 (µg/m³) |
| | `getPM10()` — คืนค่า PM10 (µg/m³) |
| | `getPM1_0_atm()` — คืนค่า PM1.0 แบบ Atmospheric |
| | `getPM2_5_atm()` — คืนค่า PM2.5 แบบ Atmospheric |
| | `getPM10_atm()` — คืนค่า PM10 แบบ Atmospheric |
| **ตัวแปร Private** | `pm1_0`, `pm2_5`, `pm10` — เก็บค่าฝุ่นแบบ Standard |
| | `pm1_0_atm`, `pm2_5_atm`, `pm10_atm` — เก็บค่าฝุ่นแบบ Atmospheric |

#### 5.3.2 `PMS7003.cpp` — Source File

**หลักการทำงานของฟังก์ชัน `read()`:**

```
read()
├── 1. ตรวจสอบว่ามีข้อมูลจาก Serial หรือไม่
├── 2. ค้นหา Start Bytes (0x42, 0x4D)
│      → เป็นรูปแบบเฉพาะของโปรโตคอล PMS7003
├── 3. ตรวจสอบว่ามีข้อมูลครบ 32 bytes
├── 4. อ่าน 32 bytes ลง buffer
├── 5. ตรวจสอบ Checksum
│      → รวมค่า byte ที่ 0-29 เทียบกับ byte ที่ 30-31
├── 6. แปลงข้อมูล PM Standard (CF=1)
│      ├── PM1.0 = buffer[4:5]
│      ├── PM2.5 = buffer[6:7]
│      └── PM10  = buffer[8:9]
└── 7. แปลงข้อมูล PM Atmospheric
       ├── PM1.0_atm = buffer[10:11]
       ├── PM2.5_atm = buffer[12:13]
       └── PM10_atm  = buffer[14:15]
```

**โปรโตคอลข้อมูล PMS7003:**

| Byte | ข้อมูล |
|:---:|---|
| 0–1 | Start Bytes (`0x42`, `0x4D`) |
| 2–3 | Frame Length |
| 4–5 | PM1.0 Standard |
| 6–7 | PM2.5 Standard |
| 8–9 | PM10 Standard |
| 10–11 | PM1.0 Atmospheric |
| 12–13 | PM2.5 Atmospheric |
| 14–15 | PM10 Atmospheric |
| 30–31 | Checksum |

---

### 5.4 `lib/WeatherStation/` — ไลบรารีสถานีตรวจวัดสภาพอากาศ

ไลบรารีที่ **เขียนขึ้นเอง** สำหรับอ่านข้อมูลจากสถานีตรวจวัดสภาพอากาศผ่าน **RS485 (MAX485)**

#### 5.4.1 `WeatherStation.h` — Header File

**struct WeatherData** — โครงสร้างเก็บข้อมูลสภาพอากาศ:

| ฟิลด์ | ชนิดข้อมูล | คำอธิบาย | หน่วย |
|---|:---:|---|:---:|
| `temperature` | `float` | อุณหภูมิ | °C |
| `humidity` | `int` | ความชื้น | % |
| `windSpeed` | `float` | ความเร็วลม | m/s |
| `gustSpeed` | `float` | ความเร็วลมกระโชก | m/s |
| `rainfall` | `float` | ปริมาณฝน | mm |
| `windDirection` | `int` | ทิศทางลม | องศา |
| `windDirectionText` | `String` | ทิศทางลม (ข้อความ) | — |
| `windDirectionIcon` | `String` | ไอคอนทิศทางลม | — |
| `uv` | `int` | UV | µW/cm² |
| `light` | `float` | ความเข้มแสง | Lux |
| `pressure` | `float` | ความกดอากาศ | hPa |
| `isValid` | `bool` | สถานะความถูกต้อง | — |

**class WeatherStation** — ฟังก์ชันหลัก:

| ฟังก์ชัน | หน้าที่ |
|---|---|
| `begin()` | เริ่มต้น Serial RS485 และตั้งค่า RE/DE pins |
| `readData()` | อ่านข้อมูลจาก Serial buffer |
| `parseWeatherData()` | แปลง buffer ข้อมูลดิบเป็นข้อมูลสภาพอากาศ |
| `getLatestWeatherData()` | ดึงข้อมูลสภาพอากาศล่าสุดที่ถูกต้อง |
| `hasValidData()` | ตรวจสอบว่ามีข้อมูลที่ถูกต้องหรือไม่ |
| `formatWeatherReport()` | สร้างข้อความรายงานสภาพอากาศแบบมีรูปแบบ |
| `getBuffer()` | ดึง buffer ดิบสำหรับ debug |

#### 5.4.2 `WeatherStation.cpp` — Source File

**ฟังก์ชัน `begin()` — เริ่มต้นการทำงาน:**
- ตั้งค่า HardwareSerial ที่ 9600 baud, 8N1
- กำหนด RE และ DE pin เป็น OUTPUT
- ตั้ง RE = LOW, DE = LOW → โหมดรับข้อมูล (Receive Mode)

**ฟังก์ชัน `readData()` — อ่านข้อมูล:**
- อ่าน byte ทั้งหมดจาก Serial มาเก็บใน buffer (สูงสุด 30 bytes)
- เมื่ออ่านครบ จะเรียก `validateBuffer()` ตรวจสอบว่าข้อมูลเริ่มด้วย `0x24` หรือไม่
- ถ้าถูกต้องจะเก็บลง `_lastValidBuffer` สำหรับใช้แปลงข้อมูลภายหลัง

**ฟังก์ชัน `parseWeatherData()` — แปลงข้อมูล:**

การแปลงข้อมูลจาก Hex String ไปเป็นค่าจริง:

| ตำแหน่ง Hex | ข้อมูล | สูตรการแปลง |
|:---:|---|---|
| 4–6 | ทิศทางลม | ถอดรหัส bit แล้วแปลงเป็นองศา |
| 7–9 | อุณหภูมิ | `(hex - 400) / 10.0` |
| 10–11 | ความชื้น | แปลง hex เป็น decimal ตรง ๆ |
| 12–13 | ความเร็วลม | `hex / 8.0 × 0.51` |
| 14–15 | ความเร็วลมกระโชก | `hex × 0.51` |
| 16–19 | ปริมาณฝน | `hex × 0.254` |
| 20–23 | UV | แปลง hex เป็น decimal ตรง ๆ |
| 24–29 | แสง | `hex / 10.0` |
| 34–39 | ความกดอากาศ | `hex / 100.0` |

**ฟังก์ชัน `getWindDirection()` — แปลงองศาเป็นทิศทาง:**

| ช่วงองศา | ทิศทาง | ไอคอน |
|:---:|---|:---:|
| 337.5° – 22.5° | เหนือ | ↑ |
| 22.5° – 67.5° | ตะวันออกเฉียงเหนือ | ↗ |
| 67.5° – 112.5° | ตะวันออก | → |
| 112.5° – 157.5° | ตะวันออกเฉียงใต้ | ↘ |
| 157.5° – 202.5° | ใต้ | ↓ |
| 202.5° – 247.5° | ตะวันตกเฉียงใต้ | ↙ |
| 247.5° – 292.5° | ตะวันตก | ← |
| 292.5° – 337.5° | ตะวันตกเฉียงเหนือ | ↖ |

---

## 6. การสื่อสารและโปรโตคอล

โปรเจคนี้ใช้การสื่อสาร **4 รูปแบบ**:

| ลำดับ | โปรโตคอล | อุปกรณ์ | Baud Rate | คำอธิบาย |
|:---:|---|---|:---:|---|
| 1 | **Software Serial** | PMS7003 | 9,600 | สื่อสารกับเซนเซอร์ฝุ่นผ่าน GPIO 19 (RX), 13 (TX) |
| 2 | **Hardware Serial (RS485)** | Weather Station | 9,600 | สื่อสารผ่าน MAX485 ใช้ Serial2 |
| 3 | **WiFi** | Blynk Server | — | ส่งข้อมูลไป Blynk IoT Platform |
| 4 | **ESP-NOW** | จอแสดงผล | — | ส่งข้อมูลแบบ peer-to-peer ไปอุปกรณ์แสดงผล |

---

## 7. ขั้นตอนการทำงาน

```
                    ┌─────────────┐
                    │   เริ่มต้น    │
                    └──────┬──────┘
                           │
                    ┌──────▼──────┐
                    │ setup()     │
                    │ - เริ่ม Serial│
                    │ - เริ่ม WiFi │
                    │ - เริ่ม Blynk│
                    │ - เริ่ม ESP-NOW│
                    │ - ตั้ง Timer │
                    └──────┬──────┘
                           │
                    ┌──────▼──────┐
                    │  loop()     │◄──────────────┐
                    │ Blynk.run() │               │
                    │ timer.run() │               │
                    └──────┬──────┘               │
                           │                      │
              ┌────────────┼────────────┐         │
              │                         │         │
     ┌────────▼────────┐    ┌──────────▼───────┐  │
     │ ทุก 6 วินาที     │    │ ทุก 5 วินาที      │  │
     │ sendSensorData()│    │ sendEspNowData() │  │
     └────────┬────────┘    └──────────┬───────┘  │
              │                        │          │
    ┌─────────┴─────────┐              │          │
    │                   │              │          │
┌───▼───┐         ┌─────▼─────┐  ┌────▼────┐     │
│PMS7003│         │WeatherSta.│  │ส่งข้อมูล │     │
│อ่านฝุ่น│         │อ่านอากาศ  │  │ESP-NOW  │     │
└───┬───┘         └─────┬─────┘  └─────────┘     │
    │                   │                         │
    └─────────┬─────────┘                         │
              │                                   │
      ┌───────▼───────┐                           │
      │ ส่งไป Blynk   │                           │
      │ (V0 – V9)     │                           │
      └───────┬───────┘                           │
              └───────────────────────────────────┘
```

---

## 8. การส่งข้อมูลไป Blynk

### ตาราง Virtual Pin Mapping

| Virtual Pin | ข้อมูล | หน่วย | แหล่งที่มา |
|:---:|---|:---:|---|
| **V0** | PM1.0 | µg/m³ | PMS7003 |
| **V1** | PM2.5 | µg/m³ | PMS7003 |
| **V2** | PM10 | µg/m³ | PMS7003 |
| **V3** | อุณหภูมิ (Temperature) | °C | Weather Station |
| **V4** | ความชื้น (Humidity) | % | Weather Station |
| **V5** | ทิศทางลม (Wind Direction) | องศา | Weather Station |
| **V6** | ความเร็วลม (Wind Speed) | m/s | Weather Station |
| **V7** | ปริมาณฝน (Rainfall) | mm | Weather Station |
| **V8** | ความเข้มแสง (Light) | Lux | Weather Station |
| **V9** | ทิศทางลม (ข้อความ) | — | Weather Station |

---

## 9. แผนผังการเชื่อมต่อ

### ESP32 Pin Mapping

| GPIO Pin | การเชื่อมต่อ | อุปกรณ์ |
|:---:|---|---|
| **GPIO 19** | RX (Software Serial) | PMS7003 TX |
| **GPIO 13** | TX (Software Serial) | PMS7003 RX |
| **GPIO 18** | RX (Hardware Serial2) | MAX485 RO |
| **GPIO 17** | TX (Hardware Serial2) | MAX485 DI |
| **GPIO 21** | RE (Receive Enable) | MAX485 RE |
| **GPIO 22** | DE (Driver Enable) | MAX485 DE |

### แผนผังเชื่อมต่อ

```
┌──────────┐      Software Serial (9600)      ┌──────────┐
│  PMS7003 │◄────────────────────────────────►│          │
│ (ฝุ่น PM) │  TX→GPIO19  RX←GPIO13           │          │
└──────────┘                                   │          │
                                               │  ESP32   │
┌──────────┐    RS485     ┌────────┐ UART     │ DOIT     │
│ Weather  │◄────────────►│ MAX485 │◄────────►│ DevKit   │
│ Station  │   A/B Lines  │ Module │ GPIO     │ V1       │
└──────────┘              └────────┘ 17,18,   │          │
                                     21,22    │          │────► WiFi → Blynk
                                               │          │
                                               │          │────► ESP-NOW → จอแสดงผล
                                               └──────────┘
```

---

> **หมายเหตุ:** โปรเจคนี้พัฒนาโดยใช้ **PlatformIO IDE** บน **VS Code** สำหรับ **ESP32 DOIT DevKit V1** พร้อมใช้งาน **Arduino Framework**
