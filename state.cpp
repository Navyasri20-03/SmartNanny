#include "state.h"

StateManager stateManager;

StateManager::StateManager()
{
    currentState = STATE_SAFE;
    stateStartTime = 0;
}

void StateManager::begin()
{
    currentState = STATE_SAFE;
    stateStartTime = millis();
}

SmartState StateManager::getState()
{
    return currentState;
}

void StateManager::setState(SmartState newState)
{
    if(currentState == newState)
        return;

    currentState = newState;
    stateStartTime = millis();
}

bool StateManager::isState(SmartState state)
{
    return currentState == state;
}

unsigned long StateManager::getStateTime()
{
    return millis() - stateStartTime;
}

void StateManager::forceResetTimer()
{
    stateStartTime = millis();
}

const char* StateManager::getStateName()
{
    switch(currentState)
    {
        case STATE_SAFE:
            return "SAFE";

        case STATE_CHILD_DETECTED:
            return "CHILD_DETECTED";

        case STATE_PLAY_WARNING:
            return "PLAY_WARNING";

        case STATE_COUNTDOWN:
            return "COUNTDOWN";

        case STATE_TV_OFF:
            return "TV_OFF";

        case STATE_WAIT_UNTIL_SAFE:
            return "WAIT_UNTIL_SAFE";

        default:
            return "UNKNOWN";
    }
}