#pragma once
#include <stddef.h>

#include "Robot.h"

namespace drawbot {

// The robot's side of the messages listed in the control page's
// ROBOT_MESSAGES.md: one JSON object per message, each with a "type".
// One extra, for tuning over USB: {"type":"test_straight"} drives ahead for 3
// seconds.
// How they travel (Wi-Fi or USB) is decided outside this file.
class Messages {
 public:
  explicit Messages(Robot& robot) : robot_(robot), heardAt_(0), watching_(false) {}

  enum class Reply { None, Info, Status };  // what to send back right away
  // `remote` is true for Wi-Fi: from then on, silence stops the robot.
  Reply receive(const char* json, bool remote, uint32_t nowMs);
  void disconnected();          // the page closed: stop
  void update(uint32_t nowMs);  // stops the robot when the page went silent

  void writeInfo(char* out, size_t size) const;
  void writeStatus(char* out, size_t size) const;

 private:
  Robot& robot_;
  uint32_t heardAt_;
  bool watching_;
};

}  // namespace drawbot
