#ifndef BATTERY_H
#define BATTERY_H

#include <Arduino.h>
#include "config.h"

class Battery {
public:
    Battery();
    void init();
    void update();
    double getVoltage();
    bool isLowVoltage();

private:
    double returnVoltageValue(int pin_no);

    double bat_voltage;
    bool battery_low;
    unsigned long voltage_last_time;
};

extern Battery battery;

#endif // BATTERY_H
