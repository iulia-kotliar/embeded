#include <Arduino.h>

#define BUTTON_LEFT 15
#define BUTTON_RIGHT 3

volatile uint16_t counter_left = 0;
volatile uint16_t counter_right = 0;

uint16_t shown_left = 0;
uint16_t shown_right = 0;

void IRAM_ATTR reaction_left()  { counter_left++; }
void IRAM_ATTR reaction_right() { counter_right++; }

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON_LEFT), reaction_left, FALLING);
  attachInterrupt(digitalPinToInterrupt(BUTTON_RIGHT), reaction_right, FALLING);
}

void loop() {
  uint16_t l = counter_left;
  uint16_t r = counter_right;

  if (l != shown_left) {
    Serial.printf("LEFT:  total %u  (+%u)\n", l, (uint16_t)(l - shown_left));
    shown_left = l;
  }
  if (r != shown_right) {
    Serial.printf("RIGHT: total %u  (+%u)\n", r, (uint16_t)(r - shown_right));
    shown_right = r;
  }
  delay(50);
}