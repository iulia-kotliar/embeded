#pragma once
#include <stdint.h>

enum class LedState : uint8_t
{
  Off,
  On
};

class Led
{
public:
  explicit Led(uint8_t pin) : pin_(pin) {}

  void init() const;
  void set(LedState state) const;

private:
  uint8_t pin_;
};