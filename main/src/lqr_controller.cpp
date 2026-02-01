#include "lqr_controller.h"
#include <Preferences.h>

extern Preferences preferences;

// Helper function to get the sign of a number
static inline float _sign(float x) {
    if (x > 0) return 1.0;
    if (x < 0) return -1.0;
    return 0.0;
}

LQRController lqrController;

LQRController::LQRController() {
    // 默认参数
    LQR_K3_1 = 12;
    LQR_K3_2 = 1.9;
    LQR_K3_3 = 1.8;

    LQR_K4_1 = 4.4;
    LQR_K4_2 = 1.5;
    LQR_K4_3 = 1.42;

    v_p_1 = 0.25;
    v_i_1 = 15;
    v_p_2 = 0.1;
    v_i_2 = 10;

    target_angle = 89.5;
    swing_up_voltage = 2.3;
    swing_up_angle = 18;

    stable = false;
    last_unstable_time = 0;
    last_stable_time = 0;
}

void LQRController::init() {
    // 初始化完成
}

float LQRController::calculate(float p_angle, float p_vel, float m_vel) {
    // 检测稳定性
    if (abs(p_angle) > 8) {
        last_unstable_time = millis();
        if (stable) {
            target_angle = preferences.getFloat("target_angle", target_angle);
            stable = false;
        }
    }

    if ((millis() - last_unstable_time) > 1000 && !stable) {
        target_angle = target_angle + p_angle * 0.5;
        stable = true;
    }

    if ((millis() - last_stable_time) > 2500 && stable) {
        if (abs(m_vel) > 5) {
            last_stable_time = millis();
            target_angle -= _sign(m_vel) * 0.2;
        }
    }

    float u;
    if (!stable) {
        u = LQR_K3_1 * p_angle + LQR_K3_2 * p_vel + LQR_K3_3 * m_vel;
    } else {
        u = LQR_K4_1 * p_angle + LQR_K4_2 * p_vel + LQR_K4_3 * m_vel;
    }

    return u;
}

float LQRController::constrainAngle(float x) {
    float a = 0;
    if (x < 0) {
        a = 120 + x;
        if (a < abs(x))
            return a;
    }
    return x;
}

void LQRController::setK3Parameters(float k1, float k2, float k3) {
    LQR_K3_1 = k1;
    LQR_K3_2 = k2;
    LQR_K3_3 = k3;
}

void LQRController::setK4Parameters(float k1, float k2, float k3) {
    LQR_K4_1 = k1;
    LQR_K4_2 = k2;
    LQR_K4_3 = k3;
}

void LQRController::setVelocityPID(float vp1, float vi1, float vp2, float vi2) {
    v_p_1 = vp1;
    v_i_1 = vi1;
    v_p_2 = vp2;
    v_i_2 = vi2;
}

void LQRController::setTargetAngle(float angle) {
    target_angle = angle;
}

void LQRController::setSwingUpParams(float voltage, float angle) {
    swing_up_voltage = voltage;
    swing_up_angle = angle;
}

float LQRController::getTargetAngle() {
    return target_angle;
}

float LQRController::getSwingUpVoltage() {
    return swing_up_voltage;
}

float LQRController::getSwingUpAngle() {
    return swing_up_angle;
}

bool LQRController::isStable() {
    return stable;
}
