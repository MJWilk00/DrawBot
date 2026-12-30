#include "Grabber.h"

namespace drawbot {
namespace {
struct Pose { int arm, claw; };
const Pose kGrabAndHoist[] = {
    {0, 100},    // close the claw
    {100, 100},  // swing up and over the robot
    {100, 0},    // let go behind the robot
    {0, 0},      // come back to the front, open
};
const int kPoses = sizeof(kGrabAndHoist) / sizeof(kGrabAndHoist[0]);

int toward(int from, int to) { return from + (from < to) - (from > to); }
}  // namespace

void Grabber::update(const RobotView& robot, uint32_t nowMs) {
  if (frozen_ && robot.running) frozen_ = false;
  if (step_ < 0 || frozen_ || nowMs - movedAt_ < kStepMs) return;
  movedAt_ = nowMs;
  const Pose& pose = kGrabAndHoist[step_];
  arm_ = toward(arm_, pose.arm);
  claw_ = toward(claw_, pose.claw);
  moveJoints(arm_, claw_);
  if (arm_ == pose.arm && claw_ == pose.claw && ++step_ >= kPoses) {
    step_ = -1;
    finished_ = true;
  }
}

}  // namespace drawbot
