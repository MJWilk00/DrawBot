#include "Robot.h"

#include <string.h>

namespace drawbot {

const char* stateText(RobotState s) {
  switch (s) {
    case RobotState::Stopped:   return "stopped";
    case RobotState::Following: return "following";
    case RobotState::Searching: return "searching";
    case RobotState::Blocked:   return "blocked";
    case RobotState::Approaching:
    case RobotState::Holding:   return "busy";  // working with an attachment
    case RobotState::Lost:      return "lost";
    default:                    return "error";
  }
}

Robot::Robot(const Config& cfg, ColorSensor& color, DistanceSensor& distance, DriveTrain& wheels)
    : cfg_(cfg), colorSensor_(color), distanceSensor_(distance), wheels_(wheels),
      follower_(cfg_), guard_(cfg_), grab_(cfg_), attachmentCount_(0), state_(RobotState::Stopped),
      fault_(""), wheelsReady_(false), raw_{0, 0, 0}, hasColor_(false),
      hasDistance_(false), view_{0, false, "none", {1, 1, 1}}, colorAt_(0), distanceAt_(0), stepAt_(0) {}

void Robot::begin(uint32_t nowMs) {
  wheelsReady_ = wheels_.begin();
  wheels_.stop();
  // A sensor that fails here never delivers a reading, so start() refuses.
  colorSensor_.begin();
  distanceSensor_.begin();
  for (int i = 0; i < attachmentCount_; i++) attachments_[i]->begin();
  colorAt_ = distanceAt_ = stepAt_ = nowMs;
}

void Robot::update(uint32_t nowMs) {
  const bool newColor = colorSensor_.read(raw_);
  if (newColor) {
    hasColor_ = true;
    colorAt_ = nowMs;
    view_ = line_.look(raw_);
  }
  uint16_t mm;
  const bool newDistance = distanceSensor_.read(mm);
  if (newDistance) {
    hasDistance_ = true;
    distanceAt_ = nowMs;
    guard_.onReading(mm, nowMs);
  }

  if (!still()) {
    if (nowMs - colorAt_ > cfg_.colorTimeoutMs) setFault("color sensor");
    else if (nowMs - distanceAt_ > cfg_.distanceTimeoutMs) setFault("distance sensor");
  }

  const RobotView now = {!still(), guard_.blocked(), guard_.distanceMm()};
  bool hold = false;
  for (int i = 0; i < attachmentCount_; i++) {
    attachments_[i]->update(now, nowMs);
    hold = hold || attachments_[i]->holdsRobot();
  }

  if (still()) {
    wheels_.stop();
    return;
  }
  const GrabRoutine::Phase phase =
      grab_.update(guard_.blocked(), guard_.distanceMm(), newDistance, grabber(), nowMs);
  const bool backUp = phase == GrabRoutine::Phase::BackingUp && !hold;
  const bool approach = phase == GrabRoutine::Phase::Approaching && !hold;
  hold = hold || phase == GrabRoutine::Phase::Grabbing;
  if (hold || (guard_.blocked() && !approach && !backUp)) {
    wheels_.stop();
    state_ = hold ? RobotState::Holding : RobotState::Blocked;
    follower_.resume();
    stepAt_ = nowMs;
    return;
  }
  if (backUp) {  // straight back, slowly
    const float v = -cfg_.cruiseDrive * cfg_.approachFactor;
    wheels_.drive(v, v);
    state_ = RobotState::Holding;
    follower_.resume();
    stepAt_ = nowMs;
    return;
  }
  if (approach && state_ != RobotState::Approaching) {
    state_ = RobotState::Approaching;
    follower_.resume();
    stepAt_ = nowMs;
  }
  if (!newColor) return;  // keep the last wheel speeds until there is news

  Drive d = follower_.update(view_.match, view_.otherInk, nowMs - stepAt_);
  stepAt_ = nowMs;
  if (approach) {
    // Creep along the line. If the line is out of view, go straight instead of
    // turning to search with an object right in front.
    if (follower_.state() != LineFollower::State::Following)
      d.left = d.right = cfg_.cruiseDrive;
    wheels_.drive(d.left * cfg_.approachFactor, d.right * cfg_.approachFactor);
    return;
  }
  switch (follower_.state()) {
    case LineFollower::State::Following: state_ = RobotState::Following; break;
    case LineFollower::State::Searching: state_ = RobotState::Searching; break;
    case LineFollower::State::Lost:
      state_ = RobotState::Lost;
      haltAll();
      return;
  }
  // A search turns on the spot, and its angles are timed, so do not slow it.
  const float f = state_ == RobotState::Searching ? 1 : guard_.speedFactor();
  wheels_.drive(d.left * f, d.right * f);
}

void Robot::start(uint32_t nowMs) {
  if (!still()) return;
  if (!wheelsReady_) return setFault("wheels");
  if (!hasColor_ || nowMs - colorAt_ > cfg_.colorTimeoutMs) return setFault("color sensor");
  if (!hasDistance_ || nowMs - distanceAt_ > cfg_.distanceTimeoutMs) return setFault("distance sensor");
  fault_ = "";
  follower_.reset();
  grab_.reset();
  stepAt_ = nowMs;
  state_ = RobotState::Following;
}

void Robot::stop() {
  haltAll();
  fault_ = "";
  state_ = RobotState::Stopped;
}

bool Robot::learnPaper() { return still() && hasColor_ && line_.learnPaper(raw_); }
bool Robot::learnLine() { return still() && hasColor_ && line_.learnLine(raw_); }

bool Robot::attach(Attachment& a) {
  if (attachmentCount_ >= kMaxAttachments) return false;
  attachments_[attachmentCount_++] = &a;
  return true;
}

Attachment* Robot::grabber() const {
  for (int i = 0; i < attachmentCount_; i++)
    if (attachments_[i]->grabAtMm() > 0) return attachments_[i];
  return nullptr;
}

bool Robot::runAttachment(const char* id, const char* action) {
  for (int i = 0; i < attachmentCount_; i++) {
    Attachment& a = *attachments_[i];
    if (strcmp(a.id(), id) != 0) continue;
    for (int k = 0; k < a.actionCount(); k++) {
      if (strcmp(a.action(k).id, action) == 0) {
        a.run(k);
        return true;
      }
    }
  }
  return false;
}

void Robot::setFault(const char* why) {
  haltAll();
  fault_ = why;
  state_ = RobotState::Error;
}

void Robot::haltAll() {
  wheels_.stop();
  for (int i = 0; i < attachmentCount_; i++) attachments_[i]->halt();
}

bool Robot::still() const {
  return state_ == RobotState::Stopped || state_ == RobotState::Lost || state_ == RobotState::Error;
}

}  // namespace drawbot
