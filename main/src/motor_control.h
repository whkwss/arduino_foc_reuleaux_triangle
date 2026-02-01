#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <SimpleFOC.h>
#include "config.h"

class MotorControl {
public:
    MotorControl();
    void init();
    void initFOC(float offset = 0);
    void update();
    void enable();
    void disable();
    void setVelocityPID(float p, float i);
    void setControlMode(MotionControlType mode);
    void move(float target);

    // Getters
    float getVelocity();
    float getVoltageQ();
    BLDCMotor* getMotor();

private:
    static float readSensorCallback();
    static void initSensorCallback();

    BLDCMotor motor;
    BLDCDriver3PWM driver;
    GenericSensor sensor;
};

extern MotorControl motorControl;

#endif // MOTOR_CONTROL_H
