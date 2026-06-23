#pragma once

#include <Arduino.h>

// 这个文件集中放所有日常可调参数。
// 修改引脚、方向、信号阈值、舵机范围和调试开关时，优先改这里。

namespace pins {
// RC 接收机输入引脚。当前 RcReceiver 使用 Pin Change Interrupt。
// Uno 上 D10-D13 属于同一组，D17/A3 属于另一组，接收器会分别处理。
constexpr uint8_t kLeftStickXPin = 11;   // 左摇杆左右输入，读取 RC PWM 脉宽。
constexpr uint8_t kLeftStickYPin = 12;   // 左摇杆上下输入，读取 RC PWM 脉宽。
constexpr uint8_t kRightStickYPin = 13;  // 右摇杆上下输入，读取 RC PWM 脉宽。
constexpr uint8_t kRightStickXPin = 10;  // 右摇杆左右输入，读取 RC PWM 脉宽。
constexpr uint8_t kPusherControlPin = 17;  // 推片三态控制输入，D17 在 Uno 上对应 A3。

// 电机驱动引脚。SpeedPin 必须接支持 analogWrite 的 PWM 引脚。
// Uno 的 PWM 引脚通常是 D3/D5/D6/D9/D10/D11。
constexpr uint8_t kRightSpeedPin = 5;  // 右电机速度 PWM 输出，对应 Motor B speed。
constexpr uint8_t kRightDirPin = 4;    // 右电机方向输出，对应 Motor B direction。
constexpr uint8_t kLeftSpeedPin = 6;   // 左电机速度 PWM 输出，对应 Motor A speed。
constexpr uint8_t kLeftDirPin = 7;     // 左电机方向输出，对应 Motor A direction。

// 升降舵机输出引脚。
// Primary 舵机使用 kLiftingServoInitialPositionUs 作为初始位置；
// Secondary 舵机会自动写入镜像位置，用于机械结构两侧同步反向运动。
constexpr uint8_t kLiftingPrimaryServoPin = 2;    // 升降机构主舵机输出。
constexpr uint8_t kLiftingSecondaryServoPin = 3;  // 升降机构副舵机输出。

// 推片舵机输出引脚。D16 在 Uno 上对应 A2，也可以当数字引脚使用。
constexpr uint8_t kPusherServoPin = 16;  // DG90 推片舵机输出。

// 机械臂模式舵机输出引脚。
constexpr uint8_t kArmRotateServoPin = 18;   // 旋转舵机，D15 在 Uno 上对应 A1。
constexpr uint8_t kArmJoint1ServoPin = 9;    // 关节舵机 1。
constexpr uint8_t kArmJoint2ServoPin = 8;    // 关节舵机 2。
constexpr uint8_t kArmGripperServoPin = 14;  // 夹爪舵机，D14 在 Uno 上对应 A0。
}  // namespace pins

