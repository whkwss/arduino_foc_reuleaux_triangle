#ifndef TOUCH_RGB_H
#define TOUCH_RGB_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "config.h"

// RGB LED Configuration
#define LED_PIN 16
#define LED_COUNT 21

class TouchRGB {
public:
    TouchRGB();
    void init();
    void update();
    void updateRGB();
    void touchUpdate();

    // Touch functions
    void touchInit(int touchID, uint8_t touchPin);
    void touchAttach(int touchID, uint8_t touchPin);
    void singleEvent(int touchID);
    void longEvent(int touchID);

    // RGB functions
    void rgbOff();
    void strip1();
    void strip2();
    void strip3();
    void rainbow1();
    void rainbow2();
    void pulseRainbow1();
    void colorWipeDelay(uint32_t color, uint8_t wait);

    // Getters/Setters
    uint8_t getBrightness();
    void setBrightness(uint8_t b);
    uint8_t getRGBFlag();
    void setRGBFlag(uint8_t flag);

private:
    uint32_t wheel(byte wheelPos);

    Adafruit_NeoPixel strip;
    uint8_t brightness;
    uint8_t rgb_flag;
    uint8_t rgb_modle;

    // Touch variables
    int threshold_top[3];
    int touch_count[3];
    int touch_touched[3];
    bool touch_STATE[3];
    unsigned long touch_last_time;

    // RGB animation variables
    unsigned long pixelPrevious;
    int pixelInterval;
    int pixelQueue;
    int pixelCycle;
    uint16_t pixelCurrent;
    uint16_t pixelNumber;
};

extern TouchRGB touchRGB;

#endif // TOUCH_RGB_H
