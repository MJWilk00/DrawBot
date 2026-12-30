#pragma once
#include "../core/Grabber.h"
#include "Pins.h"
#include "ServoOut.h"

// The grabber moved by two normal (180 degree) hobby servos.
// Not switched on. To use it, see the two marked lines in DrawBot.ino.
class ServoGrabber : public drawbot::Grabber {
 protected:
  bool beginJoints() override { return arm_.begin(pins::kArm) && claw_.begin(pins::kClaw); }
  void moveJoints(int arm, int claw) override {
    arm_.pulse(between(kArmFrontUs, kArmBackUs, arm));
    claw_.pulse(between(kClawOpenUs, kClawClosedUs, claw));
  }

 private:
  // TUNE all four by hand, see docs/TUNING.md. These first guesses stay inside
  // 1000 to 2000 us, because pushing a servo past its limit can strip its gears.
  static const int kArmFrontUs = 1000;   // pulse at grab
  static const int kArmBackUs = 2000;    // pulse at drop, 180 degrees from grab
  static const int kClawOpenUs = 1500;
  static const int kClawClosedUs = 1645;  // only about 26 degrees from open
  static int between(int a, int b, int percent) { return a + (b - a) * percent / 100; }
  ServoOut arm_, claw_;
};
