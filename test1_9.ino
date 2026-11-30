#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// --- กำหนดขา Pin  ---
#define DHTPIN 14          // ขา DATA ของ DHT22
#define DHTTYPE DHT22     // รุ่นเซ็นเซอร์ DHT22
#define RAIN_PIN 34       // ขา AO ของ Rain Sensor (ถ้าต่อตามภาพล่าสุดให้เปลี่ยนเป็น 32)
#define SOIL_PIN 35       // ขา AO ของ Soil Moisture Sensor

// --- ตั้งค่าจอ OLED 0.96" ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

  // เริ่มต้นการทำงานจอ OLED (Address ปกติคือ 0x3C)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("ไม่พบจอ OLED! กรุณาตรวจสอบสาย SDA (21) และ SCL (22)"));
    for (;;); // หยุดรอถ้าหาจอไม่เจอ
  }

  // แสดงหน้าจอเริ่มต้น 2 วินาที
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(15, 25);
  display.println("System Testing...");
  display.display();
  delay(2000);
}

void loop() {
  // 1. อ่านค่าอุณหภูมิและความชื้นอากาศจาก DHT22
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // 2. อ่านค่าดิบ (0 - 4095) และแปลงเป็นเปอร์เซ็นต์ (0 - 100%)
  int rainRaw = analogRead(RAIN_PIN);
  int rainPercent = constrain(map(rainRaw, 4095, 1000, 0, 100), 0, 100);

  int soilRaw = analogRead(SOIL_PIN);
  int soilPercent = constrain(map(soilRaw, 4095, 1200, 0, 100), 0, 100);

  // --- แสดงผลใน Serial Monitor (พร้อมค่า Raw สำหรับเช็กเซ็นเซอร์) ---
  Serial.println("------------------------------------");
  if (isnan(temp) || isnan(hum)) {
    Serial.println("DHT22 : อ่านค่าไม่ได้ (เช็กสาย DATA หรือไฟเลี้ยง)");
  } else {
    Serial.printf("Temp  : %.1f C | Hum : %.1f %%\n", temp, hum);
  }
  Serial.printf("Rain  : %d %% (ค่าดิบ Raw: %d)\n", rainPercent, rainRaw);
  Serial.printf("Soil  : %d %% (ค่าดิบ Raw: %d)\n", soilPercent, soilRaw);

  // --- แสดงผลบนจอ OLED ---
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0, 0);
  display.println("TEST MODE (OFFLINE)");
  display.drawLine(0, 10, 128, 10, WHITE);

  display.setCursor(0, 16);
  if (isnan(temp) || isnan(hum)) {
    display.println("DHT22: Error!");
  } else {
    display.printf("Temp : %.1f C", temp);
    display.setCursor(0, 28);
    display.printf("Hum  : %.1f %%", hum);
  }

  display.setCursor(0, 40);
  display.printf("Soil : %d %%", soilPercent);

  display.setCursor(0, 52);
  if (rainPercent > 30) {
    display.printf("Rain : Wet (%d%%)", rainPercent);
  } else {
    display.printf("Rain : Dry (%d%%)", rainPercent);
  }
  
  display.display();

  // หน่วงเวลา 2 วินาทีก่อนอ่านค่ารอบถัดไป (DHT22 ต้องการเวลาพักอย่างน้อย 2 วิ)
  delay(2000);
}
