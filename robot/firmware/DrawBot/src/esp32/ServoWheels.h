#pragma once
#include "../core/Hardware.h"
#include "Pins.h"
#include "ServoOut.h"

// Continuous-rotation servos (FS90R type), one per wheel, 2 or 4 wheels.
class ServoWheels : public drawbot::DriveTrain {
 public:
  bool begin() override {
    bool ok = true;
    for (int i = 0; i < kLeft; i++) ok = left_[i].begin(pins::kLeftWheels[i]) && ok;
    for (int i = 0; i < kRight; i++) ok = right_[i].begin(pins::kRightWheels[i]) && ok;
    return ok;
  }
  void drive(float left, float right) override {
    for (ServoOut& s : left_) set(s, left * kLeftScale, kLeftNeutralUs);
    // The right servos are mounted mirrored, so they turn the other way.
    for (ServoOut& s : right_) set(s, -right * kRightScale, kRightNeutralUs);
  }
  void stop() override {
    for (ServoOut& s : left_) s.off();
    for (ServoOut& s : right_) s.off();
  }

 private:
  // TUNE all of these, see docs/TUNING.md.
  static const int kLeftNeutralUs = 1500;
  static const int kRightNeutralUs = 1500;
  static constexpr float kLeftScale = 1.0f;   // lower the faster side
  static constexpr float kRightScale = 1.0f;
  static const int kDeadUs = 45;    // pulse change before the wheel moves at all
  static const int kRangeUs = 400;  // further change that gives full speed

  static void set(ServoOut& s, float v, int neutral) {
    if (v > 1) v = 1;
    if (v < -1) v = -1;
    if (v > -0.01f && v < 0.01f) return s.off();
    s.pulse(neutral + (v > 0 ? kDeadUs : -kDeadUs) + int(v * kRangeUs));
  }

  static const int kLeft = sizeof(pins::kLeftWheels) / sizeof(int);
  static const int kRight = sizeof(pins::kRightWheels) / sizeof(int);
  ServoOut left_[kLeft];
  ServoOut right_[kRight];
};
