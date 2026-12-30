#pragma once
#include "../core/Attachment.h"
#include "Pins.h"
#include "ServoOut.h"

// EXAMPLE attachment: a normal (180 degree) servo that raises a small arm.
// Not switched on. To use it, see the two marked lines in DrawBot.ino.
class ServoLift : public drawbot::Attachment {
 public:
  const char* id() const override { return "lift"; }
  const char* title() const override { return "Lifter"; }
  int actionCount() const override { return 2; }
  drawbot::Action action(int i) const override {
    return i == 0 ? drawbot::Action{"up", "Lift up"} : drawbot::Action{"down", "Put down"};
  }
  void begin() override { ready_ = servo_.begin(pins::kLift); }
  void run(int i) override {
    if (ready_) target_ = i == 0 ? 100 : 0;  // without a servo, never hold the robot
  }
  int finished() const override { return position_ == 100 ? 0 : position_ == 0 ? 1 : -1; }
  bool holdsRobot() const override { return position_ != target_; }
  void halt() override { target_ = position_; }  // freeze, keep the load up
  void update(const drawbot::RobotView&, uint32_t nowMs) override {
    if (!ready_ || nowMs - movedAt_ < 15 || position_ == target_) return;
    movedAt_ = nowMs;
    position_ += position_ < target_ ? 1 : -1;
    servo_.pulse(1000 + position_ * 10);  // TUNE: 1000 us is down, 2000 us is up
  }

 private:
  ServoOut servo_;
  bool ready_ = false;
  int position_ = 0;
  int target_ = 0;
  uint32_t movedAt_ = 0;
};
