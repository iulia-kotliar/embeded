#include <Arduino.h>

#define AN_PIN 4

void setup() {
  Serial.begin(115200);
  delay(200);
  analogReadResolution(12);
  analogSetPinAttenuation(AN_PIN, ADC_11db);
}

void loop() {
  int raw = analogRead(AN_PIN);
  uint32_t mv = analogReadMilliVolts(AN_PIN);
  float volt = mv / 1000.0f;         
  float volt_naive = raw * 3.3f / 4096.0f; 
  Serial.printf("raw: %4d | calib: %.3f V | naive: %.3f V\n", raw, volt, volt_naive);
  delay(100);
}