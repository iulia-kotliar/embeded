#include <Arduino.h>

#define RED_LED_PIN 21
#define BLUE_LED_PIN 40
#define BUTTON_PIN 5
#define BOOT_BUTTON_PIN 0

enum Mode { NONE, SLOW, FAST };
Mode currentMode = NONE;

bool lastButtonState = HIGH;
bool lastBootState = HIGH;

const unsigned long debounceDelay = 50;

void setup() {
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BLUE_LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BLUE_LED_PIN, LOW);

  Serial.begin(115200);
}

void checkButton(int pin, bool &lastState, Mode modeToSet, const char* label){
  bool state = digitalRead(pin);

  if (lastState == HIGH && state == LOW) {
    delay(debounceDelay);
    state = digitalRead(pin);
    if (state == LOW) {
      currentMode = modeToSet;
      Serial.print(label);
      Serial.println(" pressed -> mode changed");
    }
  }

  lastState = state;
}

// Returns true if it detected & handled the combo press
bool checkBothButtons(){
  bool buttonState = digitalRead(BUTTON_PIN);
  bool bootState = digitalRead(BOOT_BUTTON_PIN);

  // Trigger only on the transition into "both pressed"
  bool wasBothUp = (lastButtonState == HIGH) || (lastBootState == HIGH);
  bool isBothDown = (buttonState == LOW) && (bootState == LOW);

  if (wasBothUp && isBothDown) {
    delay(debounceDelay);
    buttonState = digitalRead(BUTTON_PIN);
    bootState = digitalRead(BOOT_BUTTON_PIN);
    if (buttonState == LOW && bootState == LOW) {
      currentMode = NONE;
      Serial.println("Both buttons pressed -> mode NONE");
      lastButtonState = LOW;
      lastBootState = LOW;
      return true;
    }
  }

  return false;
}

void blink(unsigned long delayTime){
  digitalWrite(RED_LED_PIN, HIGH);
  digitalWrite(BLUE_LED_PIN, LOW);
  delay(delayTime);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BLUE_LED_PIN, HIGH);
  delay(delayTime);
}

void loop() {
  if (!checkBothButtons()) {
    checkButton(BUTTON_PIN, lastButtonState, FAST, "External button");
    checkButton(BOOT_BUTTON_PIN, lastBootState, SLOW, "BOOT button");
  }

  switch (currentMode) {
    case FAST:
      blink(50);
      break;
    case SLOW:
      blink(500);
      break;
    case NONE:
      digitalWrite(RED_LED_PIN, LOW);
      digitalWrite(BLUE_LED_PIN, LOW);
      break;
  }
}