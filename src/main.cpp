#include <Arduino.h>

#define BLUE_LED_PIN 39
#define RED_LED_PIN 36

void setup() {
  pinMode(BLUE_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BLUE_LED_PIN, LOW);
}

void loop() {
  // Червоний - подвійний спалах
  digitalWrite(RED_LED_PIN, HIGH);
  delay(50);
  digitalWrite(RED_LED_PIN, LOW);
  delay(50);
  digitalWrite(RED_LED_PIN, HIGH);
  delay(50);
  digitalWrite(RED_LED_PIN, LOW);
  delay(150);

  // Синій - подвійний спалах
  digitalWrite(BLUE_LED_PIN, HIGH);
  delay(50);
  digitalWrite(BLUE_LED_PIN, LOW);
  delay(50);
  digitalWrite(BLUE_LED_PIN, HIGH);
  delay(50);
  digitalWrite(BLUE_LED_PIN, LOW);
  delay(150);
}