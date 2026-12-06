#include "statistics.h"
#include <time.h>

StatisticsManager statistics;

//==========================================
// Constructor
//==========================================

StatisticsManager::StatisticsManager()
{
    reset();
}

//==========================================
// Begin
//==========================================

void StatisticsManager::begin()
{
    addLog("System started.");
}

//==========================================
// Reset
//==========================================

void StatisticsManager::reset()
{
    warningCount  = 0;
    tvOffCount    = 0;
    protectionTime = 0;
    minDistance   = 99999.0f;
    maxDistance   = 0.0f;
    lastDistance  = 0.0f;

    logHead = 0;
    logSize = 0;

    for (int i = 0; i < MAX_EVENT_LOGS; i++)
    {
        logs[i] = "";
    }
}

//==========================================
// Warning Counter
//==========================================

void StatisticsManager::incrementWarning()
{
    warningCount++;
}

uint32_t StatisticsManager::getWarningCount() const
{
    return warningCount;
}

//==========================================
// TV Counter
//==========================================

void StatisticsManager::incrementTvOff()
{
    tvOffCount++;
}

uint32_t StatisticsManager::getTvOffCount() const
{
    return tvOffCount;
}

//==========================================
// Protection Time
//==========================================

void StatisticsManager::addProtectionTime(uint32_t seconds)
{
    protectionTime += seconds;
}

uint32_t StatisticsManager::getProtectionTime() const
{
    return protectionTime;
}

//==========================================
// Distance Statistics
//==========================================

void StatisticsManager::updateDistance(float distance)
{
    if (distance <= 2.0f)
        return;

    lastDistance = distance;  // Cache for API use

    if (distance < minDistance)
        minDistance = distance;

    if (distance > maxDistance)
        maxDistance = distance;
}

float StatisticsManager::getMinDistance() const
{
    if (minDistance == 99999.0f)
        return 0.0f;

    return minDistance;
}

float StatisticsManager::getMaxDistance() const
{
    return maxDistance;
}

float StatisticsManager::getLastDistance() const
{
    return lastDistance;
}

//==========================================
// Event Log
//==========================================

void StatisticsManager::addLog(const String &message)
{
    String finalMsg = message;

    struct tm timeinfo;
    if (getLocalTime(&timeinfo, 10))
    {
        char timeStr[12];
        sprintf(timeStr, "%02d:%02d:%02d ", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
        finalMsg = String(timeStr) + message;
    }

    logs[logHead] = finalMsg;

    logHead++;

    if (logHead >= MAX_EVENT_LOGS)
        logHead = 0;

    if (logSize < MAX_EVENT_LOGS)
        logSize++;
}

uint8_t StatisticsManager::getLogCount() const
{
    return logSize;
}

String StatisticsManager::getLog(uint8_t index) const
{
    if (index >= logSize)
        return "";

    uint8_t oldest = (logHead + MAX_EVENT_LOGS - logSize) % MAX_EVENT_LOGS;
    uint8_t actual = (oldest + index) % MAX_EVENT_LOGS;

    return logs[actual];
}