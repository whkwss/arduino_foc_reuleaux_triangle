#include "battery.h"

Battery battery;

Battery::Battery() {
    bat_voltage = 0;
    battery_low = false;
    voltage_last_time = 0;
}

void Battery::init() {
    // 初始化完成
}

void Battery::update() {
#if defined(BAT_VOLTAGE_SENSE_PIN)
    unsigned long currentMillis = millis();
    if (currentMillis - voltage_last_time >= 1000) {
        voltage_last_time = currentMillis;
        bat_voltage = returnVoltageValue(BAT_VOLTAGE_SENSE_PIN);

        if (bat_voltage < MIN_VOLTAGE && !battery_low) {
            battery_low = true;
            LOG_WARNF("%.2fV battery_low!!", bat_voltage);
        }

        if (battery_low && bat_voltage >= (MIN_VOLTAGE + 0.5)) {
            LOG_INFOF("%.2fV battery ok", bat_voltage);
            digitalWrite(ACTIVE_PIN, 0);
        }
    }
#endif
}

double Battery::getVoltage() {
    return bat_voltage;
}

bool Battery::isLowVoltage() {
    return battery_low;
}

double Battery::returnVoltageValue(int pin_no) {
    double tmp = 0;
    double ADCVoltage;
    double inputVoltage;

    analogSetPinAttenuation(pin_no, ADC_6db);

    for (int i = 0; i < 20; i++) {
        ADCVoltage = analogReadMilliVolts(pin_no) / 1000.0;
        inputVoltage = (ADCVoltage * R1_VOLTAGE) / R2_VOLTAGE;
        tmp = tmp + inputVoltage + ADCVoltage;
    }

    inputVoltage = tmp / 20;
    if (inputVoltage != 0)
        inputVoltage = inputVoltage + 0.001;

    return inputVoltage;
}
