#include "Grabber.h"

namespace drawbot {
namespace {
struct Pose { int arm, claw; };
const Pose kGrabAndHoist[] = {
    {Grabber::kArmParked, 100},  // already there: lets the wheels come to rest
    {Grabber::kArmParked, 0},  // open the claw
    {0, 0},                    // lower the arm
    {0, Grabber::kClawHold},   // hold the object
    {100, Grabber::kClawHold}, // swing up and over the robot
    {100, 0},                  // let go behind the robot
    {Grabber::kArmParked, 0},  // back to straight up
    {Grabber::kArmParked, 100},  // shut for driving
};
const int kPoses = sizeof(kGrabAndHoist) / sizeof(kGrabAndHoist[0]);

int toward(int from, int to, int step) {
  if (from < to) return from + step < to ? from + step : to;
  return from - step > to ? from - step : to;
}
}  // namespace

void Grabber::update(const RobotView& robot, uint32_t nowMs) {
  if (frozen_ && robot.running) frozen_ = false;
  if (step_ < 0 || frozen_) return;
  const Pose& pose = kGrabAndHoist[step_];
  if (settling_) {
    // Hold firmly before lifting, and be fully over the back before letting go.
    if (nowMs - movedAt_ < kSettleMs) return;
    settling_ = false;
    if (++step_ >= kPoses) {
      step_ = -1;
      finished_ = true;
    }
    return;
  }
  const bool nearDrop = pose.arm == 100 && arm_ >= 80;
  if (nowMs - movedAt_ < (nearDrop ? kSlowStepMs : kStepMs)) return;
  movedAt_ = nowMs;
  arm_ = toward(arm_, pose.arm, 1);
  claw_ = toward(claw_, pose.claw, kClawPerStep);
  moveJoints(arm_, claw_);
  settling_ = arm_ == pose.arm && claw_ == pose.claw;
}

}  // namespace drawbot
