#include <ESP32Servo.h>

const int SENSOR_PIN = 34;
const int SERVO_PIN  = 18;
const int BUZZER_PIN = 19;
const int LED_PIN    = 21;

// Calibrate these using Serial Monitor readings
const int LEVEL_CLOSE = 1200;  // above this -> close gate
const int LEVEL_OPEN  = 1000;  // below this -> reopen gate (hysteresis)

const int GATE_OPEN_ANGLE   = 0;
const int GATE_CLOSED_ANGLE = 90;

Servo gate;
bool gateClosed = false;

int readLevel() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(SENSOR_PIN);
    delay(5);
  }
  return sum / 10;
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  gate.attach(SERVO_PIN);
  gate.write(GATE_OPEN_ANGLE);
}

void loop() {
  int level = readLevel();
  Serial.println(level);

  if (!gateClosed && level > LEVEL_CLOSE) {
    gateClosed = true;
    gate.write(GATE_CLOSED_ANGLE);
  } else if (gateClosed && level < LEVEL_OPEN) {
    gateClosed = false;
    gate.write(GATE_OPEN_ANGLE);
  }

  if (gateClosed) {
    // Beep alarm: vehicles prohibited
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    delay(300);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    delay(300);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    delay(500);
  }
}
