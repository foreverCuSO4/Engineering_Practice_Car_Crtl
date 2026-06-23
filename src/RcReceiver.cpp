#include "RcReceiver.h"

#include <util/atomic.h>

namespace {
struct RcChannelState {
  unsigned long riseMicros;
  uint16_t pulseUs;
  unsigned long lastUpdateMicros;
  bool valid;
  bool highLevel;
};

volatile RcChannelState leftStickXChannel = {};
volatile RcChannelState leftStickYChannel = {};
volatile RcChannelState rightStickYChannel = {};
volatile RcChannelState rightStickXChannel = {};
volatile RcChannelState pusherControlChannel = {};
volatile uint8_t lastStickPortState = 0;
volatile uint8_t lastPusherControlPortState = 0;

inline volatile uint8_t *stickInputRegister() {
  return portInputRegister(digitalPinToPort(pins::kLeftStickXPin));
}

inline volatile uint8_t *pusherControlInputRegister() {
  return portInputRegister(digitalPinToPort(pins::kPusherControlPin));
}

void updateRcChannel(volatile RcChannelState &channel, bool wasHigh,
                     bool nowHigh, unsigned long nowMicros) {
  if (!wasHigh && nowHigh) {
    channel.riseMicros = nowMicros;
    channel.highLevel = true;
    return;
  }

  if (wasHigh && !nowHigh) {
    channel.highLevel = false;

    const unsigned long pulseUs = nowMicros - channel.riseMicros;
    if (pulseUs >= chassis_config::kRcSignalMinUs &&
        pulseUs <= chassis_config::kRcSignalMaxUs) {
      channel.pulseUs = static_cast<uint16_t>(pulseUs);
      channel.lastUpdateMicros = nowMicros;
      channel.valid = true;
    }
  }
}

RcReading snapshotChannel(const volatile RcChannelState &channel) {
  RcReading snapshot{};
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    snapshot.pulseUs = channel.pulseUs;
    snapshot.lastUpdateMicros = channel.lastUpdateMicros;
    snapshot.valid = channel.valid;
  }
  return snapshot;
}

bool isRecentReading(const RcReading &reading, unsigned long nowMicros) {
  return reading.valid &&
         static_cast<unsigned long>(nowMicros - reading.lastUpdateMicros) <=
             chassis_config::kRcFrameTimeoutUs;
}

bool isRecentPusherControlReading(const RcReading &reading,
                                  unsigned long nowMicros) {
  return reading.valid &&
         static_cast<unsigned long>(nowMicros - reading.lastUpdateMicros) <=
             chassis_config::kPusherControlFrameTimeoutUs;
}
}  // namespace

namespace rc_receiver {
void begin() {
  pinMode(pins::kLeftStickXPin, INPUT);
  pinMode(pins::kLeftStickYPin, INPUT);
  pinMode(pins::kRightStickYPin, INPUT);
  pinMode(pins::kRightStickXPin, INPUT);
  pinMode(pins::kPusherControlPin, INPUT);

  if (digitalPinToPCICR(pins::kLeftStickXPin) == nullptr ||
      digitalPinToPCICR(pins::kLeftStickYPin) == nullptr ||
      digitalPinToPCICR(pins::kRightStickYPin) == nullptr ||
      digitalPinToPCICR(pins::kRightStickXPin) == nullptr ||
      digitalPinToPCICR(pins::kPusherControlPin) == nullptr) {
    return;
  }

  lastStickPortState = *stickInputRegister();
  lastPusherControlPortState = *pusherControlInputRegister();
  *digitalPinToPCICR(pins::kLeftStickXPin) |= _BV(kStickInterruptGroup);
  *digitalPinToPCICR(pins::kPusherControlPin) |=
      _BV(kPusherControlInterruptGroup);
  *digitalPinToPCMSK(pins::kLeftStickXPin) |= kLeftStickXPinMask;
  *digitalPinToPCMSK(pins::kLeftStickYPin) |= kLeftStickYPinMask;
  *digitalPinToPCMSK(pins::kRightStickYPin) |= kRightStickYPinMask;
  *digitalPinToPCMSK(pins::kRightStickXPin) |= kRightStickXPinMask;
  *digitalPinToPCMSK(pins::kPusherControlPin) |= kPusherControlPinMask;
}

void handleStickInterrupt() {
  const unsigned long nowMicros = micros();
  const uint8_t portState = *stickInputRegister();
  const uint8_t changedBits =
      (portState ^ lastStickPortState) & kStickInputMask;

  if (changedBits & kLeftStickXPinMask) {
    const bool wasHigh = (lastStickPortState & kLeftStickXPinMask) != 0;
    const bool nowHigh = (portState & kLeftStickXPinMask) != 0;
    updateRcChannel(leftStickXChannel, wasHigh, nowHigh, nowMicros);
  }

  if (changedBits & kLeftStickYPinMask) {
    const bool wasHigh = (lastStickPortState & kLeftStickYPinMask) != 0;
    const bool nowHigh = (portState & kLeftStickYPinMask) != 0;
    updateRcChannel(leftStickYChannel, wasHigh, nowHigh, nowMicros);
  }

  if (changedBits & kRightStickYPinMask) {
    const bool wasHigh = (lastStickPortState & kRightStickYPinMask) != 0;
    const bool nowHigh = (portState & kRightStickYPinMask) != 0;
    updateRcChannel(rightStickYChannel, wasHigh, nowHigh, nowMicros);
  }

  if (changedBits & kRightStickXPinMask) {
    const bool wasHigh = (lastStickPortState & kRightStickXPinMask) != 0;
    const bool nowHigh = (portState & kRightStickXPinMask) != 0;
    updateRcChannel(rightStickXChannel, wasHigh, nowHigh, nowMicros);
  }

  lastStickPortState = portState;
}

void handlePusherControlInterrupt() {
  const unsigned long nowMicros = micros();
  const uint8_t portState = *pusherControlInputRegister();
  const uint8_t changedBits =
      (portState ^ lastPusherControlPortState) & kPusherControlInputMask;

  if (changedBits & kPusherControlPinMask) {
    const bool wasHigh =
        (lastPusherControlPortState & kPusherControlPinMask) != 0;
    const bool nowHigh = (portState & kPusherControlPinMask) != 0;
    updateRcChannel(pusherControlChannel, wasHigh, nowHigh, nowMicros);
  }

  lastPusherControlPortState = portState;
}

RcFrame read(unsigned long nowMicros) {
  RcFrame frame{};
  frame.leftStickX = snapshotChannel(leftStickXChannel);
  frame.leftStickY = snapshotChannel(leftStickYChannel);
  frame.rightStickY = snapshotChannel(rightStickYChannel);
  frame.rightStickX = snapshotChannel(rightStickXChannel);
  frame.pusherControl = snapshotChannel(pusherControlChannel);
  frame.leftStickXRecent = isRecentReading(frame.leftStickX, nowMicros);
  frame.leftStickYRecent = isRecentReading(frame.leftStickY, nowMicros);
  frame.rightStickYRecent = isRecentReading(frame.rightStickY, nowMicros);
  frame.rightStickXRecent = isRecentReading(frame.rightStickX, nowMicros);
  frame.pusherControlRecent =
      isRecentPusherControlReading(frame.pusherControl, nowMicros);
  return frame;
}
}  // namespace rc_receiver
