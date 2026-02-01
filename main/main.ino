/**
 * ESP32 FOC Self-Balancing Robot (Reuleaux Triangle)
 * 灯哥开源FOC: https://gitee.com/ream_d/Deng-s-foc-controller
 *
 * 重构版本 - 模块化设计
 *
 * 功能模块:
 * - motor_control: FOC电机控制
 * - imu_sensor: MPU6050传感器和卡尔曼滤波
 * - lqr_controller: LQR平衡控制算法
 * - eeprom_manager: EEPROM参数存储
 * - battery: 电池电压检测
 * - wifi_comm: WiFi通信和OTA更新
 * - command_handler: 命令处理
 * - touch_rgb: 触摸和RGB灯效
 */

#include <SimpleFOC.h>
#include <Preferences.h>
#include "src/config.h"
#include "src/motor_control.h"
#include "src/imu_sensor.h"
#include "src/lqr_controller.h"
#include "src/battery.h"
#include "src/wifi_comm.h"
#include "src/command_handler.h"
#include "src/touch_rgb.h"

// 全局变量
char send_buffer[255];
Preferences preferences;

void printSystemInfo() {
    uint32_t chipId = 0;
    for (int i = 0; i < 17; i = i + 8) {
        chipId |= ((ESP.getEfuseMac() >> (40 - i)) & 0xff) << i;
    }
    LOG_INFOF("Chip ID: %d", chipId);
    LOG_INFOF("ESP32 Chip ID = %04X%08X", (uint16_t)(ESP.getEfuseMac() >> 32), (uint32_t)ESP.getEfuseMac());
    LOG_INFOF("Chip model = %s Rev %d", ESP.getChipModel(), ESP.getChipRevision());
    LOG_INFOF("This chip has %d cores CpuFreqMHz = %u", ESP.getChipCores(), ESP.getCpuFreqMHz());
    LOG_INFOF("SDK version: %s", ESP.getSdkVersion());
    LOG_INFOF("Total heap size = %u, Available heap = %u", ESP.getHeapSize(), ESP.getFreeHeap());
}

void loadParametersFromEEPROM() {
    LOG_INFO("=== Loading Parameters ===");

    // 检查是否需要初始化
    bool needsInit = !preferences.isKey("target_angle");
    LOG_INFOF("Needs initialization: %s", needsInit ? "YES" : "NO");

    if (needsInit) {
        LOG_WARN("First write - initializing Preferences");
        preferences.putFloat("target_angle", lqrController.target_angle);
        preferences.putFloat("swing_voltage", lqrController.swing_up_voltage);
        preferences.putFloat("swing_angle", lqrController.swing_up_angle);
        preferences.putFloat("vp1", lqrController.v_p_1);
        preferences.putFloat("vi1", lqrController.v_i_1);
        preferences.putFloat("vp2", lqrController.v_p_2);
        preferences.putFloat("vi2", lqrController.v_i_2);
        preferences.putUChar("brightness", touchRGB.getBrightness());
        preferences.putUChar("rgb_flag", touchRGB.getRGBFlag());
        preferences.putFloat("motor_offset", 0);
        LOG_INFO("Default parameters saved");
    } else {
        // 从Preferences加载参数
        LOG_INFO("Reading stored parameters...");
        lqrController.target_angle = preferences.getFloat("target_angle", lqrController.target_angle);
        lqrController.swing_up_voltage = preferences.getFloat("swing_voltage", lqrController.swing_up_voltage);
        lqrController.swing_up_angle = preferences.getFloat("swing_angle", lqrController.swing_up_angle);
        lqrController.v_p_1 = preferences.getFloat("vp1", lqrController.v_p_1);
        lqrController.v_i_1 = preferences.getFloat("vi1", lqrController.v_i_1);
        lqrController.v_p_2 = preferences.getFloat("vp2", lqrController.v_p_2);
        lqrController.v_i_2 = preferences.getFloat("vi2", lqrController.v_i_2);
        touchRGB.setBrightness(preferences.getUChar("brightness", touchRGB.getBrightness()));
        touchRGB.setRGBFlag(preferences.getUChar("rgb_flag", touchRGB.getRGBFlag()));

        motorControl.setVelocityPID(lqrController.v_p_1, lqrController.v_i_1);

        LOG_DEBUGF("  target_angle: %.2f", lqrController.target_angle);
        LOG_DEBUGF("  swing_voltage: %.2f", lqrController.swing_up_voltage);
        LOG_DEBUGF("  vp1: %.2f, vi1: %.2f", lqrController.v_p_1, lqrController.v_i_1);
    }

    LOG_INFO("=== Parameters Loaded ===");
}

