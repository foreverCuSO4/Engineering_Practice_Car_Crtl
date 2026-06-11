# 模块文件结构设计规范

本项目当前实现的是小车底盘控制。模块拆分的目标是让 `main.cpp` 只负责系统调度，让输入、控制算法、电机输出和安全策略各自独立，后续增加灯光、传感器、机械臂或自动模式时，不继续把逻辑堆进主文件。

## 当前目录结构

```text
src/
  main.cpp                 # Arduino 入口、中断入口、主循环调度
  Pins.h                   # 硬件引脚映射
  ChassisConfig.h          # 底盘参数、反向配置、超时和 PWM 标定
  RcReceiver.h/.cpp        # RC 接收机 PWM 输入采集
  ChassisController.h/.cpp # RC 脉宽转底盘指令、差速混控
  MotorDriver.h/.cpp       # 单个电机驱动
  DifferentialDrive.h/.cpp # 左右电机组合输出
  SignalFailsafe.h/.cpp    # 遥控信号丢失保护
  DebugLog.h/.cpp          # 串口调试输出

docs/
  module-structure.md      # 本规范
```

## 模块职责

`main.cpp`  
只放 Arduino 生命周期函数、PCINT 中断入口和模块调度。不要在这里新增具体算法、引脚常量或硬件细节。

`Pins.h`  
只放引脚编号。引脚换线时优先改这里，不在业务模块里写死数字。

`ChassisConfig.h`  
只放底盘控制参数，例如 PWM 中位、死区、信号范围、方向反转、超时时间和调试开关。

`RcReceiver`  
只负责采集 RC 接收机 PWM 脉宽，并判断每一路信号是否有效、是否新鲜。它不关心电机和底盘算法。

`ChassisController`  
负责把 RC 输入转换为抽象底盘指令，并将油门/转向混合为左右电机命令。以后更换混控方式时优先改这里。

`MotorDriver`  
负责单个电机的方向脚和 PWM 输出。它只接收 `-255..255` 的电机命令，不读取遥控器。

`DifferentialDrive`  
负责管理左右两个 `MotorDriver`，提供 `drive()` 和 `stop()` 这类底盘输出接口。

`SignalFailsafe`  
负责信号丢失后的保持/停车判断。后续如果增加急停、低电压保护，也应优先放在安全策略模块中。

`DebugLog`  
只负责可选串口输出。调试信息不得改变控制逻辑。

## 设计约定

1. 新增硬件引脚时，先放入 `Pins.h`。
2. 新增可调参数时，先放入 `ChassisConfig.h`。
3. 输入模块只产生数据，不直接控制电机。
4. 控制模块只做计算，不直接调用 `digitalWrite()` 或 `analogWrite()`。
5. 输出模块只执行命令，不解析 RC 脉宽。
6. 安全策略应集中管理，避免在多个模块里分散写停车逻辑。
7. `main.cpp` 应保持短小，理想状态下只描述“什么时候调用哪个模块”。

## 后续扩展建议

如果后面加入更多子系统，建议按同样方式新增独立模块：

```text
src/
  lights/ 或 LightController.h/.cpp
  sensors/ 或 BatteryMonitor.h/.cpp
  modes/ 或 DriveModeManager.h/.cpp
```

当文件数量继续增加时，可以再把 `src/` 下的模块移动到子目录中。当前项目规模还不大，先保持扁平结构，编译和查找都会更直接。
