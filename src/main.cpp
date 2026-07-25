#include <Arduino.h>

#define AN_PIN 4
#define BUTTON_PIN 21
#define LED_PIN 12

enum State { AUTO = 0, ON = 1, OFF = 2 };
State currentState = AUTO;
const int THRESHOLD = 3500;

bool lastButtonState = HIGH;
const unsigned long debounceDelay = 50;

void setup() {
  Serial.begin(115200);
  delay(200);
  analogReadResolution(12);
  analogSetPinAttenuation(AN_PIN, ADC_11db);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
}

void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);

  // Виявлення натискання (фронт HIGH -> LOW) з дебаунсом
  if (lastButtonState == HIGH && buttonState == LOW) {
    delay(debounceDelay);
    buttonState = digitalRead(BUTTON_PIN);
    if (buttonState == LOW) {
      currentState = (State)((currentState + 1) % 3);  // 0 -> 1 -> 2 -> 0
    }
  }

  lastButtonState = buttonState;

  // Блок логіки станів
  if (currentState == AUTO) {
    int ldrValue = analogRead(AN_PIN);
    if (ldrValue < THRESHOLD) {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("Auto LED on");
    } else {
      digitalWrite(LED_PIN, LOW);
      Serial.println("Auto LED off");
    }
  }
  else if (currentState == ON) {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("On mode");
  }
  else if (currentState == OFF) {
    digitalWrite(LED_PIN, LOW);
    Serial.println("Off mode");
  }
}