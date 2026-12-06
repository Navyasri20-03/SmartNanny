#include "wifi_manager.h"
#include <WiFi.h>
#include <time.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <ESPmDNS.h>
#include "settings.h"

WiFiManagerESP wifiManager;

extern SettingsManager settingsManager;

WiFiManagerESP::WiFiManagerESP()
{
    configured = false;
    connected = false;
}

void WiFiManagerESP::begin()
{
    auto &cfg = settingsManager.get();

    ssid = cfg.wifiSSID;
    password = cfg.wifiPassword;

    configured = ssid.length() > 0;

    if(configured)
    {
        connect();
    }
    else
    {
        startSetupMode();
    }
}

bool WiFiManagerESP::connect()
{
    WiFi.mode(WIFI_STA);

    WiFi.begin(
        ssid.c_str(),
        password.c_str()
    );
    Serial.print("Connecting to Wi-Fi: ");
    Serial.println(ssid);

    unsigned long timeout = millis();

    while(WiFi.status()!=WL_CONNECTED)
    {
        delay(500);

        if(millis()-timeout>15000)
        {
            Serial.println("Wi-Fi connection failed! Starting Setup Mode (Access Point)...");
            startSetupMode();
            return false;
        }
    }

    connected = true;
    Serial.print("Successfully connected to Wi-Fi! IP Address: ");
    Serial.println(WiFi.localIP());

    // Start mDNS so device is reachable as https://smartnanny.local on any network
    if (MDNS.begin("smartnanny")) {
        MDNS.addService("https", "tcp", 443);
        Serial.println("[mDNS] Responder started. Access: https://smartnanny.local");
    } else {
        Serial.println("[mDNS] Error starting mDNS responder!");
    }

    // Fetch Timezone from IP
    HTTPClient http;
    http.begin("http://worldtimeapi.org/api/ip");
    int httpResponseCode = http.GET();
    if (httpResponseCode > 0) {
        String payload = http.getString();
        StaticJsonDocument<512> doc;
        DeserializationError error = deserializeJson(doc, payload);
        if (!error) {
            long raw_offset = doc["raw_offset"]; // Offset in seconds
            SmartNannySettings& settings = settingsManager.get();
            settings.timeZoneOffset = raw_offset / 3600.0;
            settingsManager.save();
            Serial.print("Auto-detected timezone offset: ");
            Serial.println(settings.timeZoneOffset);
        }
    }
    http.end();

    // Initialize NTP
    SmartNannySettings& settings = settingsManager.get();
    long gmtOffset_sec = settings.timeZoneOffset * 3600;
    configTime(gmtOffset_sec, 0, "pool.ntp.org", "time.nist.gov");
    Serial.println("NTP Time Sync requested.");

    return true;
}

void WiFiManagerESP::startSetupMode()
{
    WiFi.mode(WIFI_AP);

    WiFi.softAP(
        "SmartNanny",
        "12345678"
    );

    // Start mDNS in AP mode too — AP clients can use https://smartnanny.local
    if (MDNS.begin("smartnanny")) {
        MDNS.addService("https", "tcp", 443);
        Serial.println("[mDNS] Responder started (AP mode). Access: https://smartnanny.local");
    } else {
        Serial.println("[mDNS] Error starting mDNS responder!");
    }

    connected = false;
}

bool WiFiManagerESP::isConfigured()
{
    return configured;
}

bool WiFiManagerESP::isConnected()
{
    return connected;
}

void WiFiManagerESP::saveCredentials(
        String newSSID,
        String newPassword)
{
    auto &cfg = settingsManager.get();

    cfg.wifiSSID = newSSID;
    cfg.wifiPassword = newPassword;

    settingsManager.save();

    ESP.restart();
}

String WiFiManagerESP::getSSID()
{
    return ssid;
}

IPAddress WiFiManagerESP::getIP()
{
    if(connected)
        return WiFi.localIP();

    return WiFi.softAPIP();
}

void WiFiManagerESP::resetCredentials()
{
    auto &cfg = settingsManager.get();

    cfg.wifiSSID="";
    cfg.wifiPassword="";

    settingsManager.save();

    WiFi.disconnect(true, true);

    ESP.restart();
}