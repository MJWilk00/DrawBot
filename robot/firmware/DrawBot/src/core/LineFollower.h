#pragma once
#include "Config.h"

namespace drawbot {

struct Drive {
  float left, right;
};

// Follows the EDGE of the line with one color sensor. In the middle of a line a
// single sensor cannot tell left from right; at the edge it can: too much color
// means drift one way, too little means drift the other way.
class LineFollower {
 public:
  enum class State { Following, Searching, Lost };

  explicit LineFollower(const Config& c) : cfg_(c) { reset(); }
  void reset();
  // Forgets timing after a pause, keeps what is known about the line.
  void resume();
  // otherInk: the sensor is over a different color, such as a crossing line.
  Drive update(float match, bool otherInk, uint32_t dtMs);
  State state() const { return state_; }

 private:
  Drive follow(float match, bool otherInk, uint32_t dtMs);
  Drive search(float match, uint32_t dtMs);
  void startSearch();
  int bestSide() const { return cfg_.sensorOnLeft ? 1 : -1; }
  float degPerSec(const Drive& d) const;
  Drive steer(float turn, float forward, uint32_t dtMs);

  const Config& cfg_;
  State state_;
  int lineSide_;       // where the line lies from the sensor: +1 right, -1 left
  float lastMatch_;
  bool hasLast_;
  float recentPeak_;   // highest match lately, fades with time
  uint32_t unseenMs_;
  uint32_t crossingMs_;
  uint32_t sinceEdgeMs_;  // time since the sensor last saw the edge or less
  uint32_t holdMs_;       // how long the current hold has lasted
  bool holding_;
  bool switching_;        // moving over to the better edge of the line
  uint32_t steadyMs_;     // time spent well on the edge
  bool settled_;          // running along the line since the last search
  float usualTurn_;       // average steering lately: the bend of the line
  float bentDeg_;         // how far recent steering turned off the line's way
  int sweep_;
  uint32_t turnAroundLeftMs_;  // the wheels are still changing direction
  int sweepDir_;       // +1 clockwise (right), -1 counterclockwise
  float headingDeg_;   // estimated, relative to where the search began
};

}  // namespace drawbot
