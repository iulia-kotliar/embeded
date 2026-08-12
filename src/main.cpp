#include <Arduino.h>

const uint8_t PIN_RELAY = 18;
const uint8_t PIN_SENSE = 19;

void setup()
{
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_SENSE, INPUT_PULLUP);
}

bool contactClosed() {
  return digitalRead(PIN_SENSE) == LOW;
}

bool setRelay(bool on, uint16_t timeoutMs = 50) {
  digitalWrite(PIN_RELAY, on ? HIGH : LOW);   // залежить від active-HIGH/LOW твого модуля
  uint32_t t0 = millis();
  while (millis() - t0 < timeoutMs) {
    if (contactClosed() == on) {
      delay(5);                                // перечекати брязкіт
      return contactClosed() == on;            // підтвердити
    }
  }
  return false;   // контакт не перекинувся — залипання або обрив котушки
}

void loop()
{

}