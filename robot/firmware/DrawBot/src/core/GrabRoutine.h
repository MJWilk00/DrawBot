#pragma once
#include "Attachment.h"
#include "Config.h"

namespace drawbot {

// Decides what to do about something in front when a grabber is fitted:
// stop and watch, creep up to it, stop close, grab. Anything that moves while
// being watched or approached, such as another robot, is left alone. If a grab
// leaves something in front, back up a little and try once more.
class GrabRoutine {
 public:
  enum class Phase { Idle, Watching, Approaching, Grabbing, BackingUp };

  explicit GrabRoutine(const Config& c) : cfg_(c) { reset(); }
  void reset();
  // Call every loop. `fresh` is true when `mm` is a new distance reading.
  Phase update(bool blocked, uint16_t mm, bool fresh, Attachment* grabber, uint32_t nowMs);
  Phase phase() const { return phase_; }

 private:
  void watch(uint16_t mm, uint32_t nowMs);
  void giveUp(uint16_t mm, uint32_t nowMs);

  const Config& cfg_;
  Phase phase_;
  uint16_t referenceMm_;
  uint32_t since_;
  int tries_;
  bool grabFailed_;   // the last grab left something in front
};

}  // namespace drawbot
