#include "DebugLog.h"

#include "ChassisConfig.h"
#include "Pins.h"

namespace {
unsigned long lastDebugPrintMs = 0;

void printReading(uint8_t pin, const RcReading &reading, bool recent) {
  Serial.print(F("D"));
  Serial.print(pin);
  Serial.print(F("="));

  if (reading.valid) {
    Serial.print(reading.pulseUs);
    Serial.print(F("us"));
    if (!recent) {
      Serial.print(F("(stale)"));
    }
  } else {
    Serial.print(F("no-signal"));
  }
}
}  // namespace

namespace debug_log {
void begin() {
  if (!chassis_config::kDebugSerialEnabled) {
    return;
  }

  Serial.begin(chassis_config::kDebugBaudRate);
  Serial.println(F("RC car control ready"));
}

void maybePrintStatus(unsigned long nowMs, const RcFrame &frame,
                      const DifferentialDrive &drive, bool holdingOutput,
                      ControlMode controlMode) {
  if (!chassis_config::kDebugSerialEnabled) {
    return;
  }

  if (static_cast<unsigned long>(nowMs - lastDebugPrintMs) <
      chassis_config::kDebugPrintIntervalMs) {
    return;
  }

  lastDebugPrintMs = nowMs;

  printReading(pins::kLeftStickXPin, frame.leftStickX,
               frame.leftStickXRecent);
  Serial.print(F(", "));
  printReading(pins::kLeftStickYPin, frame.leftStickY,
               frame.leftStickYRecent);
  Serial.print(F(", "));
  printReading(pins::kRightStickYPin, frame.rightStickY,
               frame.rightStickYRecent);
  Serial.print(F(", "));
  printReading(pins::kRightStickXPin, frame.rightStickX,
               frame.rightStickXRecent);
  Serial.print(F(", "));
  printReading(pins::kModeSwitchPin, frame.modeSwitch,
               frame.modeSwitchRecent);

  Serial.print(F(", mode="));
  if (control_mode::isArmMode(controlMode)) {
    Serial.print(F("arm"));
  } else {
    Serial.print(holdingOutput ? F("hold") : F("live"));
  }
  Serial.print(F(", left="));
  Serial.print(drive.lastLeft());
  Serial.print(F(", right="));
  Serial.println(drive.lastRight());
}
}  // namespace debug_log
