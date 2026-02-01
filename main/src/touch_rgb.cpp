#include "touch_rgb.h"
#include "wifi_comm.h"
#include "motor_control.h"
#include <Preferences.h>

extern Preferences preferences;

TouchRGB touchRGB;

TouchRGB::TouchRGB() : strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800) {
    brightness = 30;
    rgb_flag = 1;
    rgb_modle = 8;

    for (int i = 0; i < 3; i++) {
        threshold_top[i] = 30;
        touch_count[i] = 0;
        touch_touched[i] = 0;
        touch_STATE[i] = true;
    }

    touch_last_time = 0;
    pixelPrevious = 0;
    pixelInterval = 50;
    pixelQueue = 0;
    pixelCycle = 0;
    pixelCurrent = 0;
    pixelNumber = LED_COUNT;
}

void TouchRGB::init() {
    strip.begin();
    strip.show();
    strip.setBrightness(brightness);

    colorWipeDelay(strip.Color(255, 106, 106), 50);
    colorWipeDelay(strip.Color(0, 255, 255), 50);
    colorWipeDelay(strip.Color(148, 0, 211), 50);

    touchInit(0, T2);
    touchInit(1, T3);
    touchInit(2, T4);
}

void TouchRGB::update() {
    touchUpdate();
    updateRGB();
}

void TouchRGB::touchUpdate() {
    unsigned long currentMillis = millis();
    if (currentMillis - touch_last_time >= 10) {
        touch_last_time = currentMillis;

        touchAttach(0, T2);
        touchAttach(1, T3);
        touchAttach(2, T4);

        for (int i = 0; i < 3; i++) {
            if (touch_STATE[i] && touch_touched[i]) {
                if (touch_touched[i] == 1) {
                    singleEvent(i);
                } else {
                    longEvent(i);
                }
            }
        }
    }
}

void TouchRGB::updateRGB() {
    unsigned long currentMillis = millis();
    if (currentMillis - pixelPrevious >= pixelInterval) {
        pixelPrevious = currentMillis;

        switch (rgb_flag) {
            case 0:
                rgbOff();
                break;
            case 1:
                if (motorControl.getVelocity() > 0) {
                    pixelInterval = 150 - motorControl.getVelocity();
                    strip2();
                } else {
                    pixelInterval = 150 + motorControl.getVelocity();
                    strip3();
                }
                break;
            case 2:
                pixelInterval = 100;
                strip2();
                break;
            case 3:
                pixelInterval = 100;
                strip3();
                break;
            case 4:
                strip1();
                break;
            case 5:
                rainbow1();
                break;
            case 6:
                rainbow2();
                break;
            case 7:
                pulseRainbow1();
                break;
        }
    }
}

void TouchRGB::touchInit(int touchID, uint8_t touchPin) {
    float num = 0;
    for (int i = 0; i < 20; i++) {
        int touchread = touchRead(touchPin);
        num += touchread;
        delay(10);
    }
    threshold_top[touchID] = num * 0.05 - 15;
}

void TouchRGB::touchAttach(int touchID, uint8_t touchPin) {
    int touchread = touchRead(touchPin);
    if (touchread <= threshold_top[touchID]) {
        touch_count[touchID]++;
    } else {
        if (touch_count[touchID] >= 10 && touch_count[touchID] < 80)
            touch_touched[touchID] = 1;
        else if (touch_count[touchID] >= 80)
            touch_touched[touchID] = 2;
        else
            touch_touched[touchID] = 0;
        touch_count[touchID] = 0;
    }
}

void TouchRGB::singleEvent(int touchID) {
    switch (touchID) {
        case 0:
            if (brightness <= 15)
                brightness = 15;
            else
                brightness -= 15;
            preferences.putUChar("brightness", brightness);
            strip.setBrightness(brightness);
            break;
        case 1:
            if (brightness >= 240)
                brightness = 240;
            brightness += 15;
            preferences.putUChar("brightness", brightness);
            strip.setBrightness(brightness);
            break;
        case 2:
            if (rgb_flag)
                rgb_flag = 0;
            else
                rgb_flag = preferences.getUChar("rgb_flag", rgb_flag);
            break;
    }
}

void TouchRGB::longEvent(int touchID) {
    switch (touchID) {
        case 0:
            if (rgb_flag <= 1)
                rgb_flag = rgb_modle;
            rgb_flag--;
            strip.setBrightness(brightness);
            preferences.putUChar("rgb_flag", rgb_flag);
            break;
        case 1:
            rgb_flag++;
            if (rgb_flag >= rgb_modle)
                rgb_flag = 1;
            strip.setBrightness(brightness);
            preferences.putUChar("rgb_flag", rgb_flag);
            break;
        case 2:
            if (wifiComm.isEnabled()) {
                motorControl.enable();
                wifiComm.setEnabled(false);
                LOG_INFO("WIFI_OFF");
            } else {
                motorControl.disable();
                wifiComm.setEnabled(true);
                LOG_INFO("WIFI_ON");

                // 重置电机offset以便重新校准
                preferences.putFloat("motor_offset", 0);
                LOG_INFO("Motor offset reset for recalibration");
            }
            break;
    }
}

