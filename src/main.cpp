#include <Arduino.h>

const uint8_t PIN_RELAY = 4;
const uint8_t PIN_SENSE = 5;

#define RELAY_ON   HIGH
#define RELAY_OFF  LOW

const uint8_t  MEASUREMENTS    = 10;
const uint16_t RELEASE_WAIT_MS = 500;
const uint16_t TIMEOUT_MS      = 100;
const uint16_t STARTUP_MS      = 1000;

volatile uint32_t t_contact = 0;
volatile bool     captured  = false;
uint32_t t_trigger = 0;

void IRAM_ATTR onContactClosed() {
  if (!captured) {
    t_contact = micros();
    captured  = true;
  }
}

enum State { ST_STARTUP, ST_TRIGGER, ST_WAIT_CONTACT, ST_RELEASE, ST_DONE };
State state = ST_STARTUP;

uint32_t stateEnteredAt = 0;
uint32_t results[MEASUREMENTS];
uint8_t  count = 0;

void enterState(State s) {
  state = s;
  stateEnteredAt = millis();
}

bool elapsed(uint32_t ms) {
  return millis() - stateEnteredAt >= ms;
}

void printSummary() {
  uint32_t sum = 0, mn = results[0], mx = results[0];
  for (uint8_t i = 0; i < count; i++) {
    sum += results[i];
    if (results[i] < mn) mn = results[i];
    if (results[i] > mx) mx = results[i];
  }
  float avg = sum / (float)count;

  Serial.println("-----------------------------------");
  Serial.printf("Вимірювань: %u\n", count);
  Serial.printf("Середнє:    %.1f мкс  (%.2f мс)\n", avg, avg / 1000.0);
  Serial.printf("Мінімум:    %lu мкс  (%.2f мс)\n", mn, mn / 1000.0);
  Serial.printf("Максимум:   %lu мкс  (%.2f мс)\n", mx, mx / 1000.0);
  Serial.printf("Розкид:     %lu мкс\n", mx - mn);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_SENSE, INPUT_PULLUP);
  digitalWrite(PIN_RELAY, RELAY_OFF);
  pinMode(PIN_RELAY, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(PIN_SENSE), onContactClosed, FALLING);

  enterState(ST_STARTUP);
}

void loop() {
  switch (state) {

    case ST_STARTUP:
      if (elapsed(STARTUP_MS)) {
        Serial.println("=== Вимірювання часу спрацювання реле ===");
        Serial.println("N\tчас, мкс\tмс");
        enterState(ST_TRIGGER);
      }
      break;

    case ST_TRIGGER:
      captured  = false;
      t_trigger = micros();
      digitalWrite(PIN_RELAY, RELAY_ON);
      enterState(ST_WAIT_CONTACT);
      break;

    case ST_WAIT_CONTACT:
      if (captured) {
        uint32_t dt = t_contact - t_trigger;
        results[count] = dt;
        Serial.printf("%u\t%lu\t\t%.2f\n", count + 1, dt, dt / 1000.0);
        count++;
        digitalWrite(PIN_RELAY, RELAY_OFF);
        enterState(ST_RELEASE);
      } else if (elapsed(TIMEOUT_MS)) {
        Serial.println("-\tTIMEOUT — контакт не замкнувся");
        digitalWrite(PIN_RELAY, RELAY_OFF);
        enterState(ST_RELEASE);
      }
      break;

    case ST_RELEASE:
      if (elapsed(RELEASE_WAIT_MS)) {
        if (count >= MEASUREMENTS) {
          printSummary();
          enterState(ST_DONE);
        } else {
          enterState(ST_TRIGGER);
        }
      }
      break;

    case ST_DONE:
      break;
  }
}