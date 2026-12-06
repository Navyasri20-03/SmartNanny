#ifndef TVCONTROL_H
#define TVCONTROL_H

#include <Arduino.h>
#include "settings.h"

class TVController
{
public:

    TVController();

    void begin();

    void loop();

    bool turnOn(bool manual = false);

    bool turnOff(bool manual = false);

    bool togglePower();

    bool isTvOn() const;

    void setTvState(bool state);

    void setMode(TVControlMode mode);

    TVControlMode getMode() const;

    void setAutoTvOn(bool enable);

    bool getAutoTvOn() const;

    void setSleepTimer(uint32_t minutes);

    uint32_t getSleepTimerRemaining() const;

private:

    bool sendIRPower();

    bool sendWiFiPowerOn();
    
    bool sendWiFiPowerOff();

    bool tvState;

    bool autoTvOn;

    TVControlMode controlMode;

    bool sleepTimerActive;

    unsigned long sleepTimerEnd;

};

extern TVController tvController;

#endif