#ifndef APP_H
#define APP_H

#include <Arduino.h>

class Application
{
public:
    void begin();
    void update();

private:
    void updateSensor();
    void updateStateMachine();
    void updateAudio();
    void updateTV();
    void updateWeb();
    void updateStatistics();
};

extern Application app;

//======================================
// Warning Integrity — shared globals
// Accessed by webserver for /api/dashboard
// and /api/warnings/reset
//======================================

extern int  warningCount;       // 0-N: how many warnings fired this session
extern bool tvEnforcedOff;      // true when TV was shut off by integrity system

void buzzerStart();             // Start continuous 3kHz buzzer tone
void buzzerStop();              // Stop buzzer immediately
void resetWarnings();           // Reset counter + flag + stop buzzer

#endif
