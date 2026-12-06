#ifndef SETTINGS_H
#define SETTINGS_H

#include <Arduino.h>
#include <Preferences.h>

enum TVControlMode
{
    IR_ONLY = 0,
    WIFI_ONLY = 1,
    HYBRID = 2
};

struct SmartNannySettings
{
    // Detection
    uint16_t distanceLimit;
    uint16_t warningTime;

    // Audio
    uint8_t volume;

    // TV
    TVControlMode controlMode;
    bool autoTVOn;
    uint8_t irRepeat;
    String tvMacAddress;
    String haWebhook;

    // Bedtime
    bool bedtimeEnabled;
    uint8_t bedtimeOffHour;
    uint8_t bedtimeOffMinute;
    uint8_t bedtimeOnHour;
    uint8_t bedtimeOnMinute;
    float timeZoneOffset;

    // Wi-Fi
    String wifiSSID;
    String wifiPassword;

    // Project
    String deviceName;
};

class SettingsManager
{
private:
    Preferences preferences;
    SmartNannySettings settings;

public:
    bool begin();

    void load();

    void save();

    void reset();

    SmartNannySettings &get();

    void setDistanceLimit(uint16_t value);

    void setWarningTime(uint16_t value);

    void setVolume(uint8_t value);

    void setControlMode(TVControlMode mode);

    void setAutoTVOn(bool enabled);

    void setIRRepeat(uint8_t repeat);

    void setTvMacAddress(String mac);

    void setHaWebhook(String webhook);

    void setWiFi(String ssid, String password);

    void setDeviceName(String name);
};

extern SettingsManager settingsManager;

#endif