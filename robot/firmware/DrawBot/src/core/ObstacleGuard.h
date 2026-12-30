#pragma once
#include "Config.h"

namespace drawbot {

// Stops on a single close reading, but needs a steady clear view to go again.
class ObstacleGuard {
 public:
  explicit ObstacleGuard(const Config& c) : cfg_(c), blocked_(false), clearSince_(0), waiting_(false), mm_(0xFFFF) {}
  void onReading(uint16_t mm, uint32_t nowMs);
  bool blocked() const { return blocked_; }
  float speedFactor() const;  // 1 = full speed, smaller when something is near
  uint16_t distanceMm() const { return mm_; }

 private:
  const Config& cfg_;
  bool blocked_;
  uint32_t clearSince_;
  bool waiting_;
  uint16_t mm_;
};

}  // namespace drawbot
