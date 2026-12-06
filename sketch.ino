#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 4          // GPIO 4 per Project Manual
#define DHTTYPE DHT22     // DHT22 Transducer
#define LEDPIN 2          // Red Alert LED on GPIO 2

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2); // Standard LCD1602 at address 0x27 (Page 14)

unsigned long previousMillis = 0;
const long interval = 2000; // Strict 2000ms rule to prevent self-heating

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  pinMode(LEDPIN, OUTPUT);
  digitalWrite(LEDPIN, LOW);

  // Initialize I2C LCD (SDA = GPIO 21, SCL = GPIO 22)
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Env Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  Serial.println("Smart Environmental Monitor Initialized...");
}

void loop() {
  unsigned long currentMillis = millis();

  // Non-blocking millis() timing loop (Page 12)
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("Failed to read from DHT sensor!");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Sensor Error!");
      return;
    }

    // 1. Render to Serial Monitor
    Serial.print("TEMP: ");
    Serial.print(temperature, 1);
    Serial.print(" °C | HUM: ");
    Serial.print(humidity, 1);
    Serial.println(" %");

    // 2. Render to 16x2 I2C LCD Screen
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature, 1);
    lcd.print((char)223); // Degree symbol
    lcd.print("C");

    lcd.setCursor(0, 1);
    lcd.print("Hum:  ");
    lcd.print(humidity, 1);
    lcd.print(" %");

    // 3. Control Alert LED
    if (temperature > 30.0) {
      digitalWrite(LEDPIN, HIGH);
      Serial.println("ALERT: High Temperature! LED ON");
    } else {
      digitalWrite(LEDPIN, LOW);
    }
  }
}