namespace chassis_config {
// 方向反转开关。如果遥控器或电机方向和预期相反，把对应项改成 true/false。
constexpr bool kInvertThrottle = true;   // true 表示油门命令正负反转。
constexpr bool kInvertSteering = false;  // true 表示转向命令正负反转。
constexpr bool kInvertLeftMotor = true;  // true 表示左电机输出方向反转。
constexpr bool kInvertRightMotor = false;  // true 表示右电机输出方向反转。
constexpr bool kInvertLiftingServoDirection = false;  // true 表示升降舵机控制方向整体反转。
constexpr bool kInvertPusherServoDirection = false;  // true 表示推片舵机方向整体反转。

// 串口调试。开启后会周期性打印 RC 输入、电机输出等状态。
constexpr bool kDebugSerialEnabled = false;       // true 开启串口调试输出。
constexpr unsigned long kDebugBaudRate = 115200;  // 串口波特率，需要和监视器一致。
constexpr unsigned long kDebugPrintIntervalMs = 100;  // 调试信息打印间隔，单位 ms。
constexpr bool kDebugLockArmJoint1AtZero = false;  // true 时将机械臂关节 1 锁定在最小角度用于调试。
constexpr unsigned long kDebugArmJoint1DirectPulseMs = 2000;  // 上电后直接向关节 1 输出 0° 脉冲的时长。

// RC PWM 输入有效性设置。常见遥控 PWM 大约 1000-2000us，中位约 1500us。
constexpr unsigned long kRcFrameTimeoutUs = 40000UL;  // 单个通道多久没更新就算过期，单位 us。
constexpr unsigned long kPusherControlFrameTimeoutUs = 250000UL;  // 推片控制多久没更新才算过期，单位 us。
constexpr unsigned long kRcLossTimeoutMs = 80;  // 底盘控制多久没收到完整新信号就停车，单位 ms。
constexpr uint16_t kRcSignalMinUs = 900;   // 接受的最小有效 RC 脉宽，单位 us。
constexpr uint16_t kRcSignalMaxUs = 2100;  // 接受的最大有效 RC 脉宽，单位 us。

// 底盘遥控映射。输入脉宽会被转换为 -255 到 255 的电机命令。
constexpr int kPwmMinUs = 1000;     // 遥控通道低端脉宽，单位 us。
constexpr int kPwmMaxUs = 2000;     // 遥控通道高端脉宽，单位 us。
constexpr int kPwmCenterUs = 1490;  // 遥控通道中位脉宽，单位 us。
constexpr int kPwmDeadbandUs = 40;  // 中位死区半宽，单位 us；越大越不容易误动。

// 升降舵机行程。先用 1000-2000us 较稳，机械结构顶死或舵机嗡嗡叫时请收窄范围。
constexpr int kLiftingServoMinUs = 500;  // 升降舵机最小输出脉宽，单位 us。
constexpr int kLiftingServoMaxUs = 2500;  // 升降舵机最大输出脉宽，单位 us。
constexpr int kLiftingServoInitialPositionUs = kLiftingServoMaxUs;  // 上电后主升降舵机的初始位置。

// 升降舵机控制阈值。
// 控制通道高于高阈值时向一边缓慢运动，低于低阈值时向反方向缓慢运动；
// 两个阈值之间保持当前位置。
constexpr int kLiftingServoControlLowThresholdUs = 1400;   // 低阈值，单位 us。
constexpr int kLiftingServoControlHighThresholdUs = 1600;  // 高阈值，单位 us。

// 升降舵机速度。每隔 kLiftingServoStepIntervalMs，位置改变 kLiftingServoStepUs。
// 当前 1000us 行程 / 5us * 20ms = 大约 4 秒走完全程。
constexpr int kLiftingServoStepUs = 5;  // 每一步改变的舵机脉宽，单位 us；越大越快。
constexpr unsigned long kLiftingServoStepIntervalMs = 20;  // 两次步进之间的间隔，单位 ms。

// 推片 DG90 舵机设置。D10 输入只控制运动方向，不直接映射到舵机位置。
// 输入低于低阈值时向 500us 端运动，位于低/高阈值之间时保持当前位置，高于高阈值时向 2500us 端运动。
constexpr int kPusherServoInputMinUs = 1000;     // 推片控制输入低端，单位 us。
constexpr int kPusherServoInputMaxUs = 2000;     // 推片控制输入高端，单位 us。
constexpr int kPusherServoInputCenterUs = 1500;  // 推片控制输入中位，单位 us。
constexpr int kPusherServoControlLowThresholdUs = 1490;   // 低阈值，单位 us。
constexpr int kPusherServoControlHighThresholdUs = 1510;  // 高阈值，单位 us。
constexpr int kPusherServoOutputMinUs = 500;     // DG90 输出最小脉宽，单位 us。
constexpr int kPusherServoOutputMaxUs = 2500;    // DG90 输出最大脉宽，单位 us。
constexpr int kPusherServoOutputCenterUs = 1500; // DG90 输出中位脉宽，单位 us。
constexpr int kPusherServoStepUs = 20;  // 每一步改变的舵机脉宽，单位 us；越大越快。
constexpr unsigned long kPusherServoStepIntervalMs = 20;  // 两次步进之间的间隔，单位 ms。

// 机械臂模式下四个舵机的独立范围和通用初始位置。
constexpr int kArmRotateServoMinUs = 1000;
constexpr int kArmRotateServoMaxUs = 2000;
constexpr int kArmJoint1ServoMinUs = 1000;
constexpr int kArmJoint1ServoMaxUs = 2000;
constexpr int kArmJoint2ServoMinUs = 1000;
constexpr int kArmJoint2ServoMaxUs = 2000;
constexpr int kArmGripperServoMinUs = 1000;
constexpr int kArmGripperServoMaxUs = 2000;
constexpr int kArmServoInitialUs = 1500;
constexpr int kArmServoStepUs = 5;  // 机械臂舵机每一步改变的脉宽，单位 us；越大越快。
constexpr unsigned long kArmServoStepIntervalMs = 20;  // 机械臂舵机两次步进之间的间隔，单位 ms。
constexpr unsigned long kArmServoWriteIntervalMs = 60;  // 机械臂运行时错峰写入间隔，单位 ms。
}  // namespace chassis_config
