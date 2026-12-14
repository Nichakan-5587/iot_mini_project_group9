#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// --- กำหนดขา Pin ตามที่คุณต่อไว้ ---
#define DHTPIN 14         // ขา DATA ของ DHT22 (G14)
#define DHTTYPE DHT22     
#define RAIN_PIN 32       // ขา AO ของ Rain Sensor (G32)
#define SOIL_PIN 35       // ขา AO ของ Soil Moisture Sensor (G35)

// --- ตั้งค่าจอ OLED 128x64 (SDA=21, SCL=22) ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

  // เริ่มต้นการทำงานจอ OLED (Address ปกติคือ 0x3C)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("ไม่พบจอ OLED! เช็กสาย SDA (G21) และ SCL (G22)"));
    for (;;); 
  }

  // แสดงหน้าจอต้อนรับ
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(15, 25);
  display.println("Weather Station");
  display.setCursor(25, 38);
  display.println("Starting...");
  display.display();
  delay(2000);
}

void loop() {
  // 1. อ่านค่าจากเซ็นเซอร์ทั้งหมด
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  int rainRaw = analogRead(RAIN_PIN);
  int rainPercent = constrain(map(rainRaw, 4095, 1000, 0, 100), 0, 100);

  int soilRaw = analogRead(SOIL_PIN);
  int soilPercent = constrain(map(soilRaw, 4095, 1200, 0, 100), 0, 100);

  // 2. แสดงผลใน Serial Monitor
  Serial.println("==========================================");
  if (isnan(temp) || isnan(hum)) {
    Serial.println("DHT22 : Error!");
  } else {
    Serial.printf("Temp  : %.1f C | Hum : %.1f %%\n", temp, hum);
  }
  Serial.printf("Rain  : %d %% (Raw: %d)\n", rainPercent, rainRaw);
  Serial.printf("Soil  : %d %% (Raw: %d)\n", soilPercent, soilRaw);

  // 3. แสดงผลบนจอ OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  // ส่วนหัวจอ
  display.setCursor(0, 0);
  display.println("IOT WEATHER MONITOR");
  display.drawLine(0, 10, 128, 10, WHITE);

  // บรรทัดที่ 1-2: อุณหภูมิ และ ความชื้นอากาศ
  display.setCursor(0, 16);
  if (isnan(temp) || isnan(hum)) {
    display.println("Temp/Hum: DHT Error!");
  } else {
    display.printf("Temp : %.1f C", temp);
    display.setCursor(0, 28);
    display.printf("Hum  : %.1f %%", hum);
  }

  // บรรทัดที่ 3: ความชื้นในดิน
  display.setCursor(0, 40);
  display.printf("Soil : %d %%", soilPercent);

  // บรรทัดที่ 4: สถานะน้ำฝน
  display.setCursor(0, 52);
  if (rainPercent > 30) {
    display.printf("Rain : Raining (%d%%)", rainPercent);
  } else {
    display.printf("Rain : Dry (%d%%)", rainPercent);
  }

  display.display();
  delay(2000);
}