#include "ObstacleGuard.h"

namespace drawbot {

void ObstacleGuard::onReading(uint16_t mm, uint32_t nowMs) {
  mm_ = mm;
  if (mm <= cfg_.stopMm) {
    blocked_ = true;
    waiting_ = false;
  } else if (blocked_) {
    if (mm < cfg_.resumeMm) {
      waiting_ = false;
    } else if (!waiting_) {
      waiting_ = true;
      clearSince_ = nowMs;
    } else if (nowMs - clearSince_ >= cfg_.resumeAfterMs) {
      blocked_ = false;
      waiting_ = false;
    }
  }
}

float ObstacleGuard::speedFactor() const {
  if (mm_ >= cfg_.slowMm) return 1;
  if (mm_ <= cfg_.stopMm) return 0;
  // Never below half speed: servos stall and stutter when driven very slowly.
  return 0.5f + 0.5f * (mm_ - cfg_.stopMm) / float(cfg_.slowMm - cfg_.stopMm);
}

}  // namespace drawbot
