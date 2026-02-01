# ESP32 FOC Self-Balancing Robot - 重构版本

## 项目结构

```
cladueTest/
├── main.ino                    # 原始文件(保留备份)
├── main_new.ino                # 新的简化主文件
├── src/                        # 源代码模块
│   ├── config.h                # 配置文件(引脚定义和常量)
│   ├── motor_control.h/cpp     # FOC电机控制模块
│   ├── imu_sensor.h/cpp        # MPU6050传感器和卡尔曼滤波
│   ├── lqr_controller.h/cpp    # LQR平衡控制算法
│   ├── eeprom_manager.h/cpp    # EEPROM参数存储管理
│   ├── battery.h/cpp           # 电池电压检测
│   ├── wifi_comm.h/cpp         # WiFi通信和OTA更新
│   ├── command_handler.h/cpp   # 命令处理器
│   └── touch_rgb.h/cpp         # 触摸和RGB灯效控制
├── lib/                        # 依赖库
│   ├── Command/                # 命令解析库
│   │   ├── Command.h
│   │   └── Command.cpp
│   ├── Kalman/                 # 卡尔曼滤波库
│   │   ├── Kalman.h
│   │   └── Kalman.cpp
│   └── I2C/                    # I2C通信库(预留)
├── RGB.h                       # RGB灯效(保留在根目录)
├── tourch.h                    # 触摸功能(保留在根目录)
└── i2c.ino                     # I2C通信(保留在根目录)
```

## 模块说明

### 1. config.h - 配置模块
- 所有引脚定义
- 系统常量
- EEPROM地址定义

### 2. motor_control - 电机控制模块
**功能:**
- FOC电机初始化和控制
- 编码器读取
- 速度和力矩控制
- PID参数设置

**主要接口:**
- `init()` - 初始化电机
- `initFOC(offset)` - 初始化FOC
- `update()` - 更新电机状态
- `move(target)` - 移动电机
- `setVelocityPID(p, i)` - 设置速度PID

### 3. imu_sensor - IMU传感器模块
**功能:**
- MPU6050初始化和数据读取
- 卡尔曼滤波
- 角度和角速度计算
- I2C通信

**主要接口:**
- `init()` - 初始化IMU
- `update()` - 更新传感器数据
- `getKalmanAngleZ()` - 获取卡尔曼滤波角度
- `getGyroZRate()` - 获取角速度

### 4. lqr_controller - LQR控制器模块
**功能:**
- LQR平衡控制算法
- 稳定性检测
- 参数自适应调整

**主要接口:**
- `calculate(angle, vel, motor_vel)` - 计算控制量
- `constrainAngle(x)` - 角度约束
- `setK3Parameters()` / `setK4Parameters()` - 设置LQR参数

### 5. eeprom_manager - EEPROM管理模块
**功能:**
- EEPROM初始化
- 参数读写
- 数据持久化

**主要接口:**
- `init()` - 初始化EEPROM
- `writeFloat(addr, value)` - 写入浮点数
- `readFloat(addr)` - 读取浮点数
- `commit()` - 提交更改

### 6. battery - 电池管理模块
**功能:**
- 电池电压检测
- 低电压保护

**主要接口:**
- `init()` - 初始化
- `update()` - 更新电压
- `getVoltage()` - 获取电压
- `isLowVoltage()` - 检查低电压

### 7. wifi_comm - WiFi通信模块
**功能:**
- WiFi AP模式
- UDP通信
- OTA固件更新
- 数据发送

**主要接口:**
- `init()` - 初始化WiFi
- `update()` - 更新WiFi状态
- `sendData(data)` - 发送数据
- `setEnabled(enabled)` - 启用/禁用WiFi

### 8. command_handler - 命令处理模块
**功能:**
- 串口命令解析
- UDP命令处理
- 参数设置

**支持的命令:**
- `TA` - 设置目标角度
- `SV` - 设置摇摆电压
- `SA` - 设置摇摆角度
- `VP1/VI1/VP2/VI2` - 设置PID参数
- `K31/K32/K33/K41/K42/K43` - 设置LQR参数
- `START` - 开始/停止数据发送
- `MOTOR` - 启用/禁用电机

### 9. touch_rgb - 触摸和RGB模块
**功能:**
- 触摸按键检测(单击/长按)
- RGB灯效控制
- 多种灯效模式

**触摸功能:**
- 按键0: 降低亮度 / 长按切换灯效(向下)
- 按键1: 提高亮度 / 长按切换灯效(向上)
- 按键2: 开关灯效 / 长按开关WiFi

**灯效模式:**
- 0: 关闭
- 1: 速度响应
- 2-3: 流水灯
- 4: 彩虹流动
- 5-6: 彩虹效果
- 7: 呼吸彩虹

## 使用说明

### 编译和上传
1. 将整个 `cladueTest` 文件夹放入Arduino项目目录
2. 打开 `main_new.ino`
3. 确保安装了以下库:
   - SimpleFOC
   - Adafruit_NeoPixel
   - AsyncUDP
   - ArduinoOTA
4. 选择开发板: ESP32 Dev Module
5. 编译并上传

### WiFi配置
- 设备会创建一个名为 `ESP32-XXXXXX` 的AP
- 连接后IP地址为: 192.168.4.1
- UDP端口: 2333

### 参数调整
通过串口或UDP发送命令:
```
TA90        # 设置平衡角度为90度
SV2.5       # 设置摇摆电压为2.5V
VP1 0.3     # 设置非稳态P参数为0.3
```

## 优势

### 相比原始代码的改进:
1. **模块化设计** - 每个功能独立成模块，易于维护
2. **代码复用** - 模块可以在其他项目中复用
3. **可读性强** - 清晰的文件结构和命名
4. **易于调试** - 模块独立，问题定位更快
5. **扩展性好** - 添加新功能只需新增模块
6. **降低耦合** - 模块间通过接口通信

### 主文件简化:
- 原始: 850行
- 重构后: ~250行
- 减少了70%的代码量

## 注意事项

1. **引脚配置**: 所有引脚定义在 `config.h` 中，修改硬件时只需修改此文件
2. **参数调整**: LQR和PID参数在 `lqr_controller` 中，根据电机特性调整
3. **电机极对数**: 在 `config.h` 中设置 `MOTOR_POLE_PAIRS`
4. **电压检测**: 如果PCB无电压检测电路，注释掉 `config.h` 中的 `BAT_VOLTAGE_SENSE_PIN`

## 开发者

原作者: 灯哥开源FOC
重构: Claude AI Assistant
日期: 2026-01-29

## 许可证

遵循原项目许可证
