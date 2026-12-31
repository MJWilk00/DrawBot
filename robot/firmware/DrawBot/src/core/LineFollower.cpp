#include "LineFollower.h"

#include <math.h>

namespace drawbot {
namespace {
const float kCrossedPeak = 0.8f;   // saw the full line just before losing it
const float kPeakFadeMs = 400.0f;
const float kEdge = 0.65f;         // up to here the sensor is at the edge
const float kFull = 0.85f;         // from here it sees nothing but line
const float kSwitchTurn = 0.10f;
const uint32_t kSettledMs = 250;
const uint32_t kSteadyMs = 1000;
const float kUsualMs = 500.0f;
const float kBentMs = 600.0f;

// Share of a step to take so that an average follows over about `ms`.
float share(uint32_t dtMs, float ms) { return dtMs >= ms ? 1 : dtMs / ms; }
}  // namespace

void LineFollower::reset() {
  state_ = State::Following;
  lineSide_ = bestSide();
  recentPeak_ = 0;
  switching_ = false;
  steadyMs_ = 0;
  settled_ = false;
  usualTurn_ = 0;
  bentDeg_ = 0;
  sweep_ = 0;
  sweepDir_ = 1;
  headingDeg_ = 0;
  turnAroundLeftMs_ = 0;
  resume();
}

void LineFollower::resume() {
  hasLast_ = false;
  lastMatch_ = 0;
  unseenMs_ = 0;
  crossingMs_ = 0;
  sinceEdgeMs_ = 1000;  // full color at the start is not a crossing
  holdMs_ = 0;
  holding_ = false;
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

  steadyMs_ = match > 0.2f && match < 0.8f ? steadyMs_ + dtMs : 0;
  if (steadyMs_ >= kSettledMs) settled_ = true;

  // Crossings and corners. Right after a search the robot meets its own line at
  // an angle, which looks the same, so wait until it runs along the line.
  sinceEdgeMs_ = match < kEdge ? 0 : sinceEdgeMs_ + dtMs;
  if (match < kFull) {
    holding_ = false;
    holdMs_ = 0;
  } else if (settled_ && !switching_ && !holding_ && holdMs_ == 0 && sinceEdgeMs_ < cfg_.suddenMs) {
    holding_ = true;
  }
  if (holding_) {
    holdMs_ += dtMs;
    hasLast_ = false;
    if (holdMs_ < cfg_.holdMs) return steer(usualTurn_, cfg_.cruiseDrive, dtMs);
    holding_ = false;  // too long for a crossing: treat it as a bend after all
  }

  // After a search the robot may be on the wrong edge. Once it runs along the
  // line again, drive onto the line and let go of it on the other side.
  if (lineSide_ != bestSide() && !switching_ && steadyMs_ >= kSteadyMs) switching_ = true;
  if (switching_) {
    if (match < kFull) return steer(lineSide_ * kSwitchTurn, cfg_.cruiseDrive, dtMs);
    lineSide_ = bestSide();
    switching_ = false;
    hasLast_ = false;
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
  if (match >= cfg_.lostMatch) usualTurn_ += (turn - usualTurn_) * share(dtMs, kUsualMs);
  return steer(turn, forward, dtMs);
}

float LineFollower::degPerSec(const Drive& d) const {
  return (d.left - d.right) * cfg_.searchTurnDegPerSec / (2 * cfg_.searchDrive);
}

Drive LineFollower::steer(float turn, float forward, uint32_t dtMs) {
  const Drive d = {forward + turn, forward - turn};
  const Drive usual = {usualTurn_, -usualTurn_};
  bentDeg_ += (degPerSec(d) - degPerSec(usual)) * dtMs / 1000.0f;
  bentDeg_ -= bentDeg_ * share(dtMs, kBentMs);
  return d;
}

void LineFollower::startSearch() {
  state_ = State::Searching;
  // If the full line went past just before it vanished, the sensor crossed it,
  // so the line is now on the other side.
  sweepDir_ = recentPeak_ > kCrossedPeak - cfg_.lostAfterMs / kPeakFadeMs
                  ? -lineSide_ : lineSide_;
  sweep_ = 0;
  turnAroundLeftMs_ = 0;
  headingDeg_ = bentDeg_;  // measure from the way the line was going
}

Drive LineFollower::search(float match, uint32_t dtMs) {
  if (match >= cfg_.foundMatch) {
    // Turning right meets the line's left edge first, so the line is on the
    // right from there. Turning left is the mirror image.
    lineSide_ = sweepDir_;
    switching_ = false;
    steadyMs_ = 0;
    settled_ = false;
    usualTurn_ = 0;
    bentDeg_ = 0;
    state_ = State::Following;
    recentPeak_ = 0;
    resume();
    return follow(match, false, dtMs);
  }
  const uint32_t lost = dtMs < turnAroundLeftMs_ ? dtMs : turnAroundLeftMs_;
  turnAroundLeftMs_ -= lost;
  dtMs -= lost;
  headingDeg_ += sweepDir_ * cfg_.searchTurnDegPerSec * dtMs / 1000.0f;
  if (headingDeg_ * sweepDir_ >= cfg_.searchAnglesDeg[sweep_]) {
    sweepDir_ = -sweepDir_;
    turnAroundLeftMs_ = cfg_.turnAroundMs;
    if (++sweep_ >= Config::kSweeps) {
      state_ = State::Lost;
      return {0, 0};
    }
  }
  return {sweepDir_ * cfg_.searchDrive, -sweepDir_ * cfg_.searchDrive};
}

}  // namespace drawbot
