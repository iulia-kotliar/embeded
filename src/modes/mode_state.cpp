#include "mode.h"
#include "hw.h"
#include "stats.h"

static bool btn_state = false;
static volatile uint32_t pending = 0;

static void IRAM_ATTR onEdge() {
    statsRawEdge();
    pending++;                 
}

static void enter() {
    pinMode(PIN_BTN, PIN_BTN_MODE);
    pending = 0;
    btn_state = (digitalRead(PIN_BTN) == BTN_PRESSED);
    attachInterrupt(PIN_BTN, onEdge, FALLING);
}

static void tick() {
    bool now = (digitalRead(PIN_BTN) == BTN_PRESSED);

    if (now == btn_state) return;   // стан не змінився

    btn_state = now;                // перехід стався — оновлюємо завжди

    if (now) {                      // але рахуємо лише натискання
        statsReaction();
        Serial.printf("реакцій: %u\n", statsReactions());
    }
}

static void exit_() {
    detachInterrupt(PIN_BTN);
}

const Mode mode_state = { "state-based", enter, exit_, tick };
