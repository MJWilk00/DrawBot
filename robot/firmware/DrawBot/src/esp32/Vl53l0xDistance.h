#pragma once
#include <VL53L0X.h>
#include <Wire.h>

#include "../core/Hardware.h"
#include "Pins.h"

// Library: "VL53L0X" by Pololu.
class Vl53l0xDistance : public drawbot::DistanceSensor {
 public:
  bool begin() override {
    Wire1.begin(pins::kDistanceSda, pins::kDistanceScl, 400000);
    chip_.setBus(&Wire1);  // not the color sensor's wires: same address
    chip_.setTimeout(60);
    ok_ = chip_.init();
    if (ok_) chip_.startContinuous();
    return ok_;
  }
  bool read(uint16_t& mm) override {
    if (!ok_) return false;
    // Ask first whether a measurement is ready, so the loop never waits here.
    const uint8_t status = chip_.readReg(VL53L0X::RESULT_INTERRUPT_STATUS);
    if (chip_.last_status != 0 || (status & 0x07) == 0) return false;
    const uint16_t v = chip_.readRangeContinuousMillimeters();
    if (chip_.timeoutOccurred() || chip_.last_status != 0) return false;
    // The chip reports about 8190 when nothing reflects its light.
    mm = v >= 2000 ? uint16_t(kNothingInRange) : v;
    return true;
  }

 private:
  VL53L0X chip_;
  bool ok_ = false;
};
