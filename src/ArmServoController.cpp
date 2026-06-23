#include "ArmServoController.h"

#include "ChassisConfig.h"
#include "Pins.h"

namespace {
constexpr unsigned long kServoFrameUs = 20000UL;

void writeDirectServoPulse(uint8_t pin, int pulseUs, unsigned long durationMs) {
  pinMode(pin, OUTPUT);

  const unsigned long startMs = millis();
  while (static_cast<unsigned long>(millis() - startMs) < durationMs) {
    digitalWrite(pin, HIGH);
    delayMicroseconds(pulseUs);
    digitalWrite(pin, LOW);
    delayMicroseconds(kServoFrameUs - pulseUs);
  }
}
}  // namespace

void ArmServoController::begin() {
  rotatePositionUs_ = chassis_config::kArmServoInitialUs;
  joint1PositionUs_ = chassis_config::kDebugLockArmJoint1AtZero
                          ? chassis_config::kArmJoint1ServoMinUs
                          : chassis_config::kArmServoInitialUs;
  joint2PositionUs_ = chassis_config::kArmServoInitialUs;
  gripperPositionUs_ = chassis_config::kArmServoInitialUs;

  rotateServo_.attach(pins::kArmRotateServoPin,
                      chassis_config::kArmRotateServoMinUs,
                      chassis_config::kArmRotateServoMaxUs);
  rotateServo_.writeMicroseconds(rotatePositionUs_);
  delay(100);

  if (chassis_config::kDebugLockArmJoint1AtZero) {
    writeDirectServoPulse(pins::kArmJoint1ServoPin,
                          chassis_config::kArmJoint1ServoMinUs,
                          chassis_config::kDebugArmJoint1DirectPulseMs);
  }

  joint1Servo_.attach(pins::kArmJoint1ServoPin,
                      chassis_config::kArmJoint1ServoMinUs,
                      chassis_config::kArmJoint1ServoMaxUs);
  joint1Servo_.writeMicroseconds(joint1PositionUs_);
  delay(100);

  joint2Servo_.attach(pins::kArmJoint2ServoPin,
                      chassis_config::kArmJoint2ServoMinUs,
                      chassis_config::kArmJoint2ServoMaxUs);
  joint2Servo_.writeMicroseconds(joint2PositionUs_);
  delay(100);

  gripperServo_.attach(pins::kArmGripperServoPin,
                       chassis_config::kArmGripperServoMinUs,
                       chassis_config::kArmGripperServoMaxUs);
  gripperServo_.writeMicroseconds(gripperPositionUs_);
  delay(100);
}

void ArmServoController::update(unsigned long nowMs, const RcFrame &frame) {
  if (static_cast<unsigned long>(nowMs - lastStepMs_) <
      chassis_config::kArmServoStepIntervalMs) {
    writeNextPosition(nowMs);
    return;
  }

  lastStepMs_ = nowMs;
  updateAxis(frame.leftStickX, frame.leftStickXRecent,
             chassis_config::kArmRotateServoMinUs,
             chassis_config::kArmRotateServoMaxUs,
             rotatePositionUs_);
  if (!chassis_config::kDebugLockArmJoint1AtZero) {
    updateAxis(frame.leftStickY, frame.leftStickYRecent,
               chassis_config::kArmJoint1ServoMinUs,
               chassis_config::kArmJoint1ServoMaxUs,
               joint1PositionUs_);
  }
  updateAxis(frame.rightStickY, frame.rightStickYRecent,
             chassis_config::kArmJoint2ServoMinUs,
             chassis_config::kArmJoint2ServoMaxUs,
             joint2PositionUs_);
  updateAxis(frame.rightStickX, frame.rightStickXRecent,
             chassis_config::kArmGripperServoMinUs,
             chassis_config::kArmGripperServoMaxUs, gripperPositionUs_);
  writeNextPosition(nowMs);
}

int ArmServoController::rotatePositionUs() const {
  return rotatePositionUs_;
}

int ArmServoController::joint1PositionUs() const {
  return joint1PositionUs_;
}

int ArmServoController::joint2PositionUs() const {
  return joint2PositionUs_;
}

int ArmServoController::gripperPositionUs() const {
  return gripperPositionUs_;
}

void ArmServoController::updateAxis(const RcReading &reading, bool recent,
                                    int minUs, int maxUs, int &positionUs) {
  if (!recent) {
    return;
  }

  const int inputUs =
      constrain(static_cast<int>(reading.pulseUs),
                chassis_config::kPusherServoInputMinUs,
                chassis_config::kPusherServoInputMaxUs);

  int direction = 0;
  if (inputUs < chassis_config::kPusherServoControlLowThresholdUs) {
    direction = -1;
  } else if (inputUs > chassis_config::kPusherServoControlHighThresholdUs) {
    direction = 1;
  }

  if (direction == 0) {
    return;
  }

  const int nextPosition =
      positionUs + direction * chassis_config::kArmServoStepUs;
  positionUs = constrain(nextPosition, minUs, maxUs);
}

void ArmServoController::writePositions() {
  rotateServo_.writeMicroseconds(rotatePositionUs_);
  delay(chassis_config::kArmServoWriteIntervalMs);
  joint1Servo_.writeMicroseconds(joint1PositionUs_);
  delay(chassis_config::kArmServoWriteIntervalMs);
  joint2Servo_.writeMicroseconds(joint2PositionUs_);
  delay(chassis_config::kArmServoWriteIntervalMs);
  gripperServo_.writeMicroseconds(gripperPositionUs_);
  delay(chassis_config::kArmServoWriteIntervalMs);
  lastWriteMs_ = millis();
  nextWriteServo_ = 0;
}

void ArmServoController::writeNextPosition(unsigned long nowMs) {
  if (static_cast<unsigned long>(nowMs - lastWriteMs_) <
      chassis_config::kArmServoWriteIntervalMs) {
    return;
  }

  lastWriteMs_ = nowMs;
  switch (nextWriteServo_) {
    case 0:
      rotateServo_.writeMicroseconds(rotatePositionUs_);
      break;
    case 1:
      joint1Servo_.writeMicroseconds(joint1PositionUs_);
      break;
    case 2:
      joint2Servo_.writeMicroseconds(joint2PositionUs_);
      break;
    default:
      gripperServo_.writeMicroseconds(gripperPositionUs_);
      break;
  }

  nextWriteServo_ = (nextWriteServo_ + 1) % 4;
}
