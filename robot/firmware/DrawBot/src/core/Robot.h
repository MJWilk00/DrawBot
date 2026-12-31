#pragma once
#include "Attachment.h"
#include "Config.h"
#include "GrabRoutine.h"
#include "Hardware.h"
#include "LineColor.h"
#include "LineFollower.h"
#include "ObstacleGuard.h"

namespace drawbot {

enum class RobotState { Stopped, Following, Searching, Blocked, Approaching, Holding, Lost, Error };
const char* stateText(RobotState s);

// Connects sensors, behavior and wheels. Call update() as often as possible.
// Priority: stop command, fault, obstacle, attachment, then line following.
class Robot {
 public:
  static const int kMaxAttachments = 4;

  Robot(const Config& cfg, ColorSensor& color, DistanceSensor& distance, DriveTrain& wheels);

  void begin(uint32_t nowMs);
  void update(uint32_t nowMs);

  void start(uint32_t nowMs);
  void stop();
  // For balancing the wheels: drives ahead for 3 seconds, ignoring the line.
  // Still stops for obstacles and failed sensors.
  void testStraight(uint32_t nowMs);
  void selectColor(ColorName c) { line_.select(c); }
  bool learnPaper();  // only while stopped, sensor over bare paper
  bool learnLine();   // only while stopped, sensor centered on the line

  bool attach(Attachment& a);
  bool runAttachment(const char* id, const char* action);
  int attachmentCount() const { return attachmentCount_; }
  const Attachment& attachment(int i) const { return *attachments_[i]; }

  RobotState state() const { return state_; }
  ColorName color() const { return line_.selected(); }
  const LineView& view() const { return view_; }
  const Config& config() const { return cfg_; }
  uint16_t distanceMm() const { return guard_.distanceMm(); }
  const char* fault() const { return fault_; }  // empty when there is none

 private:
  void setFault(const char* why);
  void haltAll();
  bool still() const;
  Attachment* grabber() const;

  const Config& cfg_;
  ColorSensor& colorSensor_;
  DistanceSensor& distanceSensor_;
  DriveTrain& wheels_;
  LineColor line_;
  LineFollower follower_;
  ObstacleGuard guard_;
  GrabRoutine grab_;
  Attachment* attachments_[kMaxAttachments];
  int attachmentCount_;

  RobotState state_;
  const char* fault_;
  bool wheelsReady_;
  bool testing_;
  uint32_t testUntil_;
  Rgb raw_;
  bool hasColor_, hasDistance_;
  LineView view_;
  uint32_t colorAt_, distanceAt_, stepAt_;
};

}  // namespace drawbot
