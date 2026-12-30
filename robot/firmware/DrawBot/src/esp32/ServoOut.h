#pragma once
#include <Arduino.h>

// One hobby servo signal: a pulse 50 times a second, made by the ESP32 itself.
// Needs the esp32 Arduino board package 3.0 or newer (ledcAttach).
class ServoOut {
 public:
  bool begin(int pin) {
    pin_ = pin;
    return ledcAttach(pin, 50, kBits);
  }
  void pulse(int us) { ledcWrite(pin_, (uint32_t(us) << kBits) / 20000); }
  void off() { ledcWrite(pin_, 0); }  // no pulses: a wheel servo stops dead

 private:
  static const int kBits = 14;
  int pin_ = -1;
};
