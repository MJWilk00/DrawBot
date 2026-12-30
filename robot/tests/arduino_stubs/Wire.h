#pragma once
#include <Arduino.h>
struct TwoWire {
  bool begin(int sda, int scl, uint32_t frequency = 0);
};
extern TwoWire Wire, Wire1;
