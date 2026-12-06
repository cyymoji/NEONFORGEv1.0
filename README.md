# NEONFORGEv1.0
福州大学 2026 RoboMaster 校内赛 NEONFORGE 队伍 装甲车辆电控代码

> 新手入门项目，感谢各位前辈资料与指导。

## 📌 项目简介
本仓库为 NEONFORGE 装甲车辆主控嵌入式代码，基于 STM32F407，使用 CMake 构建 + VSCode 开发，替代传统 Keil。用于校内赛底盘、云台、发射机构等控制逻辑开发与调试。

## 🛠 硬件平台
- 主控：STM32F407
- 外设：IMU、CAN、UART、PWM 输出、传感器等（后面你可以补齐）
- 用途：RoboMaster 校内赛装甲车辆

## 💻 开发环境
- 工具链：ARM GNU Toolchain（arm-none-eabi）
- 构建：CMake + Ninja
- IDE：VSCode + CMake Tools + Cortex-Debug
- 调试：J-Link / ST-Link
- 版本管理：Git + GitHub
## 详细见装甲车方案文档.pdf
