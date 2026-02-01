#ifndef WIFI_COMM_H
#define WIFI_COMM_H

#include <Arduino.h>
#include <WiFi.h>
#include <AsyncUDP.h>
#include <ArduinoOTA.h>
#include "config.h"

class WiFiComm {
public:
    WiFiComm();
    void init();
    void update();
    void sendData(const char* data);
    void wifiPrint(char* key, double value);
    bool isEnabled();
    void setEnabled(bool enabled);
    bool getDataFlag();
    void setDataFlag(bool flag);

private:
    void autoWifiConfig();
    static void onPacketCallback(AsyncUDPPacket packet);

    AsyncUDP udp;
    bool wifi_enabled;
    bool wifi_data_flag;
    char mac_address[20];
    char send_buffer[255];
};

extern WiFiComm wifiComm;

#endif // WIFI_COMM_H
