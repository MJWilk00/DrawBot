#pragma once
#include "Hardware.h"

namespace drawbot {

enum class ColorName { Red, Green, Blue, Black };

const int kColors = 4;

const char* colorText(ColorName c);
bool colorFromText(const char* text, ColorName& out);

struct LineView {
  float match;      // how much of the line color is in view, 0 to 1
  bool otherInk;    // looking at ink, but not (only) the line color
  const char* seen; // closest color name, or "none" for paper
  Rgb rgb;          // compared with paper: 1, 1, 1 is paper
};

// Turns a raw color reading into what it means for following the line.
class LineColor {
 public:
  LineColor();
  void select(ColorName c) { name_ = c; }
  ColorName selected() const { return name_; }

  // Call with the sensor over bare paper. Cancels out room and LED light.
  bool learnPaper(const Rgb& raw);
  // Call with the sensor centered on the line. Replaces the built-in guess for
  // the selected color, and also accounts for how wide the marker is.
  bool learnLine(const Rgb& raw);

  LineView look(const Rgb& raw) const;

 private:
  Rgb inkOf(const Rgb& raw) const;  // light missing compared with paper
  Rgb paper_;
  Rgb ink_[kColors];
  ColorName name_;
};

}  // namespace drawbot
