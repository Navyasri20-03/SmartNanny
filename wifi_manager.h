#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>

class WiFiManagerESP
{
private:

    bool configured;
    bool connected;

    String ssid;
    String password;

public:

    WiFiManagerESP();

    void begin();

    void startSetupMode();

    bool connect();

    bool isConfigured();

    bool isConnected();

    void saveCredentials(String ssid,
                         String password);

    String getSSID();

    IPAddress getIP();

    void resetCredentials();
};

extern WiFiManagerESP wifiManager;

#endif