#pragma once
#include "../core/Grabber.h"
#include "Pins.h"
#include "ServoOut.h"

// The one-servo grabber, moved by a normal (180 degree) hobby servo.
// Not switched on. To use it, see the two marked lines in DrawBot.ino.
class ServoGrabber : public drawbot::Grabber {
 protected:
  bool beginServo() override { return servo_.begin(pins::kGrabber); }
  void moveServo(float degrees) override {
    servo_.pulse(kWaitUs + int((kDropUs - kWaitUs) * degrees / kDropAngle));
  }

 private:
  // TUNE both by hand, see docs/TUNING.md. These first guesses stay inside 1000
  // to 2000 us, because pushing a servo past its limit can strip its gears.
  static const int kWaitUs = 1000;  // pulse while waiting and driving
  static const int kDropUs = 2000;  // pulse at the drop, 175 degrees further
  ServoOut servo_;
};
