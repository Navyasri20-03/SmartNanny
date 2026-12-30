#include "wifi_manager.h"
#include <WiFi.h>
#include <esp_wifi.h>
#include <time.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <ESPmDNS.h>
#include "config.h"
#include "settings.h"

WiFiManagerESP wifiManager;

extern SettingsManager settingsManager;

WiFiManagerESP::WiFiManagerESP()
{
    configured = false;
    connected = false;
    apMode = false;
    connecting = false;
    connectStartMs = 0;
    lastReconnectAttemptMs = 0;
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
    connected = false;
    connecting = true;
    apMode = false;

    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
    WiFi.setAutoReconnect(true);

    WiFi.begin(
        ssid.c_str(),
        password.length() > 0 ? password.c_str() : nullptr
    );
    Serial.print("Connecting to Wi-Fi: ");
    Serial.println(ssid);

    unsigned long timeout = millis();

    while(WiFi.status()!=WL_CONNECTED)
    {
        delay(250);

        unsigned long elapsed = millis() - timeout;
        if(elapsed >= WIFI_TIMEOUT || (elapsed >= 6000 && WiFi.status() == WL_NO_SSID_AVAIL))
        {
            Serial.println("Saved Wi-Fi not found within 5-10s! Starting Setup Mode (Access Point)...");
            connecting = false;
            startSetupMode();
            return false;
        }
    }

    connecting = false;
    connected = true;
    onConnectedSuccess(true);
    return true;
}

void WiFiManagerESP::onConnectedSuccess(bool fetchTimezone)
{
    // Ensure SoftAP is completely disabled once connected to Wi-Fi
    if (apMode || (WiFi.getMode() & WIFI_MODE_AP) != 0)
    {
        WiFi.softAPdisconnect(true);
        WiFi.mode(WIFI_STA);
    }
    apMode = false;
    WiFi.setAutoReconnect(true);

    Serial.print("Successfully connected to Wi-Fi! IP Address: ");
    Serial.println(WiFi.localIP());

    // Start mDNS so device is reachable as https://smartnanny.local on any network
    MDNS.end();
    if (MDNS.begin("smartnanny")) {
        MDNS.addService("https", "tcp", 443);
        Serial.println("[mDNS] Responder started. Access: https://smartnanny.local");
    } else {
        Serial.println("[mDNS] Error starting mDNS responder!");
    }

    if (fetchTimezone) {
        // Fetch Timezone from IP
        HTTPClient http;
        http.begin("http://worldtimeapi.org/api/ip");
        http.setConnectTimeout(3000);
        http.setTimeout(3000);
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
    }

    // Initialize NTP
    SmartNannySettings& settings = settingsManager.get();
    long gmtOffset_sec = settings.timeZoneOffset * 3600;
    configTime(gmtOffset_sec, 0, "pool.ntp.org", "time.nist.gov");
    Serial.println("NTP Time Sync requested.");
}

void WiFiManagerESP::loop()
{
    wl_status_t st = WiFi.status();

    // 1. Active reconnection attempt (after sudden drop or idle AP retry)
    if (connecting)
    {
        if (st == WL_CONNECTED)
        {
            connecting = false;
            connected = true;
            onConnectedSuccess(false);
            return;
        }

        unsigned long elapsed = millis() - connectStartMs;
        if (elapsed >= WIFI_TIMEOUT || (elapsed >= 6000 && st == WL_NO_SSID_AVAIL))
        {
            Serial.println("[WiFi] Saved Wi-Fi not found within 5-10s — falling back to AP mode...");
            connecting = false;
            startSetupMode();
        }
        return;
    }

    // 2. Connected in STA mode — detect sudden Wi-Fi loss in the middle
    if (connected)
    {
        if (st != WL_CONNECTED)
        {
            Serial.println("[WiFi] Connection lost! Waiting 5-8s before AP fallback...");
            connected = false;
            connecting = true;
            connectStartMs = millis();
        }
        return;
    }

    // 3. In AP fallback mode with saved credentials & no active AP clients:
    // Retry periodically in case the home router comes back online.
    if (apMode && configured && WiFi.softAPgetStationNum() == 0)
    {
        if (millis() - lastReconnectAttemptMs >= 25000)
        {
            lastReconnectAttemptMs = millis();
            Serial.println("[WiFi] Checking if saved Wi-Fi is back...");
            WiFi.mode(WIFI_AP_STA);
            WiFi.setAutoReconnect(false);
            connecting = true;
            connectStartMs = millis();
            WiFi.begin(
                ssid.c_str(),
                password.length() > 0 ? password.c_str() : nullptr
            );
        }
    }
}

void WiFiManagerESP::startSetupMode()
{
    bool wasApMode = apMode;

    if((WiFi.getMode() & WIFI_MODE_STA) != 0)
    {
        WiFi.setAutoReconnect(false);
        WiFi.disconnect(false, false);
    }

    WiFi.mode(WIFI_AP);
    WiFi.setSleep(false);

    bool apOk = WiFi.softAP(
        "SmartNanny",
        "12345678"
    );

    if (!apOk) {
        Serial.println("[WiFi] ERROR: Failed to start SoftAP!");
    }

    if (!wasApMode) {
        // Start mDNS in AP mode too — AP clients can use https://smartnanny.local
        MDNS.end();
        if (MDNS.begin("smartnanny")) {
            MDNS.addService("https", "tcp", 443);
            Serial.println("[mDNS] Responder started (AP mode). Access: https://smartnanny.local");
        } else {
            Serial.println("[mDNS] Error starting mDNS responder!");
        }
    }

    connected = false;
    apMode = true;
    connecting = false;
    lastReconnectAttemptMs = millis();

    Serial.print("[WiFi] AP Mode active. SSID: SmartNanny | IP: ");
    Serial.println(WiFi.softAPIP());
}

bool WiFiManagerESP::isConfigured()
{
    return configured;
}

bool WiFiManagerESP::isConnected()
{
    return connected;
}

bool WiFiManagerESP::isAPMode()
{
    return apMode;
}

bool WiFiManagerESP::isConnecting()
{
    return connecting;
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