void setup() {
    Serial.begin(115200);

    // 状态灯初始化
    pinMode(ACTIVE_PIN, OUTPUT);
    digitalWrite(ACTIVE_PIN, LOW);

    // 打印系统信息
    printSystemInfo();

    // 初始化Preferences
    LOG_INFO("Initializing Preferences...");
    preferences.begin("foc-robot", false);
    LOG_INFO("Preferences initialized");

    // 加载参数
    loadParametersFromEEPROM();

    // 初始化命令处理器
    LOG_INFO("Initializing command handler...");
    commandHandler.init();

    // 初始化RGB和触摸
    LOG_INFO("Initializing RGB and touch...");
    touchRGB.init();

    // 初始化IMU
    LOG_INFO("Initializing IMU sensor...");
    imuSensor.init();

    // 初始化电机
    LOG_INFO("Initializing motor...");
    motorControl.init();

    // 初始化FOC (使用Preferences存储的motor_offset)
    LOG_INFO("Initializing FOC...");
    float offset = preferences.getFloat("motor_offset", 0);
    LOG_INFOF("Motor offset: %.4f", offset);

    if (offset > 0) {
        LOG_INFOF("Using stored offset: %.4f", offset);
        motorControl.initFOC(offset);
    } else {
        LOG_INFO("Calibrating motor offset...");
        motorControl.initFOC();
        float calibrated_offset = motorControl.getMotor()->zero_electric_angle;
        LOG_INFOF("Calibrated offset: %.4f", calibrated_offset);
        preferences.putFloat("motor_offset", calibrated_offset);
        LOG_INFO("Motor offset saved");
    }

    // 初始化WiFi
    LOG_INFO("Initializing WiFi...");
    wifiComm.init();

    // 初始化电池检测
    battery.init();

    // 初始化LQR控制器
    lqrController.init();

    LOG_INFO("Motor ready.");
    LOG_INFO("System initialized successfully!");

    digitalWrite(ACTIVE_PIN, HIGH);
}

void loop() {
    // 更新传感器
    imuSensor.update();

    // 更新电机FOC
    motorControl.update();

    // 更新WiFi
    wifiComm.update();

    // 更新电池电压
    battery.update();

    // 更新触摸和RGB
    touchRGB.update();

    // 获取当前角度和角速度
    double kalAngleZ = imuSensor.getKalmanAngleZ();
    double gyroZrate = imuSensor.getGyroZRate();
    float pendulum_angle = lqrController.constrainAngle(
        fmod(kalAngleZ, 120) - lqrController.target_angle
    );

    // 控制逻辑
    if (test_flag == 0) {  // 正常控制模式
        if (abs(pendulum_angle) < lqrController.swing_up_angle) {
            // 平衡控制
            target_velocity = lqrController.calculate(
                pendulum_angle, gyroZrate, motorControl.getVelocity()
            );

            if (abs(target_velocity) > 120)
                target_velocity = _sign(target_velocity) * 120;

            // 根据稳定性设置PID参数
            if (lqrController.isStable()) {
                motorControl.setVelocityPID(lqrController.v_p_2, lqrController.v_i_2);
            } else {
                motorControl.setVelocityPID(lqrController.v_p_1, lqrController.v_i_1);
            }

            motorControl.setControlMode(MotionControlType::velocity);
            motorControl.move(target_velocity);
        } else {
            // 摇摆控制
            motorControl.setControlMode(MotionControlType::torque);
            target_voltage = -_sign(gyroZrate) * lqrController.swing_up_voltage;
            motorControl.move(target_voltage);
        }
    } else if (test_flag == 1) {
        // 测试模式 - 力矩控制
        motorControl.move(target_voltage);
    } else {
        // 测试模式 - 速度控制
        motorControl.move(target_velocity);
    }

    // 串口输出数据 (仅在DEBUG级别输出)
#if LOG_LEVEL >= LOG_LEVEL_DEBUG
    Serial.print(imuSensor.getPitch()); Serial.print("\\t");
    Serial.print(kalAngleZ); Serial.print("\\t");
    Serial.print(target_voltage); Serial.print("\\t");
    Serial.print(motorControl.getVelocity()); Serial.print("\\t");
    Serial.print(motorControl.getVoltageQ()); Serial.print("\\t");
    Serial.print(lqrController.target_angle); Serial.print("\\t");
    Serial.print(pendulum_angle); Serial.print("\\t");
    Serial.print(gyroZrate); Serial.print("\\t");
    Serial.print("\\r\\n");
#endif

    // WiFi数据发送
    if (wifiComm.getDataFlag()) {
        memset(send_buffer, 0, strlen(send_buffer));

        wifiComm.wifiPrint("v", motorControl.getVelocity());
        wifiComm.wifiPrint("vq", motorControl.getVoltageQ());
        wifiComm.wifiPrint("p", pendulum_angle);
        wifiComm.wifiPrint("t", lqrController.target_angle);
        wifiComm.wifiPrint("k", kalAngleZ);
        wifiComm.wifiPrint("g", gyroZrate);
        wifiComm.wifiPrint("VT", battery.getVoltage());

        wifiComm.sendData(send_buffer);
    }
}
