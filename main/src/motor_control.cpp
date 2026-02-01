#include "motor_control.h"

MotorControl motorControl;

MotorControl::MotorControl()
    : motor(MOTOR_POLE_PAIRS),
      driver(MOTOR_PIN_1, MOTOR_PIN_2, MOTOR_PIN_3),
      sensor(readSensorCallback, initSensorCallback) {
}

void MotorControl::init() {
    // 初始化传感器
    sensor.init();
    motor.linkSensor(&sensor);

    // 驱动器配置
    driver.voltage_power_supply = 12;
    driver.init();
    motor.linkDriver(&driver);

    // FOC配置
    motor.foc_modulation = FOCModulationType::SpaceVectorPWM;
    motor.controller = MotionControlType::torque;

    // 速度环配置
    motor.PID_velocity.P = 0.25;
    motor.PID_velocity.I = 15;

    // 限制配置
    motor.voltage_limit = 12;
    motor.velocity_limit = 40;
    motor.LPF_velocity.Tf = 0.01;

    // 初始化电机
    motor.init();
}

void MotorControl::initFOC(float offset) {
    if (offset > 0) {
        motor.sensor_direction = Direction::CW;
        motor.zero_electric_angle = offset;
        motor.initFOC();
    } else {
        motor.initFOC();
    }
}

void MotorControl::update() {
    sensor.update();
    motor.loopFOC();
}

void MotorControl::enable() {
    motor.enable();
}

void MotorControl::disable() {
    motor.disable();
}

void MotorControl::setVelocityPID(float p, float i) {
    motor.PID_velocity.P = p;
    motor.PID_velocity.I = i;
}

void MotorControl::setControlMode(MotionControlType mode) {
    motor.controller = mode;
}

void MotorControl::move(float target) {
    motor.move(target);
}

float MotorControl::getVelocity() {
    return motor.shaft_velocity;
}

float MotorControl::getVoltageQ() {
    return motor.voltage.q;
}

BLDCMotor* MotorControl::getMotor() {
    return &motor;
}

// 静态回调函数
float MotorControl::readSensorCallback() {
    digitalWrite(ENCODER_CS_PIN, 0);
    digitalWrite(ENCODER_CLK_PIN, 0);
    uint16_t ag = 0;

    for (int i = 0; i < 16; i++) {
        digitalWrite(ENCODER_CLK_PIN, 1);
        delayMicroseconds(1);
        ag = ag << 1;
        ag += digitalRead(ENCODER_DATA_PIN);
        digitalWrite(ENCODER_CLK_PIN, 0);
        delayMicroseconds(1);
    }

    digitalWrite(ENCODER_CS_PIN, 1);
    ag = ag >> 2;
    digitalWrite(ENCODER_CLK_PIN, 1);

    float rad = (float)ag * 2 * PI / 16384;
    if (rad < 0) {
        rad += 2 * PI;
    }
    return rad;
}

void MotorControl::initSensorCallback() {
    pinMode(ENCODER_CLK_PIN, OUTPUT);
    pinMode(ENCODER_CS_PIN, OUTPUT);
    pinMode(ENCODER_DATA_PIN, INPUT);
}
