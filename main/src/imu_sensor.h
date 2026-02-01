#ifndef IMU_SENSOR_H
#define IMU_SENSOR_H

#include <Arduino.h>
#include <Wire.h>
#include "../lib/Kalman/Kalman.h"
#include "config.h"

class IMUSensor {
public:
    IMUSensor();
    void init();
    void update();

    // Getters
    double getKalmanAngleZ();
    double getGyroZRate();
    double getPitch();
    double getAccX();
    double getAccY();
    double getAccZ();

private:
    double acc2rotation(double x, double y);

    Kalman kalmanZ;
    double accX, accY, accZ;
    double gyroX, gyroY, gyroZ;
    double gyroZangle;
    double compAngleZ;
    double kalAngleZ;
    uint32_t timer;
    uint8_t i2cData[14];
};

extern IMUSensor imuSensor;

// I2C functions (from i2c.ino)
uint8_t i2cWrite(uint8_t registerAddress, uint8_t data, bool sendStop);
uint8_t i2cWrite(uint8_t registerAddress, uint8_t *data, uint8_t length, bool sendStop);
uint8_t i2cRead(uint8_t registerAddress, uint8_t *data, uint8_t nbytes);

#endif // IMU_SENSOR_H
