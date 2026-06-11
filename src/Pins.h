#pragma once

#include <Arduino.h>

namespace pins {
constexpr uint8_t kSteeringPin = 11;  // RC left/right
constexpr uint8_t kThrottlePin = 12;  // RC forward/back

constexpr uint8_t kRightSpeedPin = 5;  // Motor B speed PWM
constexpr uint8_t kRightDirPin = 4;    // Motor B direction
constexpr uint8_t kLeftSpeedPin = 6;   // Motor A speed PWM
constexpr uint8_t kLeftDirPin = 7;     // Motor A direction
}  // namespace pins
