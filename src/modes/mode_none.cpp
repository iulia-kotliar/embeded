#include "mode.h"
#include "hw.h"
#include "stats.h"

static volatile uint32_t pending = 0;

static void IRAM_ATTR onEdge() {
    statsRawEdge();
    pending++;                 
}

static void enter() {
    pinMode(PIN_BTN, PIN_BTN_MODE);
    pending = 0;
    attachInterrupt(PIN_BTN, onEdge, FALLING);
}

static void exit_() {
    detachInterrupt(PIN_BTN);
}

static void tick() {
    if (!pending) return;

    noInterrupts();
    uint32_t n = pending;
    pending = 0;
    interrupts();

    while (n--) statsReaction();
    Serial.printf("реакцій: %u\n", statsReactions());
}

const Mode mode_none = { "без debounce", enter, exit_, tick };
