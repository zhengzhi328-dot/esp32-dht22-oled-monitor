#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define DHTPIN 15
#define DHTTYPE DHT22
#define LED_PIN 2              // ESP32 onboard LED
#define TEMP_THRESHOLD 30.0    // High-temp alert threshold (°C)

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // Handle failed DHT22 readings gracefully
  if (isnan(temp) || isnan(hum)) {
    Serial.println("Error: Failed to read from DHT22 sensor!");
    digitalWrite(LED_PIN, LOW);

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Zhi's Monitor");
    display.drawLine(0, 10, 128, 10, WHITE);

    display.setCursor(0, 24);
    display.println("Sensor Error!");
    display.setCursor(0, 38);
    display.println("Check DHT22 wiring.");
    display.display();

    delay(2000);
    return;
  }

  // Serial Monitor output
  Serial.print("Temp: ");
  Serial.print(temp, 1);
  Serial.print(" C | Hum: ");
  Serial.print(hum, 1);
  Serial.println(" %");

  // Check temperature threshold
  bool highTempAlert = (temp > TEMP_THRESHOLD);
  digitalWrite(LED_PIN, highTempAlert ? HIGH : LOW);

  // Draw OLED UI
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(highTempAlert ? "ALERT: HIGH TEMP!" : "Zhi's Monitor");
  display.drawLine(0, 10, 128, 10, WHITE);

  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print("T: ");
  display.print(temp, 1);
  display.println(" C");

  display.setCursor(0, 42);
  display.print("H: ");
  display.print(hum, 1);
  display.println(" %");

  display.display();
  delay(2000); // Match DHT22 max sampling rate (0.5 Hz / 2 s interval)
}