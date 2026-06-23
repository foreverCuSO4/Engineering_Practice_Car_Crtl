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
  RcReading leftStickX;
  RcReading leftStickY;
  RcReading rightStickY;
  RcReading rightStickX;
  RcReading pusherControl;
  bool leftStickXRecent;
  bool leftStickYRecent;
  bool rightStickYRecent;
  bool rightStickXRecent;
  bool pusherControlRecent;

  bool fresh() const {
    return leftStickXRecent && leftStickYRecent;
  }
};

namespace rc_receiver {
static_assert(
    digitalPinToPCICRbit(pins::kLeftStickXPin) ==
        digitalPinToPCICRbit(pins::kLeftStickYPin),
    "Left stick X and Y pins must be in the same PCINT group.");
static_assert(
    digitalPinToPCICRbit(pins::kLeftStickXPin) ==
        digitalPinToPCICRbit(pins::kRightStickYPin),
    "Right stick Y pin must be in the same PCINT group as the left stick pins.");
static_assert(
    digitalPinToPCICRbit(pins::kLeftStickXPin) ==
        digitalPinToPCICRbit(pins::kRightStickXPin),
    "Right stick X pin must be in the same PCINT group as the left stick pins.");

constexpr uint8_t kStickInterruptGroup =
    digitalPinToPCICRbit(pins::kLeftStickXPin);
constexpr uint8_t kPusherControlInterruptGroup =
    digitalPinToPCICRbit(pins::kPusherControlPin);
constexpr uint8_t kLeftStickXPinMask =
    _BV(digitalPinToPCMSKbit(pins::kLeftStickXPin));
constexpr uint8_t kLeftStickYPinMask =
    _BV(digitalPinToPCMSKbit(pins::kLeftStickYPin));
constexpr uint8_t kRightStickYPinMask =
    _BV(digitalPinToPCMSKbit(pins::kRightStickYPin));
constexpr uint8_t kRightStickXPinMask =
    _BV(digitalPinToPCMSKbit(pins::kRightStickXPin));
constexpr uint8_t kPusherControlPinMask =
    _BV(digitalPinToPCMSKbit(pins::kPusherControlPin));
constexpr uint8_t kStickInputMask =
    kLeftStickXPinMask | kLeftStickYPinMask | kRightStickYPinMask |
    kRightStickXPinMask;
constexpr uint8_t kPusherControlInputMask = kPusherControlPinMask;

void begin();
void handleStickInterrupt();
void handlePusherControlInterrupt();
RcFrame read(unsigned long nowMicros);
}  // namespace rc_receiver
