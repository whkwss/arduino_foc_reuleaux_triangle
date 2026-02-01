#include "imu_sensor.h"

IMUSensor imuSensor;

// I2C Constants
const uint8_t IMUAddress = 0x68;
const uint16_t I2C_TIMEOUT = 10;

IMUSensor::IMUSensor() {
    accX = accY = accZ = 0;
    gyroX = gyroY = gyroZ = 0;
    gyroZangle = 0;
    compAngleZ = 0;
    kalAngleZ = 0;
    timer = 0;
}

void IMUSensor::init() {
    Wire.begin(IMU_SDA_PIN, IMU_SCL_PIN, IMU_I2C_FREQ);

    // 配置MPU6050
    i2cData[0] = 7;     // Sample rate: 1000Hz
    i2cData[1] = 0x00;  // 260 Hz Acc filtering, 256 Hz Gyro filtering
    i2cData[2] = 0x00;  // Gyro Full Scale: ±250deg/s
    i2cData[3] = 0x00;  // Accelerometer Full Scale: ±2g

    while (i2cWrite(0x19, i2cData, 4, false));
    while (i2cWrite(0x6B, 0x01, true));  // PLL with X axis gyroscope
    while (i2cRead(0x75, i2cData, 1));

    if (i2cData[0] != 0x68) {
        LOG_ERROR("Error reading sensor");
        while (1);
    }

    delay(100);

    // 设置初始角度
    while (i2cRead(0x3B, i2cData, 6));
    accX = (int16_t)((i2cData[0] << 8) | i2cData[1]);
    accY = (int16_t)((i2cData[2] << 8) | i2cData[3]);
    accZ = (int16_t)((i2cData[4] << 8) | i2cData[5]);

    double pitch = acc2rotation(accX, accY);
    kalmanZ.setAngle(pitch);
    gyroZangle = pitch;
    timer = micros();

    LOG_INFO("IMU initialized");
}

void IMUSensor::update() {
    // 读取MPU6050数据
    while (i2cRead(0x3B, i2cData, 14));

    accX = (int16_t)((i2cData[0] << 8) | i2cData[1]);
    accY = (int16_t)((i2cData[2] << 8) | i2cData[3]);
    accZ = (int16_t)((i2cData[4] << 8) | i2cData[5]);
    gyroX = (int16_t)((i2cData[8] << 8) | i2cData[9]);
    gyroY = (int16_t)((i2cData[10] << 8) | i2cData[11]);
    gyroZ = (int16_t)((i2cData[12] << 8) | i2cData[13]);

    double dt = (double)(micros() - timer) / 1000000;
    timer = micros();

    double pitch = acc2rotation(accX, accY);
    double gyroZrate = gyroZ / 131.0;

    kalAngleZ = kalmanZ.getAngle(pitch, gyroZrate + GYRO_Z_OFFSET, dt);
    gyroZangle += (gyroZrate + GYRO_Z_OFFSET) * dt;
    compAngleZ = 0.93 * (compAngleZ + (gyroZrate + GYRO_Z_OFFSET) * dt) + 0.07 * pitch;

    // 重置陀螺仪角度
    if (gyroZangle < -180 || gyroZangle > 180) {
        gyroZangle = kalAngleZ;
    }
}

double IMUSensor::getKalmanAngleZ() {
    return kalAngleZ;
}

double IMUSensor::getGyroZRate() {
    return gyroZ / 131.0;
}

double IMUSensor::getPitch() {
    return acc2rotation(accX, accY);
}

double IMUSensor::getAccX() { return accX; }
double IMUSensor::getAccY() { return accY; }
double IMUSensor::getAccZ() { return accZ; }

double IMUSensor::acc2rotation(double x, double y) {
    double tmp_kalAngleZ = (atan(x / y) / 1.570796 * 90);
    if (y < 0) {
        return (tmp_kalAngleZ + 180);
    } else if (x < 0) {
        if (!isnan(kalAngleZ) && (tmp_kalAngleZ + 360 - kalAngleZ) > 100) {
            if (tmp_kalAngleZ < 0 && kalAngleZ < 0)
                return tmp_kalAngleZ;
            else
                return tmp_kalAngleZ;
        } else
            return (tmp_kalAngleZ + 360);
    } else {
        return tmp_kalAngleZ;
    }
}

// I2C Functions
uint8_t i2cWrite(uint8_t registerAddress, uint8_t data, bool sendStop) {
    return i2cWrite(registerAddress, &data, 1, sendStop);
}

uint8_t i2cWrite(uint8_t registerAddress, uint8_t *data, uint8_t length, bool sendStop) {
    Wire.beginTransmission(IMUAddress);
    Wire.write(registerAddress);
    Wire.write(data, length);
    uint8_t rcode = Wire.endTransmission(sendStop);
    if (rcode) {
        LOG_ERRORF("i2cWrite failed: %d", rcode);
    }
    return rcode;
}

uint8_t i2cRead(uint8_t registerAddress, uint8_t *data, uint8_t nbytes) {
    uint32_t timeOutTimer;
    Wire.beginTransmission(IMUAddress);
    Wire.write(registerAddress);
    uint8_t rcode = Wire.endTransmission(false);
    if (rcode) {
        LOG_ERRORF("i2cRead failed: %d", rcode);
        return rcode;
    }
    Wire.requestFrom(IMUAddress, nbytes, (uint8_t)true);
    for (uint8_t i = 0; i < nbytes; i++) {
        if (Wire.available())
            data[i] = Wire.read();
        else {
            timeOutTimer = micros();
            while (((micros() - timeOutTimer) < I2C_TIMEOUT) && !Wire.available());
            if (Wire.available())
                data[i] = Wire.read();
            else {
                LOG_ERROR("i2cRead timeout");
                return 5;
            }
        }
    }
    return 0;
}
