#pragma once
#include "Attachment.h"

namespace drawbot {

// A front grabber with ONE servo. A bucket hangs low in front. The first part of
// the swing closes a thumb on the object, the rest lifts it over the robot and
// lets it slide down behind. This holds the movement; a subclass only has to
// turn the servo.
//
// The numbers come from the simulated design, version 2, not printed yet.
// Angles are in degrees of servo travel from the waiting position.
class Grabber : public Attachment {
 public:
  static const int kDropAngle = 175;        // over the back, 165 at the very least
  static const int kDegPerSec = 90;         // TUNE 60 to 150 worked in simulation
  static const uint32_t kRestMs = 600;      // let the wheels come to rest first
  static const uint32_t kDropMs = 1000;     // let the object slide out
  static const uint32_t kSettleMs = 500;    // let the bucket stop swinging
  // TUNE start grabbing at this reading. The robot rolls a few mm further, and
  // should end up at a reading of about 66 mm, between 60 and 72.
  static const uint16_t kGrabAtMm = 70;

  const char* id() const override { return "grabber"; }
  const char* title() const override { return "Grabber"; }
  int actionCount() const override { return 1; }
  Action action(int) const override { return {"grab", "Grab and hoist over"}; }
  void run(int) override { grab(); }
  int finished() const override { return finished_ ? 0 : -1; }

  bool canGrab() const override { return ready_ && step_ == Step::Waiting; }
  uint16_t grabAtMm() const override { return kGrabAtMm; }
  void grab() override;

  void begin() override {
    ready_ = beginServo();
    if (ready_) moveServo(0);
  }
  void update(const RobotView& robot, uint32_t nowMs) override;
  bool holdsRobot() const override { return step_ != Step::Waiting && !frozen_; }
  // Freezes in place, so a stop never drops the object. The next start
  // carries on from the same point.
  void halt() override { frozen_ = step_ != Step::Waiting; }

 protected:
  virtual bool beginServo() = 0;
  virtual void moveServo(float degrees) = 0;

 private:
  enum class Step { Waiting, Rest, SwingOver, Drop, SwingBack, Settle };
  bool swing(float target, uint32_t elapsedMs);

  bool ready_ = false, finished_ = false, frozen_ = false;
  Step step_ = Step::Waiting;
  float angle_ = 0;
  uint32_t stepMs_ = 0;      // time spent in this step
  uint32_t updatedAt_ = 0;
};

}  // namespace drawbot
