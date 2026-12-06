#include "settings.h"

SettingsManager settingsManager;

bool SettingsManager::begin()
{
    bool res = preferences.begin("SmartNanny", false);
    load();
    return res;
}

void SettingsManager::load()
{
    settings.distanceLimit =
        preferences.getUShort("distance", 30);

    settings.warningTime =
        preferences.getUShort("warning", 10);

    settings.volume =
        preferences.getUChar("volume", 20);

    settings.controlMode =
        (TVControlMode)preferences.getUChar("mode", HYBRID);

    settings.autoTVOn =
        preferences.getBool("autoTVOn", true);

    settings.irRepeat =
        preferences.getUChar("irRepeat", 3);

    settings.wifiSSID =
        preferences.getString("ssid", "");

    settings.wifiPassword =
        preferences.getString("password", "");

    settings.deviceName =
        preferences.getString("device", "Smart Nanny");

    settings.tvMacAddress =
        preferences.getString("tvMac", "");

    settings.haWebhook =
        preferences.getString("haWebhook", "");

    settings.bedtimeEnabled =
        preferences.getBool("bedtimeEnabled", false);

    settings.bedtimeOffHour =
        preferences.getUChar("bedtimeOffHour", 21); // default 9 PM

    settings.bedtimeOffMinute =
        preferences.getUChar("bedtimeOffMinute", 0);

    settings.bedtimeOnHour =
        preferences.getUChar("bedtimeOnHour", 7); // default 7 AM

    settings.bedtimeOnMinute =
        preferences.getUChar("bedtimeOnMinute", 0);

    settings.timeZoneOffset =
        preferences.getFloat("timeZoneOffset", 5.5); // default IST
}

void SettingsManager::save()
{
    preferences.putUShort("distance", settings.distanceLimit);

    preferences.putUShort("warning", settings.warningTime);

    preferences.putUChar("volume", settings.volume);

    preferences.putUChar("mode", settings.controlMode);

    preferences.putBool("autoTVOn", settings.autoTVOn);

    preferences.putUChar("irRepeat", settings.irRepeat);

    preferences.putString("ssid", settings.wifiSSID);

    preferences.putString("password", settings.wifiPassword);

    preferences.putString("device", settings.deviceName);

    preferences.putString("tvMac", settings.tvMacAddress);

    preferences.putString("haWebhook", settings.haWebhook);

    preferences.putBool("bedtimeEnabled", settings.bedtimeEnabled);
    preferences.putUChar("bedtimeOffHour", settings.bedtimeOffHour);
    preferences.putUChar("bedtimeOffMinute", settings.bedtimeOffMinute);
    preferences.putUChar("bedtimeOnHour", settings.bedtimeOnHour);
    preferences.putUChar("bedtimeOnMinute", settings.bedtimeOnMinute);
    preferences.putFloat("timeZoneOffset", settings.timeZoneOffset);
}

void SettingsManager::reset()
{
    settings.distanceLimit = 30;
    settings.warningTime = 10;
    settings.volume = 20;

    settings.controlMode = HYBRID;

    settings.autoTVOn = true;

    settings.irRepeat = 3;

    settings.wifiSSID = "";

    settings.wifiPassword = "";

    settings.deviceName = "Smart Nanny";

    settings.tvMacAddress = "";

    settings.haWebhook = "";

    settings.bedtimeEnabled = false;
    settings.bedtimeOffHour = 21;
    settings.bedtimeOffMinute = 0;
    settings.bedtimeOnHour = 7;
    settings.bedtimeOnMinute = 0;
    settings.timeZoneOffset = 5.5;

    save();
}

SmartNannySettings &SettingsManager::get()
{
    return settings;
}

void SettingsManager::setDistanceLimit(uint16_t value)
{
    settings.distanceLimit = value;
}

void SettingsManager::setWarningTime(uint16_t value)
{
    settings.warningTime = value;
}

void SettingsManager::setVolume(uint8_t value)
{
    if(value > 30)
        value = 30;

    settings.volume = value;
}

void SettingsManager::setControlMode(TVControlMode mode)
{
    settings.controlMode = mode;
}

void SettingsManager::setAutoTVOn(bool enabled)
{
    settings.autoTVOn = enabled;
}

void SettingsManager::setIRRepeat(uint8_t repeat)
{
    settings.irRepeat = repeat;
}

void SettingsManager::setWiFi(String ssid, String password)
{
    settings.wifiSSID = ssid;
    settings.wifiPassword = password;
}

void SettingsManager::setDeviceName(String name)
{
    settings.deviceName = name;
}

void SettingsManager::setTvMacAddress(String mac)
{
    settings.tvMacAddress = mac;
}

void SettingsManager::setHaWebhook(String webhook)
{
    settings.haWebhook = webhook;
}