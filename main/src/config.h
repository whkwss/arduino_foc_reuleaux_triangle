#ifndef CONFIG_H
#define CONFIG_H

// Debug Configuration
// 日志等级: 0=关闭, 1=ERROR, 2=WARN, 3=INFO, 4=DEBUG
#define LOG_LEVEL 4

#define LOG_LEVEL_NONE  0
#define LOG_LEVEL_ERROR 1
#define LOG_LEVEL_WARN  2
#define LOG_LEVEL_INFO  3
#define LOG_LEVEL_DEBUG 4

#if LOG_LEVEL >= LOG_LEVEL_ERROR
  #define LOG_ERROR(x) Serial.print("[ERROR] "); Serial.println(x)
  #define LOG_ERRORF(...) Serial.print("[ERROR] "); Serial.printf(__VA_ARGS__); Serial.println()
#else
  #define LOG_ERROR(x)
  #define LOG_ERRORF(...)
#endif

#if LOG_LEVEL >= LOG_LEVEL_WARN
  #define LOG_WARN(x) Serial.print("[WARN] "); Serial.println(x)
  #define LOG_WARNF(...) Serial.print("[WARN] "); Serial.printf(__VA_ARGS__); Serial.println()
#else
  #define LOG_WARN(x)
  #define LOG_WARNF(...)
#endif

#if LOG_LEVEL >= LOG_LEVEL_INFO
  #define LOG_INFO(x) Serial.print("[INFO] "); Serial.println(x)
  #define LOG_INFOF(...) Serial.print("[INFO] "); Serial.printf(__VA_ARGS__); Serial.println()
#else
  #define LOG_INFO(x)
  #define LOG_INFOF(...)
#endif

#if LOG_LEVEL >= LOG_LEVEL_DEBUG
  #define LOG_DEBUG(x) Serial.print("[DEBUG] "); Serial.println(x)
  #define LOG_DEBUGF(...) Serial.print("[DEBUG] "); Serial.printf(__VA_ARGS__); Serial.println()
#else
  #define LOG_DEBUG(x)
  #define LOG_DEBUGF(...)
#endif

// Pin Definitions
#define ACTIVE_PIN 4              // 状态灯
#define BAT_VOLTAGE_SENSE_PIN 34  // 电池电压检测ADC

// FOC Motor Pins
#define MOTOR_PIN_1 32
#define MOTOR_PIN_2 33
#define MOTOR_PIN_3 25

// Encoder Pins
#define ENCODER_CLK_PIN 5
#define ENCODER_CS_PIN 22
#define ENCODER_DATA_PIN 23

// IMU Pins
#define IMU_SDA_PIN 19
#define IMU_SCL_PIN 18

// Battery Voltage Detection
const double R1_VOLTAGE = 62000;  // 62K
const double R2_VOLTAGE = 10000;  // 10K
const double MIN_VOLTAGE = 9;     // 电池检测最低电压

// Motor Parameters
#define MOTOR_POLE_PAIRS 7        // 极对数

// WiFi Configuration
#define SERVER_NAME "ESP32-Reuleaux-RGB"
const unsigned int LOCAL_UDP_PORT = 2333;

// IMU Configuration
#define GYRO_Z_OFFSET -0.19
#define IMU_I2C_FREQ 4000000      // 400kHz

#endif // CONFIG_H
