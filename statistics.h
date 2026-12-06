#ifndef STATISTICS_H
#define STATISTICS_H

#include <Arduino.h>

#define MAX_EVENT_LOGS 20

class StatisticsManager
{
public:

    StatisticsManager();

    void begin();

    void reset();

    //==========================
    // Warning Statistics
    //==========================

    void incrementWarning();

    uint32_t getWarningCount() const;

    //==========================
    // TV Statistics
    //==========================

    void incrementTvOff();

    uint32_t getTvOffCount() const;

    //==========================
    // Protection Time
    //==========================

    void addProtectionTime(
        uint32_t seconds);

    uint32_t getProtectionTime() const;

    //==========================
    // Distance
    //==========================

    void updateDistance(float distance);

    float getMinDistance() const;

    float getMaxDistance() const;

    // Returns last cached valid distance for API use (no sensor read)
    float getLastDistance() const;

    //==========================
    // Event Log
    //==========================

    void addLog(const String &message);

    uint8_t getLogCount() const;

    String getLog(uint8_t index) const;

private:

    uint32_t warningCount;

    uint32_t tvOffCount;

    uint32_t protectionTime;

    float minDistance;

    float maxDistance;

    float lastDistance;  // Last valid cached distance for API

    String logs[MAX_EVENT_LOGS];

    uint8_t logHead;

    uint8_t logSize;

};

extern StatisticsManager statistics;

#endif