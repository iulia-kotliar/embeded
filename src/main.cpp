#include <Arduino.h>

#define AN_PIN 4
#define BUTTON_PIN 21
#define LED_PIN 12

const int THRESHOLD = 3500; 

enum State { OFF, ARMED, ALERT };
State currentState = OFF;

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
      if (currentState == OFF) {
        currentState = ARMED;
        Serial.println("Armed");
      } else {
        // З ARMED або ALERT кнопка скидає систему у вимкнений стан
        currentState = OFF;
        digitalWrite(LED_PIN, LOW);
        Serial.println("Off");
      }
    }
  }

  lastButtonState = buttonState;

  // Блок логіки станів
  if (currentState == OFF) {
    // Система вимкнена
    digitalWrite(LED_PIN, LOW);
  }
  else if (currentState == ARMED) {
    // Система на охороні
    digitalWrite(LED_PIN, LOW);
    int ldrValue = analogRead(AN_PIN);
    // Якщо світло перекрили (значення впало нижче порогу)
    if (ldrValue < THRESHOLD) {
      currentState = ALERT;  // АВТОМАТИЧНО перемикаємо стан на "ТРИВОГА"
      Serial.println("Alert");
    }
  }
  else if (currentState == ALERT) {
    // Тривога: світлодіод увімкнено постійно, чекаємо на скидання кнопкою
    digitalWrite(LED_PIN, HIGH);
  }
}