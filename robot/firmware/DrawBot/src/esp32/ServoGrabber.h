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
  // TUNE all four to the printed grabber, starting near 1500.
  static const int kArmFrontUs = 1000, kArmBackUs = 2000;
  static const int kClawOpenUs = 1200, kClawClosedUs = 1800;
  static int between(int a, int b, int percent) { return a + (b - a) * percent / 100; }
  ServoOut arm_, claw_;
};
