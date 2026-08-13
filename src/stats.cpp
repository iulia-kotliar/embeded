#include "stats.h"
#include "hw.h"

static volatile uint32_t raw_edges = 0;
static uint32_t reactions = 0;
static uint16_t expected  = 10;
static bool     rc_on     = false;
static bool     led_state = false;

void statsReset() {
    noInterrupts();
    raw_edges = 0;
    interrupts();
    reactions = 0;
    led_state = false;
    digitalWrite(PIN_LED, LOW);
}

void statsSetExpected(uint16_t n) { expected = n; }
void statsSetRC(bool installed)   { rc_on = installed; }

void IRAM_ATTR statsRawEdge() { raw_edges++; }

void statsReaction() {
    reactions++;
    led_state = !led_state;
    digitalWrite(PIN_LED, led_state);
}

uint32_t statsReactions() { return reactions; }

uint32_t statsRawEdges() {
    noInterrupts();
    uint32_t v = raw_edges;
    interrupts();
    return v;
}

void statsPrintHeader() {
    Serial.println();
    Serial.println("режим          | RC  | натиснуто | реакцій | хибних | сирих фронтів");
    Serial.println("---------------+-----+-----------+---------+--------+--------------");
}

void statsPrintRow(const char* mode_name) {
    uint32_t r  = reactions;
    uint32_t re = statsRawEdges();
    long     bad = (long)r - (long)expected;

    Serial.printf("%-14s | %-3s | %-9u | %-7u | %+-6ld | ",
                  mode_name, rc_on ? "так" : "ні", expected, r, bad);

    if (re == 0) Serial.println("н/д");
    else         Serial.println(re);
}
