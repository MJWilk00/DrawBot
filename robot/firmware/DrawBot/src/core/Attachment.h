#pragma once
#include <stdint.h>

namespace drawbot {

struct RobotView {
  bool running;         // started and not in a fault
  bool blocked;         // something is in front
  uint16_t distanceMm;  // 0xFFFF when nothing is in range
};

struct Action {
  const char* id;     // sent in messages, such as "up"
  const char* title;  // shown on the button, such as "Lift up"
};

// Base class for anything bolted to the front later, such as a lift.
// Write a subclass, then call robot.attach(...) in DrawBot.ino.
class Attachment {
 public:
  virtual ~Attachment() {}
  virtual const char* id() const = 0;     // sent in messages, such as "lift"
  virtual const char* title() const = 0;  // shown on the control page
  // The control page makes one button for each action.
  virtual int actionCount() const = 0;
  virtual Action action(int i) const = 0;
  virtual void run(int i) = 0;            // start action i
  virtual int finished() const = 0;       // last action completed, -1 for none
  virtual void begin() {}
  // Called every loop. Must return quickly: never use delay() in here.
  virtual void update(const RobotView& robot, uint32_t nowMs) = 0;
  // True keeps the wheels still, for example while lifting.
  virtual bool holdsRobot() const { return false; }
  // For attachments that pick up what is in front. The robot creeps up to
  // grabAtMm(), stops, calls grab(), and waits until holdsRobot() is false.
  virtual bool canGrab() const { return false; }
  virtual uint16_t grabAtMm() const { return 0; }
  virtual void grab() {}
  // The robot was stopped or has a fault. Freeze; do not drop a load.
  virtual void halt() {}
};

}  // namespace drawbot
