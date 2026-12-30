#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>

class WiFiManagerESP
{
private:

    bool configured;
    bool connected;
    bool apMode;
    bool connecting;

    unsigned long connectStartMs;
    unsigned long lastReconnectAttemptMs;

    String ssid;
    String password;

    void onConnectedSuccess(bool fetchTimezone);

public:

    WiFiManagerESP();

    void begin();

    void loop();

    void startSetupMode();

    bool connect();

    bool isConfigured();

    bool isConnected();

    bool isAPMode();

    bool isConnecting();

    void saveCredentials(String ssid,
                         String password);

    String getSSID();

    IPAddress getIP();

    void resetCredentials();
};

extern WiFiManagerESP wifiManager;

#endif