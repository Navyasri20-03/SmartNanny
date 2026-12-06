#ifndef STATE_H
#define STATE_H

#include <Arduino.h>

enum SmartState
{
    STATE_SAFE = 0,

    STATE_CHILD_DETECTED,

    STATE_PLAY_WARNING,

    STATE_COUNTDOWN,

    STATE_TV_OFF,

    STATE_WAIT_UNTIL_SAFE
};

class StateManager
{
private:
    SmartState currentState;
    unsigned long stateStartTime;

public:
    StateManager();

    void begin();

    SmartState getState();

    void setState(SmartState newState);

    bool isState(SmartState state);

    unsigned long getStateTime();

    // Resets the current state's start timer without changing state.
    // Use when you need to restart the in-state countdown.
    void forceResetTimer();

    const char* getStateName();
};

extern StateManager stateManager;

#endif