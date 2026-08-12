# ESP32-S3 — Blink на Embedded C++

Класичний Arduino blink, переписаний без `delay()` — з класом `Led`, `enum class` для стану та неблокуючим superloop на `millis()`.

## Вимоги завдання

- [x] `enum class` для стану LED (`On` / `Off`)
- [x] `constexpr` для номера піну та періоду блимання
- [x] Без глобальних змінних (стан — локальні `static` у `loop()`)
- [x] Без `delay()` — неблокуючий superloop на `millis()`
- [x] Клас `Led` з методами `init()` та `set(LedState)`

## Залізо

| | |
|---|---|
| Плата | ESP32-S3 (N16R8) |
| LED | червоний 5 мм |
| Резистор | 220 Ом |

Схема: `GPIO4` → резистор → анод LED, катод → `GND`.

## Структура

```
src/
├── led.h       # enum class LedState, клас Led
├── led.cpp     # реалізація init() / set()
└── main.cpp    # константи, об'єкт led, таймінг у loop()
```

Клас відповідає лише за стан піну. Таймінг живе в `loop()` — тому `set()` приймає стан аргументом і нічого не рахує сам.

## Збірка

```bash
pio run              # компіляція
pio run -t upload    # прошивка
```

Або `platformio.ini`:

```ini
[env:esp32-s3-n16r8]
platform = espressif32
board = esp32-s3-devkitc-1
framework = arduino
```

## Нотатки

**`now - last_toggle >= BLINK_PERIOD`**, а не `now >= last_toggle + BLINK_PERIOD`. Беззнакове віднімання коректно переживає переповнення `millis()` через ~49 діб.

**`state == LedState::On ? HIGH : LOW`**, а не `static_cast<int>(state)`. Каст працює лише через збіг нумерацій `enum` і `HIGH`/`LOW`; явне порівняння не зламається при перестановці елементів і дає одну точку для інверсії під active-low схему.

**Об'єкт `led` — глобальний.** Неминуче для superloop: він мусить пережити межу між `setup()` і `loop()`. Анонімний namespace дає йому внутрішню лінковку.

## Демо

[![Дивитись відео](https://img.youtube.com/vi/FDXHEZybPog/0.jpg)](https://youtube.com/shorts/FDXHEZybPog)