// RGB Functions
uint32_t TouchRGB::wheel(byte wheelPos) {
    wheelPos = 255 - wheelPos;
    if (wheelPos < 85) {
        return strip.Color(255 - wheelPos * 3, 0, wheelPos * 3);
    }
    if (wheelPos < 170) {
        wheelPos -= 85;
        return strip.Color(0, wheelPos * 3, 255 - wheelPos * 3);
    }
    wheelPos -= 170;
    return strip.Color(wheelPos * 3, 255 - wheelPos * 3, 0);
}

void TouchRGB::colorWipeDelay(uint32_t color, uint8_t wait) {
    for (uint16_t i = 0; i < strip.numPixels(); i++) {
        strip.setPixelColor(i, color);
        strip.show();
        delay(wait);
    }
}

void TouchRGB::strip1() {
    pixelInterval = 100;
    strip.fill(strip.Color(0, 0, 0));
    for (int i = 0; i < 5; i++) {
        strip.setPixelColor((i + pixelNumber - pixelCycle) % pixelNumber,
                            wheel((i * 10 + pixelQueue) & 255));
        strip.setPixelColor((i + pixelNumber - pixelCycle + 11) % pixelNumber,
                            wheel((i * 10 + pixelQueue + 128) & 255));
    }
    strip.show();
    pixelCycle++;
    if (pixelCycle >= pixelNumber)
        pixelCycle = 0;
    pixelQueue++;
    if (pixelQueue >= 256)
        pixelQueue = 0;
}

void TouchRGB::strip2() {
    strip.fill(strip.Color(0, 0, 0));
    for (int i = 0; i < 5; i++) {
        int j = (4 - i) % 7 * (150 / 5) + 1;
        strip.setPixelColor((i + pixelNumber - pixelCycle) % pixelNumber,
                            strip.Color(j, j, j));
        strip.setPixelColor((i + pixelNumber - pixelCycle + 11) % pixelNumber,
                            strip.Color(j, j, j));
    }
    strip.show();
    pixelCycle++;
    if (pixelCycle >= pixelNumber)
        pixelCycle = 0;
}

void TouchRGB::strip3() {
    strip.fill(strip.Color(0, 0, 0));
    for (int i = 0; i < 5; i++) {
        int j = i % 7 * (150 / 5) + 1;
        strip.setPixelColor((i + pixelCycle) % pixelNumber, strip.Color(j, j, j));
        strip.setPixelColor((i + pixelCycle + 11) % pixelNumber, strip.Color(j, j, j));
    }
    strip.show();
    pixelCycle++;
    if (pixelCycle >= pixelNumber)
        pixelCycle = 0;
}

void TouchRGB::rainbow1() {
    pixelInterval = 30;
    for (uint16_t i = 0; i < pixelNumber; i++) {
        strip.setPixelColor(i, wheel((i + pixelCycle) & 255));
    }
    strip.show();
    pixelCycle++;
    if (pixelCycle >= 256)
        pixelCycle = 0;
}

void TouchRGB::rainbow2() {
    pixelInterval = 30;
    pixelCycle += 256;
    strip.rainbow(pixelCycle);
    strip.show();
    if (pixelCycle >= 5 * 65536)
        pixelCycle = 0;
}

void TouchRGB::pulseRainbow1() {
    pixelInterval = 30;
    pixelQueue += 1;
    if (pixelQueue >= brightness * 2)
        pixelQueue = 0;
    if (pixelQueue < brightness)
        strip.setBrightness(pixelQueue);
    else
        strip.setBrightness(brightness + brightness - pixelQueue);
    pixelCycle += 256;
    strip.rainbow(pixelCycle);
    strip.show();
    if (pixelCycle >= 5 * 65536)
        pixelCycle = 0;
}

void TouchRGB::rgbOff() {
    pixelInterval = 100;
    strip.fill(strip.Color(0, 0, 0));
    strip.show();
}

uint8_t TouchRGB::getBrightness() {
    return brightness;
}

void TouchRGB::setBrightness(uint8_t b) {
    brightness = b;
    strip.setBrightness(brightness);
}

uint8_t TouchRGB::getRGBFlag() {
    return rgb_flag;
}

void TouchRGB::setRGBFlag(uint8_t flag) {
    rgb_flag = flag;
}
