#pragma once

#include <Arduino.h>

#include "ChassisConfig.h"
#include "Pins.h"

struct RcReading {
  uint16_t pulseUs;
  unsigned long lastUpdateMicros;
  bool valid;
};

struct RcFrame {
  RcReading steering;
  RcReading throttle;
  bool steeringRecent;
  bool throttleRecent;

  bool fresh() const {
    return steeringRecent && throttleRecent;
  }
};

namespace rc_receiver {
static_assert(
    digitalPinToPCICRbit(pins::kSteeringPin) ==
        digitalPinToPCICRbit(pins::kThrottlePin),
    "Steering and throttle pins must be in the same PCINT group.");

constexpr uint8_t kInterruptGroup = digitalPinToPCICRbit(pins::kSteeringPin);
constexpr uint8_t kSteeringPinMask = _BV(digitalPinToPCMSKbit(pins::kSteeringPin));
constexpr uint8_t kThrottlePinMask = _BV(digitalPinToPCMSKbit(pins::kThrottlePin));
constexpr uint8_t kInputMask = kSteeringPinMask | kThrottlePinMask;

void begin();
void handleInterrupt();
RcFrame read(unsigned long nowMicros);
}  // namespace rc_receiver
