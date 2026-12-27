// Motion Sensor Light
// Arduino Uno + HC-SR501 PIR sensor + LED
// PIR VCC -> 5V, GND -> GND, OUT -> D2
// D9 -> 220 ohm resistor -> LED anode; LED cathode -> GND

constexpr uint8_t PIR_PIN = 2;
constexpr uint8_t LED_PIN = 9;
constexpr unsigned long WARMUP_MS = 30000;

unsigned long startupMs;

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  startupMs = millis();
}

void loop() {
  // Allow the PIR sensor to stabilize after power-up.
  if (millis() - startupMs < WARMUP_MS) {
    digitalWrite(LED_PIN, LOW);
    return;
  }

  const bool motionDetected = digitalRead(PIR_PIN) == HIGH;
  digitalWrite(LED_PIN, motionDetected ? HIGH : LOW);
}
