#pragma once
#include <Adafruit_TCS34725.h>
#include <Wire.h>

#include "../core/Hardware.h"
#include "Pins.h"

// Library: "Adafruit TCS34725". Its read waits about 25 ms for each new
// measurement, which sets the pace of the whole control loop (about 40 a second).
class Tcs34725Color : public drawbot::ColorSensor {
 public:
  Tcs34725Color() : chip_(TCS34725_INTEGRATIONTIME_24MS, TCS34725_GAIN_4X) {}
  bool begin() override {
    Wire.begin(pins::kColorSda, pins::kColorScl, 400000);
    return ok_ = chip_.begin(TCS34725_ADDRESS, &Wire);
  }
  bool read(drawbot::Rgb& out) override {
    if (!ok_) return false;
    uint16_t r, g, b, c;
    chip_.getRawData(&r, &g, &b, &c);
    // 10240 is the most this chip can count in 24 ms. Zero, or a full or
    // impossible count, means a loose wire or too much light.
    if (c == 0 || c >= 10240) return false;
    out = {float(r), float(g), float(b)};
    return true;
  }

 private:
  Adafruit_TCS34725 chip_;
  bool ok_ = false;
};
