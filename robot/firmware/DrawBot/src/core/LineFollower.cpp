#include "LineFollower.h"

#include <math.h>

namespace drawbot {
namespace {
const int kSweeps = 4;
const float kCrossedPeak = 0.8f;   // saw the full line just before losing it
const float kPeakFadeMs = 400.0f;
}  // namespace

void LineFollower::reset() {
  state_ = State::Following;
  lineSide_ = 1;
  recentPeak_ = 0;
  sweep_ = 0;
  sweepDir_ = 1;
  headingDeg_ = 0;
  resume();
}

void LineFollower::resume() {
  hasLast_ = false;
  lastMatch_ = 0;
  unseenMs_ = 0;
  crossingMs_ = 0;
}

Drive LineFollower::update(float match, bool otherInk, uint32_t dtMs) {
  switch (state_) {
    case State::Following: return follow(match, otherInk, dtMs);
    case State::Searching: return search(match, dtMs);
    default:               return {0, 0};
  }
}

Drive LineFollower::follow(float match, bool otherInk, uint32_t dtMs) {
  if (otherInk) {
    crossingMs_ += dtMs;
    if (crossingMs_ < cfg_.crossingMs) {  // drive straight across it
      hasLast_ = false;
      return {cfg_.cruiseDrive, cfg_.cruiseDrive};
    }
  } else if (match >= cfg_.foundMatch) {
    crossingMs_ = 0;
  }

  recentPeak_ -= dtMs / kPeakFadeMs;
  if (match > recentPeak_) recentPeak_ = match;

  unseenMs_ = match < cfg_.lostMatch ? unseenMs_ + dtMs : 0;
  if (unseenMs_ >= cfg_.lostAfterMs) {
    startSearch();
    return search(match, dtMs);
  }

  const float error = cfg_.edgeTarget - match;  // positive: not enough line
  float rate = 0;
  if (hasLast_ && dtMs > 0) rate = (lastMatch_ - match) * 1000.0f / dtMs;
  lastMatch_ = match;
  hasLast_ = true;

  const float turn = lineSide_ * (cfg_.steerP * error + cfg_.steerD * rate);
  // Up to 0.5 off target is possible, so this reaches curveDrive at the limit.
  float offTarget = 2 * fabsf(error);
  if (offTarget > 1) offTarget = 1;
  const float forward =
      cfg_.cruiseDrive + (cfg_.curveDrive - cfg_.cruiseDrive) * offTarget;
  return {forward + turn, forward - turn};
}

void LineFollower::startSearch() {
  state_ = State::Searching;
  // If the full line went past just before it vanished, the sensor crossed it,
  // so the line is now on the other side.
  sweepDir_ = recentPeak_ > kCrossedPeak - cfg_.lostAfterMs / kPeakFadeMs
                  ? -lineSide_ : lineSide_;
  sweep_ = 0;
  headingDeg_ = 0;
}

Drive LineFollower::search(float match, uint32_t dtMs) {
  if (match >= cfg_.foundMatch) {
    // Turning right meets the line's left edge first, so the line is on the
    // right from there. Turning left is the mirror image.
    lineSide_ = sweepDir_;
    state_ = State::Following;
    recentPeak_ = 0;
    resume();
    return follow(match, false, dtMs);
  }
  headingDeg_ += sweepDir_ * cfg_.searchTurnDegPerSec * dtMs / 1000.0f;
  if (headingDeg_ * sweepDir_ >= cfg_.searchAnglesDeg[sweep_]) {
    sweepDir_ = -sweepDir_;
    if (++sweep_ >= kSweeps) {
      state_ = State::Lost;
      return {0, 0};
    }
  }
  return {sweepDir_ * cfg_.searchDrive, -sweepDir_ * cfg_.searchDrive};
}

}  // namespace drawbot
