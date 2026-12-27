#include <Servo.h>

// Arduino Uno pin assignments
constexpr uint8_t TRIG_PIN = 2;
constexpr uint8_t ECHO_PIN = 3;
constexpr uint8_t SERVO_PIN = 9;

// Adjust these angles to suit the lid mechanism before attaching the servo.
constexpr int CLOSED_ANGLE = 0;
constexpr int OPEN_ANGLE = 120;
constexpr float DETECTION_CM = 30.0;
constexpr unsigned long HOLD_OPEN_MS = 3000;
constexpr unsigned long SAMPLE_INTERVAL_MS = 80;
constexpr unsigned long ECHO_TIMEOUT_US = 25000;

Servo lidServo;
bool lidIsOpen = false;
unsigned long lastDetectionMs = 0;
unsigned long lastSampleMs = 0;

// Return a negative value when no echo is received.
float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  const unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) return -1.0;
  return duration * 0.0343 / 2.0;
}

void setLid(bool open) {
  if (open == lidIsOpen) return;
  lidIsOpen = open;
  lidServo.write(open ? OPEN_ANGLE : CLOSED_ANGLE);
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
  Serial.begin(9600);
  lidServo.attach(SERVO_PIN);
  lidServo.write(CLOSED_ANGLE);
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSampleMs < SAMPLE_INTERVAL_MS) return;
  lastSampleMs = now;

  const float distance = readDistanceCm();
  if (distance >= 2.0 && distance <= DETECTION_CM) {
    lastDetectionMs = now;
    setLid(true);
  }

  if (lidIsOpen && now - lastDetectionMs >= HOLD_OPEN_MS) {
    setLid(false);
  }

  Serial.print("Distance (cm): ");
  if (distance < 0) Serial.print("no echo");
  else Serial.print(distance, 1);
  Serial.println(lidIsOpen ? " | lid: open" : " | lid: closed");
}
