#include "mode.h"
#include "hw.h"
#include "stats.h"

// Завдання 2: time-based debounce, реалізований ПОЗА ISR.

static volatile uint32_t pending = 0;
static unsigned long lastEvent = 0;
static constexpr uint32_t DEBOUNCE_MS = 50;

static void IRAM_ATTR onEdge() {
    statsRawEdge();
    pending++;                 
}

static void enter() {
    pinMode(PIN_BTN, PIN_BTN_MODE);
    pending = 0;
    attachInterrupt(PIN_BTN, onEdge, FALLING);
    lastEvent = 0;
}

static void exit_() {
    detachInterrupt(PIN_BTN);
}

static void tick() {
    if (!pending) return;
    noInterrupts();
    pending = 0;
    interrupts();
    unsigned long now = millis();
    if (now - lastEvent >= DEBOUNCE_MS) {
        lastEvent = now;
        statsReaction();
        Serial.printf("реакцій: %u\n", statsReactions());
    }
}

const Mode mode_time = { "time-based", enter, exit_, tick };
