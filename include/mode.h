#pragma once
#include <Arduino.h>

// Спільний інтерфейс режиму.
//   enter() — налаштувати пін, повісити ISR, обнулити внутрішній стан
//   exit()  — обов'язково зняти ISR і все, що режим лишив по собі
//   tick()  — викликається з loop() без затримок

struct Mode {
    const char* name;
    void (*enter)();
    void (*exit)();
    void (*tick)();
};

extern const Mode mode_none;    // завдання 1: без debounce
extern const Mode mode_time;    // завдання 2: time-based, поза ISR
extern const Mode mode_state;   // завдання 3: state-based, перевірка рівня
extern const Mode mode_poll;    // завдання 4: polling + FSM, без переривань
