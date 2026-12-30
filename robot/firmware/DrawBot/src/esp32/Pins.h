#pragma once
// Matches the recommended parts list (ESP32-DevKitC-32E). Not yet confirmed.
namespace pins {
// Both sensors answer to the same address (0x29), so each needs its own wires.
const int kColorSda = 32;
const int kColorScl = 33;
const int kDistanceSda = 27;
const int kDistanceScl = 26;
// One entry per wheel servo. For four wheels, list two pins on each side.
const int kLeftWheels[] = {25};
const int kRightWheels[] = {13};
// Grabber servos. Not GPIO 14: it pulses at power-on and could twitch the arm.
const int kArm = 18;
const int kClaw = 19;
}  // namespace pins
