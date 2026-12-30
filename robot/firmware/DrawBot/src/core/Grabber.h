#pragma once
#include "Attachment.h"

namespace drawbot {

// A front grabber with two servos: a claw, and an arm that swings from the
// floor in front, up and over the robot, to drop the object behind it.
// This holds the movements; a subclass only has to move the servos.
class Grabber : public Attachment {
 public:
  // GUESSES until the grabber is designed and printed. 0 to 100 per joint:
  // arm 0 = down in front, 100 = over the back. Claw 0 = open, 100 = closed.
  static const uint16_t kGrabAtMm = 45;  // TUNE object distance the claw can reach
  static const uint32_t kStepMs = 15;    // TUNE time to move a joint by 1

  const char* id() const override { return "grabber"; }
  const char* title() const override { return "Grabber"; }
  int actionCount() const override { return 1; }
  Action action(int) const override { return {"grab", "Grab and hoist over"}; }
  void run(int) override { grab(); }
  int finished() const override { return finished_ ? 0 : -1; }

  bool canGrab() const override { return ready_ && step_ < 0; }
  uint16_t grabAtMm() const override { return kGrabAtMm; }
  void grab() override {
    if (!canGrab()) return;
    step_ = 0;
    finished_ = false;
  }

  void begin() override {
    ready_ = beginJoints();
    if (ready_) moveJoints(arm_, claw_);
  }
  void update(const RobotView& robot, uint32_t nowMs) override;
  bool holdsRobot() const override { return step_ >= 0 && !frozen_; }
  // Freezes in place, so a stop never drops the object. The next start
  // carries on from the same point.
  void halt() override { frozen_ = step_ >= 0; }

 protected:
  virtual bool beginJoints() = 0;
  virtual void moveJoints(int arm, int claw) = 0;

 private:
  bool ready_ = false, finished_ = false, frozen_ = false;
  int step_ = -1;
  int arm_ = 0, claw_ = 0;
  uint32_t movedAt_ = 0;
};

}  // namespace drawbot
