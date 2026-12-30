#include "Grabber.h"

namespace drawbot {

void Grabber::grab() {
  if (!canGrab()) return;
  step_ = Step::Rest;
  stepMs_ = 0;
  finished_ = false;
}

// Turns toward the target at a steady speed. True once it is there.
bool Grabber::swing(float target, uint32_t elapsedMs) {
  const float most = kDegPerSec * elapsedMs / 1000.0f;
  if (angle_ < target) angle_ = angle_ + most < target ? angle_ + most : target;
  else angle_ = angle_ - most > target ? angle_ - most : target;
  moveServo(angle_);
  return angle_ == target;
}

void Grabber::update(const RobotView& robot, uint32_t nowMs) {
  uint32_t elapsed = nowMs - updatedAt_;
  if (elapsed > 50) elapsed = 50;  // never jump after a slow loop
  updatedAt_ = nowMs;
  if (frozen_ && robot.running) frozen_ = false;
  if (step_ == Step::Waiting || frozen_) return;

  stepMs_ += elapsed;
  bool done = false;
  Step next = Step::Waiting;
  switch (step_) {
    case Step::Rest:      done = stepMs_ >= kRestMs;         next = Step::SwingOver; break;
    case Step::SwingOver: done = swing(kDropAngle, elapsed); next = Step::Drop; break;
    case Step::Drop:      done = stepMs_ >= kDropMs;         next = Step::SwingBack; break;
    case Step::SwingBack: done = swing(0, elapsed);          next = Step::Settle; break;
    default:              done = stepMs_ >= kSettleMs;       break;
  }
  if (!done) return;
  finished_ = next == Step::Waiting;
  step_ = next;
  stepMs_ = 0;
}

}  // namespace drawbot
