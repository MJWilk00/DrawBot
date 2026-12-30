#include "LineColor.h"

#include <math.h>
#include <string.h>

namespace drawbot {
namespace {

const float kMinInk = 0.12f;       // fainter than this is just paper
const float kMaxOffColor = 0.30f;  // share of the ink allowed to be "wrong" color

float dot(const Rgb& a, const Rgb& b) { return a.r * b.r + a.g * b.g + a.b * b.b; }
float length(const Rgb& a) { return sqrtf(dot(a, a)); }

// Light each marker absorbs in red, green and blue. GUESSES until measured.
Rgb presetInk(ColorName c) {
  switch (c) {
    case ColorName::Red:   return {0.15f, 0.75f, 0.70f};
    case ColorName::Green: return {0.75f, 0.30f, 0.65f};
    case ColorName::Blue:  return {0.80f, 0.60f, 0.20f};
    default:               return {0.88f, 0.88f, 0.88f};
  }
}

}  // namespace

const char* colorText(ColorName c) {
  switch (c) {
    case ColorName::Red:   return "red";
    case ColorName::Green: return "green";
    case ColorName::Blue:  return "blue";
    default:               return "black";
  }
}

bool colorFromText(const char* text, ColorName& out) {
  const ColorName all[] = {ColorName::Red, ColorName::Green, ColorName::Blue,
                           ColorName::Black};
  for (ColorName c : all) {
    if (strcmp(text, colorText(c)) == 0) {
      out = c;
      return true;
    }
  }
  return false;
}

LineColor::LineColor() : paper_{1000, 1000, 1000}, name_(ColorName::Red) {
  for (int i = 0; i < kColors; i++) ink_[i] = presetInk(ColorName(i));
}

bool LineColor::learnPaper(const Rgb& raw) {
  if (raw.r <= 0 || raw.g <= 0 || raw.b <= 0) return false;
  paper_ = raw;
  return true;
}

bool LineColor::learnLine(const Rgb& raw) {
  const Rgb ink = inkOf(raw);
  if (length(ink) < 2 * kMinInk) return false;  // that is paper, not a line
  ink_[int(name_)] = ink;
  return true;
}

Rgb LineColor::inkOf(const Rgb& raw) const {
  return {1 - raw.r / paper_.r, 1 - raw.g / paper_.g, 1 - raw.b / paper_.b};
}

LineView LineColor::look(const Rgb& raw) const {
  const Rgb seen = inkOf(raw);
  const float amount = length(seen);
  LineView v = {0, false, "none", {1 - seen.r, 1 - seen.g, 1 - seen.b}};
  if (amount < kMinInk) return v;

  float best = 0;
  for (int i = 0; i < kColors; i++) {
    const float alike = dot(seen, ink_[i]) / (amount * length(ink_[i]));
    if (alike > best) {
      best = alike;
      v.seen = colorText(ColorName(i));
    }
  }

  const Rgb& ink = ink_[int(name_)];
  const float share = dot(seen, ink) / dot(ink, ink);
  // What is left after removing our color belongs to some other color.
  const Rgb rest = {seen.r - share * ink.r, seen.g - share * ink.g, seen.b - share * ink.b};
  if (share <= 0 || length(rest) > kMaxOffColor * amount) {
    v.otherInk = true;
    return v;
  }
  v.match = share > 1 ? 1 : share;
  return v;
}

}  // namespace drawbot
