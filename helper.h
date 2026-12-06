#ifndef HELPER_H
#define HELPER_H

#include <Arduino.h>
#include <WiFi.h>

namespace Helper
{

//==================================================
// Clamp
//==================================================

template<typename T>
T clamp(T value, T minimum, T maximum)
{
    if(value < minimum)
        return minimum;

    if(value > maximum)
        return maximum;

    return value;
}

//==================================================
// Distance Validation
//==================================================

inline bool isValidDistance(float distance)
{
    return distance > 0.0f &&
           distance < 500.0f;
}

//==================================================
// Milliseconds → Seconds
//==================================================

inline uint32_t seconds()
{
    return millis() / 1000;
}

//==================================================
// HH:MM:SS
//==================================================

inline String formatTime(uint32_t seconds)
{
    uint32_t hours = seconds / 3600;

    uint32_t minutes =
        (seconds % 3600) / 60;

    uint32_t secs =
        seconds % 60;

    char buffer[16];

    sprintf(
        buffer,
        "%02lu:%02lu:%02lu",
        hours,
        minutes,
        secs);

    return String(buffer);
}

//==================================================
// RSSI Quality
//==================================================

inline String wifiQuality(int rssi)
{
    if(rssi >= -50)
        return "Excellent";

    if(rssi >= -60)
        return "Good";

    if(rssi >= -70)
        return "Fair";

    if(rssi >= -80)
        return "Weak";

    return "Poor";
}

//==================================================
// IP Address
//==================================================

inline String ipAddress()
{
    return WiFi.localIP().toString();
}

//==================================================
// Boolean String
//==================================================

inline String boolString(bool value)
{
    return value ? "ON" : "OFF";
}

//==================================================
// State Color
//==================================================

inline String stateColor(String state)
{
    if(state == "SAFE")
        return "#22c55e";

    if(state == "WARNING")
        return "#f59e0b";

    if(state == "DANGER")
        return "#ef4444";

    return "#64748b";
}

//==================================================
// Percentage
//==================================================

inline uint8_t percentage(
    float value,
    float maximum)
{
    if(maximum <= 0)
        return 0;

    return constrain(
        (value / maximum) * 100.0f,
        0,
        100);
}

//==================================================
// Signal Bars
//==================================================

inline uint8_t wifiBars(int rssi)
{
    if(rssi >= -55)
        return 4;

    if(rssi >= -67)
        return 3;

    if(rssi >= -75)
        return 2;

    if(rssi >= -85)
        return 1;

    return 0;
}

//==================================================
// Uptime
//==================================================

inline String uptime()
{
    return formatTime(
        millis()/1000);
}

//==================================================
// Safe Delay
//==================================================

inline void safeDelay(
    uint32_t ms)
{
    uint32_t start = millis();

    while(millis()-start < ms)
    {
        delay(1);
    }
}

}

#endifs