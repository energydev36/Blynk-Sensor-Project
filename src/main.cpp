#include <Arduino.h>

/* Fill in information from Blynk Device Info here */
#define BLYNK_TEMPLATE_ID "TMPL64q_ygDgE"
#define BLYNK_TEMPLATE_NAME "test"
#define BLYNK_AUTH_TOKEN "tRNFLzLrCcCUk8SC3ZiuyE_JxML8beux"

// WiFi credentials
char ssid[] = "PiiiPO";
char pass[] = "212224236";

#define SEND_DATA 0.1 // กำหนดให้ส่งข้อมูล หน่วยเป็น นาที

#include <SoftwareSerial.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <cstring>
#include <string.h>
#include <PMS7003.h>
#include <WeatherStation.h>
#include <HardwareSerial.h>


uint8_t espNowPeerAddress[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

struct EspNowPayload
{
  float pm2_5;
  float temperature;
  int humidity;
  float windSpeed;
  int windDirection;
  char windDirectionText[20];
  float rainfall;
  float light;
} __attribute__((packed));

bool espNowReady = false;
uint16_t lastPm25 = 0;
bool hasPmReading = false;

EspNowPayload payload = {};

// สร้าง Serial สำหรับ PMS7003
SoftwareSerial mySerial(19, 13); // RX, TX (เชื่อมต่อกับ PMS7003)

// สร้าง object ของ PMS7003 และ DHT
PMS7003 pms(&mySerial);

// สร้าง object ของ WeatherStation (Node, RX, TX, RE, DE)
WeatherStation weatherStation(Serial2, 18, 17, 21, 22);

BlynkTimer timer;

void onEspNowSent(const uint8_t *mac_addr, esp_now_send_status_t status)
{
  Serial.print("ESP-NOW ส่งข้อมูล: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "สำเร็จ" : "ล้มเหลว");
}

bool initEspNow()
{
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK)
  {
    Serial.println("ESP-NOW เริ่มต้นไม่สำเร็จ");
    return false;
  }

  esp_now_register_send_cb(onEspNowSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, espNowPeerAddress, 6);
  peerInfo.channel = 0;     // ใช้ channel ปัจจุบันของ WiFi
  peerInfo.encrypt = false; // ปรับตามความต้องการ หากต้องการเข้ารหัสให้ตั้ง key

  if (esp_now_add_peer(&peerInfo) != ESP_OK)
  {
    Serial.println("เพิ่ม peer ESP-NOW ไม่สำเร็จ");
    return false;
  }

  return true;
}

bool sendEspNowPacket(const EspNowPayload &payload)
{
  if (!espNowReady)
  {
    return false;
  }

  esp_err_t result = esp_now_send(espNowPeerAddress, reinterpret_cast<const uint8_t *>(&payload), sizeof(payload));
  return result == ESP_OK;
}

// ฟังก์ชันสำหรับส่งข้อมูลไป Blynk
void sendSensorData()
{
  uint16_t pm2_5 = lastPm25;

  // อ่านค่าจาก PMS7003
  if (pms.read())
  {
    // ดึงค่า PM จาก sensor
    uint16_t pm1 = pms.getPM1_0();
    pm2_5 = pms.getPM2_5();
    uint16_t pm10 = pms.getPM10();

    lastPm25 = pm2_5;
    hasPmReading = true;

    // แสดงค่าใน Serial Monitor
    Serial.print("PM1.0: ");
    Serial.print(pm1);
    Serial.println(" µg/m³");

    Serial.print("PM2.5: ");
    Serial.print(pm2_5);
    Serial.println(" µg/m³");

    Serial.print("PM10: ");
    Serial.print(pm10);
    Serial.println(" µg/m³");
    Serial.println("=================================");

    // ============================= ส่งข้อมูลไป Blynk ============================= //
    // ========================================================================== //
    // ส่งค่าไป Blynk ผ่าน Virtual Pin
    Blynk.virtualWrite(V0, pm1);
    Blynk.virtualWrite(V1, pm2_5);
    Blynk.virtualWrite(V2, pm10);

    payload.pm2_5 = pm2_5;
  }
  else
  {
    Serial.println("ไม่สามารถอ่านข้อมูลจาก PMS7003 ได้");
  }

  // อ่านข้อมูลจาก WeatherStation
  if (weatherStation.readData())
  {
    WeatherData weatherData = weatherStation.parseWeatherData();

    if (weatherData.isValid)
    {
      // แสดงค่าใน Serial Monitor
      Serial.print("Temperature: ");
      Serial.print(weatherData.temperature);
      Serial.println(" °C");

      Serial.print("Humidity: ");
      Serial.print(weatherData.humidity);
      Serial.println(" %");

      Serial.print("Wind Speed: ");
      Serial.print(weatherData.windSpeed);
      Serial.println(" m/s");

      Serial.print("Wind Direction: ");
      Serial.print(weatherData.windDirection);
      Serial.print(" ° (");
      Serial.print(weatherData.windDirectionText);
      Serial.println(")");

      Serial.print("Rainfall: ");
      Serial.print(weatherData.rainfall);
      Serial.println(" mm");

      Serial.print("Light: ");
      Serial.print(weatherData.light);
      Serial.println(" Lux");

      // ============================= ส่งข้อมูลไป Blynk ============================= //
      // ========================================================================== //
      Blynk.virtualWrite(V3, weatherData.temperature);
      Blynk.virtualWrite(V4, weatherData.humidity);
      Blynk.virtualWrite(V5, weatherData.windDirection);
      Blynk.virtualWrite(V6, weatherData.windSpeed);
      Blynk.virtualWrite(V7, weatherData.rainfall);
      Blynk.virtualWrite(V8, weatherData.light);
      Blynk.virtualWrite(V9, weatherData.windDirectionText);

      payload.temperature = weatherData.temperature;
      payload.humidity = weatherData.humidity;
      payload.windSpeed = weatherData.windSpeed;
      payload.windDirection = weatherData.windDirection;
      strlcpy(payload.windDirectionText, weatherData.windDirectionText.c_str(), sizeof(payload.windDirectionText));
      payload.rainfall = weatherData.rainfall;
      payload.light = weatherData.light;
    }
    else
    {
      Serial.println("ข้อมูล WeatherStation ไม่ถูกต้อง");
    }
  }
  else
  {
    Serial.println("ไม่สามารถอ่านข้อมูลจาก WeatherStation ได้");
  }

}

// ฟังก์ชันสำหรับส่งข้อมูลผ่าน ESP-NOW (ทุกๆ 5 วินาที)
void sendEspNowData()
{
  if (espNowReady)
  {
    if (sendEspNowPacket(payload))
    {
      
      Serial.println("=================================");
      Serial.println(payload.pm2_5);
      Serial.println(payload.temperature);
      Serial.println(payload.humidity);
      Serial.println(payload.windSpeed);
      Serial.println(payload.windDirection);
      Serial.println(payload.windDirectionText);
      Serial.println(payload.rainfall);
      Serial.println(payload.light);

      Serial.println("ส่งข้อมูลไปหน้าจอผ่าน ESP-NOW แล้ว");
    }
    else
    {
      Serial.println("ส่งข้อมูลไปหน้าจอผ่าน ESP-NOW ไม่สำเร็จ");
    }
  }
}

void setup()
{
  Serial.begin(115200);
  delay(1000);

  Serial.println("เริ่มต้นระบบ...");

  // เริ่มต้น DHT sensor
  delay(2000); // รอให้ DHT sensor พร้อมทำงาน

  // เริ่มต้น WeatherStation
  weatherStation.begin();
  delay(1000);

  // เริ่มต้น Serial สำหรับ PMS7003
  mySerial.begin(9600);

  // เชื่อมต่อ Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  if (!Blynk.connected())
  {
    Serial.println("เชื่อมต่อ Blynk ไม่สำเร็จ");
    return;
  }

  // เริ่มต้น ESP-NOW สำหรับส่งข้อมูลไปที่หน้าจอ
  espNowReady = initEspNow();
  if (!espNowReady)
  {
    Serial.println("เตือน: ESP-NOW ยังไม่พร้อม (ตรวจ MAC และค่า channel)");
  }

  // ตั้งเวลาให้อ่านและส่งข้อมูล Blynk ทุก ๆ SEND_DATA นาที
  timer.setInterval(SEND_DATA * 60000L, sendSensorData);
  
  // ตั้งเวลาให้ส่งข้อมูล ESP-NOW ทุก ๆ 5 วินาที
  timer.setInterval(5000L, sendEspNowData);

  Serial.println("เชื่อมต่อสำเร็จ!");
  sendSensorData();
}

void loop()
{
  Blynk.run();
  timer.run();
}