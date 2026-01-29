#include <Arduino.h>

/* Fill in information from Blynk Device Info here */
#define BLYNK_TEMPLATE_ID "TMPL64q_ygDgE"
#define BLYNK_TEMPLATE_NAME "test"
#define BLYNK_AUTH_TOKEN "tRNFLzLrCcCUk8SC3ZiuyE_JxML8beux"

// WiFi credentials
char ssid[] = "lucky123_2.4G";
char pass[] = "212224236";

#define SEND_DATA 0.2 // กำหนดให้ส่งข้อมูล หน่วยเป็น นาที

#include <SoftwareSerial.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <PMS7003.h>
#include <WeatherStation.h>

// สร้าง Serial สำหรับ PMS7003
SoftwareSerial mySerial(19, 13); // RX, TX (เชื่อมต่อกับ PMS7003)

// สร้าง object ของ PMS7003 และ DHT
PMS7003 pms(&mySerial);

// สร้าง object ของ WeatherStation (Node, RX, TX, RE, DE)
WeatherStation weatherStation(Serial2, 18, 17, 21, 22);

BlynkTimer timer;

// ฟังก์ชันสำหรับส่งข้อมูลไป Blynk
void sendSensorData()
{
  // อ่านค่าจาก PMS7003
  if (pms.read())
  {
    // ดึงค่า PM จาก sensor
    uint16_t pm1 = pms.getPM1_0();
    uint16_t pm2_5 = pms.getPM2_5();
    uint16_t pm10 = pms.getPM10();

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

  // ตั้งเวลาให้อ่านและส่งข้อมูลทุก ๆ SEND_DATA นาที
  timer.setInterval(SEND_DATA * 60000L, sendSensorData);

  Serial.println("เชื่อมต่อสำเร็จ!");
  sendSensorData();
}

void loop()
{
  Blynk.run();
  timer.run();
}