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
const int kArm = 14;   // GUESS: free pins for the grabber servos
const int kClaw = 16;
}  // namespace pins
