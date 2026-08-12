#include <Arduino.h>

struct Blinker {
  const uint8_t pin;
  const unsigned long interval;
  unsigned long lastToggle;
  bool state;
};

Blinker blinkers[] = {
  {4, 200,  0, false},   // червоний
  {5, 500,  0, false},   // зелений
  {6, 1000, 0, false},   // жовтий
};

void setup() {
  for (Blinker &b : blinkers) {
    pinMode(b.pin, OUTPUT);
    digitalWrite(b.pin, LOW);
  }
}

void loop() {
  const unsigned long now = millis();

  for (Blinker &b : blinkers) {
    if (now - b.lastToggle >= b.interval) {
      b.lastToggle = now;
      b.state = !b.state;
      digitalWrite(b.pin, b.state);
    }
  }
}