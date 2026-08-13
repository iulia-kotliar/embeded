#include <Arduino.h>
#include "hw.h"
#include "mode.h"
#include "stats.h"

static const Mode* const modes[] = { &mode_none, &mode_time, &mode_state, &mode_poll };
static constexpr uint8_t MODE_COUNT = sizeof(modes) / sizeof(modes[0]);

static uint8_t current = 0;

static void printHelp() {
    Serial.println();
    Serial.println("1..4 — режим (1 без debounce, 2 time, 3 state, 4 polling)");
    Serial.println("r    — обнулити лічильники й почати нову серію");
    Serial.println("p    — надрукувати рядок таблиці");
    Serial.println("c    — перемкнути позначку 'RC-фільтр припаяний'");
    Serial.println("n<N> — скільки натискань у серії (типово 10), напр. n20");
    Serial.println("h    — ця довідка");
}

static void switchMode(uint8_t idx) {
    if (idx >= MODE_COUNT) return;
    modes[current]->exit();
    current = idx;
    statsReset();
    modes[current]->enter();
    Serial.printf("\n>>> режим: %s | лічильники обнулено\n", modes[current]->name);
}

static void handleSerial() {
    if (!Serial.available()) return;
    int c = Serial.read();

    if (c >= '1' && c <= '0' + MODE_COUNT) { switchMode(c - '1'); return; }

    switch (c) {
        case 'r': statsReset(); Serial.println(">>> лічильники обнулено"); break;
        case 'p': statsPrintRow(modes[current]->name); break;
        case 'c': {
            static bool rc = false;
            rc = !rc;
            statsSetRC(rc);
            Serial.printf(">>> RC-фільтр: %s\n", rc ? "припаяний" : "немає");
            break;
        }
        case 'n': {
            uint16_t n = Serial.parseInt();
            if (n > 0) { statsSetExpected(n); Serial.printf(">>> натискань у серії: %u\n", n); }
            break;
        }
        case 'h': printHelp(); break;
        default: break;
    }
}

static bool     banner_shown = false;
static uint32_t link_up_at   = 0;

static void showBanner() {
    Serial.println("\n=== Дребезг контактів: порівняння методів ===");
    printHelp();
    statsPrintHeader();
    Serial.printf("\n>>> режим: %s\n", modes[current]->name);
}

static void bannerTick() {
    if (banner_shown) return;

    if (!Serial) { link_up_at = 0; return; }

    if (link_up_at == 0) { link_up_at = millis(); return; }
    if (millis() - link_up_at < 100) return;

    banner_shown = true;
    showBanner();
}

void setup() {
    Serial.begin(115200);
#if ARDUINO_USB_CDC_ON_BOOT
    Serial.setTxTimeoutMs(0);
#endif

    pinMode(PIN_LED, OUTPUT);
    digitalWrite(PIN_LED, LOW);

    modes[current]->enter();
}

void loop() {
    bannerTick();
    handleSerial();
    modes[current]->tick();
}