#ifndef LQR_CONTROLLER_H
#define LQR_CONTROLLER_H

#include <Arduino.h>

class LQRController {
public:
    LQRController();
    void init();
    float calculate(float pendulum_angle, float pendulum_velocity, float motor_velocity);
    float constrainAngle(float x);

    // Parameter setters
    void setK3Parameters(float k1, float k2, float k3);
    void setK4Parameters(float k1, float k2, float k3);
    void setVelocityPID(float vp1, float vi1, float vp2, float vi2);
    void setTargetAngle(float angle);
    void setSwingUpParams(float voltage, float angle);

    // Getters
    float getTargetAngle();
    float getSwingUpVoltage();
    float getSwingUpAngle();
    bool isStable();

    // Public parameters
    float LQR_K3_1, LQR_K3_2, LQR_K3_3;
    float LQR_K4_1, LQR_K4_2, LQR_K4_3;
    float v_p_1, v_i_1, v_p_2, v_i_2;
    float target_angle;
    float swing_up_voltage;
    float swing_up_angle;

private:
    bool stable;
    uint32_t last_unstable_time;
    uint32_t last_stable_time;
};

extern LQRController lqrController;

#endif // LQR_CONTROLLER_H
