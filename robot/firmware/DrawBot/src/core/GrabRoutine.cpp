#include "GrabRoutine.h"

namespace drawbot {

void GrabRoutine::reset() {
  phase_ = Phase::Idle;
  aim_ = Aim::Left;
  aimed_ = false;
  referenceMm_ = 0;
  since_ = leftMs_ = backMs_ = 0;
  leaveAlone_ = false;
  tries_ = 0;
  grabFailed_ = false;
}

void GrabRoutine::watch(uint16_t mm, uint32_t nowMs) {
  phase_ = Phase::Watching;
  referenceMm_ = mm;
  since_ = nowMs;
}

void GrabRoutine::approach(uint16_t mm, uint32_t nowMs) {
  phase_ = Phase::Approaching;
  referenceMm_ = mm;
  since_ = nowMs;
}

void GrabRoutine::giveUp(uint16_t mm, uint32_t nowMs) {
  tries_++;
  watch(mm, nowMs);
}

int GrabRoutine::aimTurn() const {
  switch (aim_) {
    case Aim::Left:  return -1;
    case Aim::Right: return 1;
    case Aim::Back:  return -1;
    default:         return 0;
  }
}

void GrabRoutine::aimStep(Aim step, uint32_t nowMs) {
  aim_ = step;
  since_ = nowMs;
}

float GrabRoutine::aimDegrees(uint32_t ms) const {
  // The servos need a moment to change direction, which costs some of the turn.
  const float moving = ms > cfg_.turnAroundMs ? float(ms - cfg_.turnAroundMs) : 0;
  return cfg_.searchTurnDegPerSec * cfg_.aimDrive / cfg_.searchDrive * moving / 1000;
}

void GrabRoutine::aim(uint16_t mm, bool fresh, uint32_t nowMs) {
  const uint32_t spent = nowMs - since_;
  const bool outOfView = fresh && int(mm) > int(referenceMm_) + int(cfg_.aimEdgeMm);
  const bool tooFar = aimDegrees(spent) > cfg_.aimMaxDeg;
  switch (aim_) {
    case Aim::Left:
      if (outOfView || tooFar) {
        leaveAlone_ = !outOfView;  // still there after a wide turn: a wall
        leftMs_ = spent;
        aimStep(Aim::Right, nowMs);
      }
      break;
    case Aim::Right:
      if (leaveAlone_) {           // only turn back to where it began
        if (spent >= leftMs_) aimStep(Aim::Rest, nowMs);
      } else if (spent > leftMs_ && (outOfView || tooFar)) {
        // The left half was passed before that, so this is the right-hand edge.
        leaveAlone_ = tooFar;
        backMs_ = spent / 2;
        aimStep(Aim::Back, nowMs);
      }
      break;
    case Aim::Back:
      if (spent >= backMs_) aimStep(Aim::Rest, nowMs);
      break;
    case Aim::Rest:
      if (spent < cfg_.aimRestMs || !fresh) break;
      if (leaveAlone_ || mm >= cfg_.resumeMm) {
        giveUp(mm, nowMs);
      } else {
        aimed_ = true;
        approach(mm, nowMs);
      }
      break;
  }
}

GrabRoutine::Phase GrabRoutine::update(bool blocked, uint16_t mm, bool fresh, Attachment* grabber,
                                       uint32_t nowMs) {
  if (!grabber) return phase_;
  switch (phase_) {
    case Phase::Grabbing:
      // Afterwards the usual rule applies: go on only once the way stays clear.
      if (!grabber->holdsRobot()) {
        giveUp(mm, nowMs);
        grabFailed_ = true;
      }
      return phase_;
    case Phase::BackingUp:
      if (nowMs - since_ >= cfg_.backUpMs) watch(mm, nowMs);
      return phase_;
    case Phase::Aiming:
      aim(mm, fresh, nowMs);
      return phase_;
    case Phase::Approaching: {
      if (!fresh) return phase_;
      // The distance should shrink slowly and smoothly.
      const int change = int(mm) - int(referenceMm_);
      if (change > cfg_.steadyMm || change < -int(cfg_.steadyMm) ||
          nowMs - since_ > cfg_.approachTimeoutMs) {
        giveUp(mm, nowMs);
        return phase_;
      }
      // Average a few readings, so one noisy reading does not stop it early.
      referenceMm_ = uint16_t((2 * referenceMm_ + mm + 1) / 3);
      if (!aimed_) {
        if (referenceMm_ <= cfg_.aimAtMm) {
          phase_ = Phase::Aiming;
          aimStep(Aim::Left, nowMs);
        }
      } else if (referenceMm_ <= grabber->grabAtMm()) {
        phase_ = Phase::Grabbing;
        grabber->grab();
      }
      return phase_;
    }
    default: break;
  }

  if (!blocked) {
    reset();
    return phase_;
  }
  if (phase_ == Phase::Idle) watch(mm, nowMs);
  if (!fresh) return phase_;
  const int change = int(mm) - int(referenceMm_);
  if (mm >= cfg_.resumeMm || change > cfg_.steadyMm || change < -int(cfg_.steadyMm)) {
    watch(mm, nowMs);  // it moved or left: start watching again
    leaveAlone_ = false;
  } else if (nowMs - since_ >= cfg_.watchMs && !leaveAlone_ && tries_ < cfg_.grabTries &&
             grabber->canGrab()) {
    if (grabFailed_) {
      phase_ = Phase::BackingUp;
      since_ = nowMs;
    } else {
      aimed_ = false;
      approach(mm, nowMs);
    }
    grabFailed_ = false;
  }
  return phase_;
}

}  // namespace drawbot
