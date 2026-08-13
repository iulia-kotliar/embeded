#include "mode.h"
#include "hw.h"
#include "stats.h"

// Завдання 4: polling + debounce як машина станів. Переривань немає взагалі.
//
// Час використовується двічі й по-різному:
//   POLL_MS   — як часто взагалі дивимось на пін;
//   STABLE_MS — скільки рівень має протриматись, щоб йому повірити.
//
// statsRawEdges() у цьому режимі поверне 0, і це не баг: опитування раз на
// 5 мс фізично не бачить відскок тривалістю сотні мікросекунд.

enum class St : uint8_t { Released, MaybePress, Pressed, MaybeRelease };

static St       state       = St::Released;
static uint32_t last_poll   = 0;
static uint32_t state_since = 0;

static constexpr uint32_t POLL_MS   = 5;
static constexpr uint32_t STABLE_MS = 20;

static void enter() {
    pinMode(PIN_BTN, PIN_BTN_MODE);
    last_poll   = millis();
    state_since = millis();
    state       = (digitalRead(PIN_BTN) == BTN_PRESSED) ? St::Pressed : St::Released;
}

static void exit_() {
    // Переривань не вішали — знімати нічого.
}

static void tick() {
    uint32_t now = millis();
    if (now - last_poll < POLL_MS) return;
    last_poll = now;

    bool pressed = (digitalRead(PIN_BTN) == BTN_PRESSED);

    switch (state) {
        case St::Released:
            if (pressed) { state = St::MaybePress; state_since = now; }
            break;

        case St::MaybePress:
            if (!pressed) {
                state = St::Released;              // відскок, натискання не було
            } else if (now - state_since >= STABLE_MS) {
                state = St::Pressed;               // рівень устоявся — це натискання
                statsReaction();
                Serial.printf("реакцій: %u\n", statsReactions());
            }
            break;

        case St::Pressed:
            if (!pressed) { state = St::MaybeRelease; state_since = now; }
            break;

        case St::MaybeRelease:
            if (pressed) {
                state = St::Pressed;               // відскок під час утримання
            } else if (now - state_since >= STABLE_MS) {
                state = St::Released;              // відпускання підтверджене
            }
            break;
    }
}

const Mode mode_poll = { "polling+FSM", enter, exit_, tick };