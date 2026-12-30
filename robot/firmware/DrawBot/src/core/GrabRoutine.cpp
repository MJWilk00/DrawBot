#include "GrabRoutine.h"

namespace drawbot {

void GrabRoutine::reset() {
  phase_ = Phase::Idle;
  referenceMm_ = 0;
  since_ = 0;
  tries_ = 0;
  grabFailed_ = false;
}

void GrabRoutine::watch(uint16_t mm, uint32_t nowMs) {
  phase_ = Phase::Watching;
  referenceMm_ = mm;
  since_ = nowMs;
}

void GrabRoutine::giveUp(uint16_t mm, uint32_t nowMs) {
  tries_++;
  watch(mm, nowMs);
}

GrabRoutine::Phase GrabRoutine::update(bool blocked, uint16_t mm, bool fresh, Attachment* grabber,
                                       uint32_t nowMs) {
  if (phase_ == Phase::Grabbing) {
    // Afterwards the usual rule applies: go on only once the way stays clear.
    if (!grabber->holdsRobot()) {
      giveUp(mm, nowMs);
      grabFailed_ = true;
    }
    return phase_;
  }
  if (!blocked || !grabber) {
    reset();
    return phase_;
  }
  if (phase_ == Phase::Idle) watch(mm, nowMs);
  if (phase_ == Phase::BackingUp) {
    if (nowMs - since_ >= cfg_.backUpMs) watch(mm, nowMs);
    return phase_;
  }
  if (!fresh) return phase_;

  const int change = int(mm) - int(referenceMm_);
  if (phase_ == Phase::Watching) {
    if (mm >= cfg_.resumeMm || change > cfg_.steadyMm || change < -int(cfg_.steadyMm)) {
      watch(mm, nowMs);  // it moved or left: start watching again
    } else if (nowMs - since_ >= cfg_.watchMs && tries_ < cfg_.grabTries && grabber->canGrab()) {
      phase_ = grabFailed_ ? Phase::BackingUp : Phase::Approaching;
      grabFailed_ = false;
      referenceMm_ = mm;
      since_ = nowMs;
    }
    return phase_;
  }

  // Approaching: the distance should shrink slowly and smoothly.
  if (change > cfg_.steadyMm || change < -int(cfg_.steadyMm) ||
      nowMs - since_ > cfg_.approachTimeoutMs) {
    giveUp(mm, nowMs);
    return phase_;
  }
  // Average over a few readings, so one noisy reading does not stop it early.
  referenceMm_ = uint16_t((2 * referenceMm_ + mm + 1) / 3);
  if (referenceMm_ <= grabber->grabAtMm()) {
    phase_ = Phase::Grabbing;
    grabber->grab();
  }
  return phase_;
}

}  // namespace drawbot
