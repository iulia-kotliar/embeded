#include <Arduino.h>
#include "led.h"

namespace {
constexpr uint8_t  LED_PIN      = 4;
constexpr uint32_t BLINK_PERIOD = 1000;   // мс

Led led(LED_PIN);
}  // namespace

void setup()
{
  led.init();
}

void loop()
{
  static uint32_t last_toggle = 0;
  static LedState state = LedState::Off;

  const uint32_t now = millis();
  if (now - last_toggle >= BLINK_PERIOD) {
    last_toggle = now;
    state = (state == LedState::Off) ? LedState::On : LedState::Off;
    led.set(state);
  }
}