# Car Control

基于 Arduino Uno 和 PlatformIO 的遥控小车控制程序。项目将 RC 接收机 PWM 输入转换为差速底盘电机输出，并控制升降舵机、推片舵机等机构。

## 功能

- RC PWM 信号读取，使用 Pin Change Interrupt 采集摇杆和三态控制通道。
- 左右电机差速驱动，支持油门、转向、方向反转和死区配置。
- 双升降舵机同步反向运动。
- 推片 DG90 舵机三态步进控制。
- 遥控信号丢失保护，超时后自动停车。
- 可选串口调试输出。

## 硬件与环境

- 开发板：Arduino Uno
- 框架：Arduino
- 构建工具：PlatformIO
- 依赖库：`arduino-libraries/Servo`

## 主要引脚

| 功能 | 引脚 |
| --- | --- |
| 左摇杆 X / Y | D11 / D12 |
| 右摇杆 X / Y | D10 / D13 |
| 推片控制输入 | D17 / A3 |
| 左电机速度 / 方向 | D6 / D7 |
| 右电机速度 / 方向 | D5 / D4 |
| 升降主 / 副舵机 | D2 / D3 |
| 推片舵机 | D16 / A2 |
| 机械臂舵机 | D18(A1), D9, D8, D14(A0) |

具体引脚和参数集中在 `src/ProjectConfig.h` 中配置。

## 目录结构

```text
src/
  main.cpp                  Arduino 入口和主循环调度
  RcReceiver.*              RC PWM 输入采集
  ChassisController.*       油门/转向映射和差速混控
  MotorDriver.*             单个电机驱动
  DifferentialDrive.*       左右电机组合输出
  LiftingServoController.*  升降舵机控制
  PusherServoController.*   推片舵机控制
  SignalFailsafe.*          信号丢失保护
  DebugLog.*                串口调试输出
docs/
  module-structure.md       模块设计说明
```

## 构建与上传

在项目根目录执行：

```bash
pio run
pio run --target upload
pio device monitor
```

串口监视器默认波特率为 `115200`，与 `platformio.ini` 保持一致。

## 调参

常用硬件引脚、方向反转、PWM 范围、舵机行程、超时时间和调试开关都在 `src/ProjectConfig.h` 中。更换接线或发现方向相反时，优先修改该文件中的配置项。
