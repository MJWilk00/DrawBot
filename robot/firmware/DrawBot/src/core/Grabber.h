#pragma once
#include "Attachment.h"

namespace drawbot {

// A front grabber with two servos: a claw, and an arm that swings from the
// floor in front, up and over the robot, to drop the object behind it.
// This holds the movements; a subclass only has to move the servos.
class Grabber : public Attachment {
 public:
  // From the first grabber design, not printed yet. 0 to 100 per joint:
  // arm 0 = down in front, 100 = over the back. Claw 0 = open, 100 = shut.
  static const int kArmParked = 78;      // straight up, 141 of 180 degrees
  static const int kClawHold = 80;       // TUNE just past touching the object
  // TUNE stop at this reading. The claw wants the object 55 mm from the sensor
  // plate, 8 mm either way, and the chip sits about 3 mm behind the plate.
  static const uint16_t kGrabAtMm = 59;
  static const uint32_t kStepMs = 22;    // TUNE time to move the arm by 1 (1.8 degrees)
  static const uint32_t kSettleMs = 300;   // let the servos catch up after a move
  static const int kClawPerStep = 4;     // the claw turns far less, so go faster
  static const uint32_t kSlowStepMs = 40;  // the last part of the swing over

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
  int arm_ = kArmParked, claw_ = 100;
  bool settling_ = false;
  uint32_t movedAt_ = 0;
};

}  // namespace drawbot
