#include "wifi_comm.h"
#include "command_handler.h"

WiFiComm wifiComm;

WiFiComm::WiFiComm() {
    wifi_enabled = false;
    wifi_data_flag = false;
    memset(mac_address, 0, sizeof(mac_address));
    memset(send_buffer, 0, sizeof(send_buffer));
}

void WiFiComm::init() {
    // 生成MAC地址
    sprintf(mac_address, "%02X", (uint32_t)(ESP.getEfuseMac() >> 24));
    sprintf(mac_address, "ESP32-%c%c%c%c%c%c",
            mac_address[4], mac_address[5],
            mac_address[2], mac_address[3],
            mac_address[0], mac_address[1]);
}

void WiFiComm::autoWifiConfig() {
    WiFi.mode(WIFI_AP);
    while (!WiFi.softAP(mac_address, "")) {};

    LOG_INFO("AP启动成功");
    LOG_INFO("Ready");
    LOG_INFOF("IP address: %s", WiFi.softAPIP().toString().c_str());

    byte mac[6];
    WiFi.macAddress(mac);
    WiFi.setHostname(SERVER_NAME);
    LOG_INFOF("macAddress 0x%02X:0x%02X:0x%02X:0x%02X:0x%02X:0x%02X",
              mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

    while (!udp.listen(LOCAL_UDP_PORT)) {}
    udp.onPacket(onPacketCallback);

    // OTA配置
    ArduinoOTA.setHostname(SERVER_NAME);
    ArduinoOTA.onStart([]() {
        String type = (ArduinoOTA.getCommand() == U_FLASH) ? "sketch" : "filesystem";
        LOG_INFOF("Start updating %s", type.c_str());
    });
    ArduinoOTA.onEnd([]() {
        LOG_INFO("OTA End");
    });
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        LOG_DEBUGF("Progress: %u%%", (progress / (total / 100)));
    });
    ArduinoOTA.onError([](ota_error_t error) {
        if (error == OTA_AUTH_ERROR) LOG_ERRORF("OTA Error[%u]: Auth Failed", error);
        else if (error == OTA_BEGIN_ERROR) LOG_ERRORF("OTA Error[%u]: Begin Failed", error);
        else if (error == OTA_CONNECT_ERROR) LOG_ERRORF("OTA Error[%u]: Connect Failed", error);
        else if (error == OTA_RECEIVE_ERROR) LOG_ERRORF("OTA Error[%u]: Receive Failed", error);
        else if (error == OTA_END_ERROR) LOG_ERRORF("OTA Error[%u]: End Failed", error);
    });
    ArduinoOTA.begin();
}

void WiFiComm::update() {
    if (wifi_enabled) {
        ArduinoOTA.handle();
    }
}

void WiFiComm::sendData(const char* data) {
    if (wifi_enabled && wifi_data_flag) {
        udp.writeTo((const unsigned char*)data, strlen(data),
                    IPAddress(192, 168, 4, 2), LOCAL_UDP_PORT);
    }
}

void WiFiComm::wifiPrint(char* key, double value) {
    char str[255];
    char num[255];
    sprintf(num, "%.2f", value);
    strcpy(str, key);
    strcat(str, num);
    strcat(send_buffer + strlen(send_buffer), str);
    strcat(send_buffer, ",\\0");
}

bool WiFiComm::isEnabled() {
    return wifi_enabled;
}

void WiFiComm::setEnabled(bool enabled) {
    if (enabled && !wifi_enabled) {
        autoWifiConfig();
    } else if (!enabled && wifi_enabled) {
        WiFi.disconnect();
        WiFi.mode(WIFI_OFF);
        LOG_INFO("WIFI_OFF");
    }
    wifi_enabled = enabled;
}

bool WiFiComm::getDataFlag() {
    return wifi_data_flag;
}

void WiFiComm::setDataFlag(bool flag) {
    wifi_data_flag = flag;
}

void WiFiComm::onPacketCallback(AsyncUDPPacket packet) {
    char* data = (char*)(packet.data());
    LOG_DEBUGF("Received UDP: %s", data);
    commandHandler.processCommand(data);
}
