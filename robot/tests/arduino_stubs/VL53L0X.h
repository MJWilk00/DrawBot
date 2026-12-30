#pragma once
#include <Wire.h>
struct VL53L0X {
  enum regAddr { RESULT_INTERRUPT_STATUS = 0x13 };
  uint8_t last_status;
  void setBus(TwoWire*);
  bool init(bool io_2v8 = true);
  uint8_t readReg(uint8_t reg);
  void startContinuous(uint32_t period_ms = 0);
  uint16_t readRangeContinuousMillimeters();
  void setTimeout(uint16_t);
  bool timeoutOccurred();
};
