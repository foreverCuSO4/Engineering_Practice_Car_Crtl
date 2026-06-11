#pragma once

#include <Arduino.h>

namespace chassis_config {
constexpr bool kInvertThrottle = true;
constexpr bool kInvertSteering = false;
constexpr bool kInvertLeftMotor = true;
constexpr bool kInvertRightMotor = false;
constexpr bool kDebugSerialEnabled = false;

constexpr unsigned long kDebugPrintIntervalMs = 100;
constexpr unsigned long kRcFrameTimeoutUs = 40000UL;
constexpr unsigned long kRcLossTimeoutMs = 80;
constexpr uint16_t kRcSignalMinUs = 900;
constexpr uint16_t kRcSignalMaxUs = 2100;
constexpr int kPwmMinUs = 1000;
constexpr int kPwmMaxUs = 2000;
constexpr int kPwmCenterUs = 1490;
constexpr int kPwmDeadbandUs = 40;
}  // namespace chassis_config
