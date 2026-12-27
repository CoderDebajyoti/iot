// Smart Plant Monitoring System
// Arduino Uno, DHT22, analog soil moisture sensor, 16x2 I2C LCD, servo valve
//
// DHT22: DATA -> D2, VCC -> 5V, GND -> GND
// Bare DHT22: 10k pull-up between DATA and VCC.
// Soil sensor: AO -> A0, VCC and GND per sensor specifications.
// LCD: SDA -> A4, SCL -> A5, VCC -> 5V, GND -> GND.
// Servo: signal -> D9, regulated 5V external supply, common ground with Uno.
//
// Libraries: Adafruit DHT sensor library, Adafruit Unified Sensor,
// LiquidCrystal_I2C and the Arduino Servo library.
// Calibrate soil readings and servo angles before connecting a water valve.
// Test with water disconnected first. A stuck valve can cause flooding.

#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

constexpr uint8_t DHT_PIN = 2;
constexpr uint8_t SOIL_PIN = A0;
constexpr uint8_t SERVO_PIN = 9;
constexpr uint8_t LCD_ADDRESS = 0x27;  // Some displays use 0x3F.
constexpr int SOIL_DRY_RAW = 800;
constexpr int SOIL_WET_RAW = 350;
constexpr int WATER_BELOW_PERCENT = 30;
constexpr int VALVE_CLOSED_ANGLE = 0;
constexpr int VALVE_OPEN_ANGLE = 90;
constexpr unsigned long SAMPLE_MS = 2000;
constexpr unsigned long WATER_MS = 2000;
constexpr unsigned long COOLDOWN_MS = 30UL * 60UL * 1000UL;
constexpr unsigned long PAGE_MS = 3000;

DHT dht(DHT_PIN, DHT22);
LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);
Servo valve;

unsigned long lastSampleMs = 0;
unsigned long wateringStartedMs = 0;
unsigned long lastWateringEndedMs = 0;
bool watering = false;
bool hasWatered = false;
float temperatureC = NAN;
float humidity = NAN;
int soilPercent = -1;

void printLine(uint8_t row, const char *message) {
  lcd.setCursor(0, row);
  uint8_t i = 0;
  while (i < 16 && message[i]) {
    lcd.print(message[i++]);
  }
  while (i++ < 16) lcd.print(' ');
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.init();
  lcd.backlight();
  valve.attach(SERVO_PIN);
  valve.write(VALVE_CLOSED_ANGLE);
  printLine(0, "Plant monitor");
  printLine(1, "Starting...");
  delay(SAMPLE_MS);
}

void loop() {
  const unsigned long now = millis();

  // Close the valve promptly, independent of the sensor sampling interval.
  if (watering && now - wateringStartedMs >= WATER_MS) {
    valve.write(VALVE_CLOSED_ANGLE);
    watering = false;
    hasWatered = true;
    lastWateringEndedMs = now;
  }

  if (now - lastSampleMs >= SAMPLE_MS) {
    lastSampleMs = now;
    temperatureC = dht.readTemperature();
    humidity = dht.readHumidity();
    const int raw = analogRead(SOIL_PIN);
    soilPercent = constrain(map(raw, SOIL_DRY_RAW, SOIL_WET_RAW, 0, 100), 0L, 100L);

    // Reject extreme ADC readings and limit repeated watering.
    const bool soilReadingPlausible = raw > 5 && raw < 1018;
    const bool cooldownComplete = !hasWatered || now - lastWateringEndedMs >= COOLDOWN_MS;
    if (soilReadingPlausible && soilPercent < WATER_BELOW_PERCENT &&
        !watering && cooldownComplete) {
      valve.write(VALVE_OPEN_ANGLE);
      watering = true;
      wateringStartedMs = now;
    }

    Serial.print("Temp C: ");
    Serial.print(temperatureC);
    Serial.print(" | Humidity %: ");
    Serial.print(humidity);
    Serial.print(" | Soil raw: ");
    Serial.print(raw);
    Serial.print(" | Soil %: ");
    Serial.print(soilPercent);
    Serial.println(watering ? " | Watering" : " | Valve closed");

    if (!soilReadingPlausible) soilPercent = -1;
  }

  // Alternate climate and soil/valve pages on the 16x2 display.
  static unsigned long lastPageMs = 0;
  static bool soilPage = false;
  if (now - lastPageMs >= PAGE_MS) {
    lastPageMs = now;
    soilPage = !soilPage;
  }

  char line[17];
  if (soilPage) {
    if (soilPercent < 0) printLine(0, "Check soil sensor");
    else {
      snprintf(line, sizeof(line), "Soil: %d%%", soilPercent);
      printLine(0, line);
    }
    printLine(1, watering ? "Valve: open" : "Valve: closed");
  } else if (isnan(temperatureC) || isnan(humidity)) {
    printLine(0, "DHT read error");
    printLine(1, "Check sensor");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperatureC, 1);
    lcd.print(" C   ");
    lcd.setCursor(0, 1);
    lcd.print("Humidity: ");
    lcd.print(humidity, 0);
    lcd.print("%   ");
  }
  delay(100);
}

