#pragma once
#include "Attachment.h"
#include "Config.h"

namespace drawbot {

// Decides what to do about something in front when a grabber is fitted: stop
// and watch, creep closer, aim at its middle, creep up to it, grab. Anything that
// moves, or is too wide to be a block, is left alone. If a grab leaves something
// in front, back up a little and try once more.
//
// Aiming: the distance sensor sees one spot, not left or right. So turn left
// until the object drops out of view, turn right until it drops out on the other
// side, then go back half as long. That works out the middle by time alone.
class GrabRoutine {
 public:
  enum class Phase { Idle, Watching, Aiming, Approaching, Grabbing, BackingUp };

  explicit GrabRoutine(const Config& c) : cfg_(c) { reset(); }
  void reset();
  // Call every loop. `fresh` is true when `mm` is a new distance reading.
  Phase update(bool blocked, uint16_t mm, bool fresh, Attachment* grabber, uint32_t nowMs);
  Phase phase() const { return phase_; }
  // While aiming: -1 turn left, 1 turn right, 0 stand still.
  int aimTurn() const;

 private:
  enum class Aim { Left, Right, Back, Rest };
  void watch(uint16_t mm, uint32_t nowMs);
  void approach(uint16_t mm, uint32_t nowMs);
  void giveUp(uint16_t mm, uint32_t nowMs);
  void aimStep(Aim step, uint32_t nowMs);
  void aim(uint16_t mm, bool fresh, uint32_t nowMs);
  float aimDegrees(uint32_t ms) const;

  const Config& cfg_;
  Phase phase_;
  Aim aim_;
  bool aimed_;
  uint16_t referenceMm_;
  uint32_t since_;
  uint32_t leftMs_, backMs_;
  bool leaveAlone_;    // not something to grab: only wait
  int tries_;
  bool grabFailed_;    // the last grab left something in front
};

}  // namespace drawbot
