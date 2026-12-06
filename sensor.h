#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>

class DistanceSensor
{
private:
    uint8_t trigPin;
    uint8_t echoPin;

    float lastValidDistance;  // Cached last valid reading for stable API responses

public:
    DistanceSensor(uint8_t trig, uint8_t echo);

    void begin();

    // Single raw reading (may return -1 on timeout)
    float getDistance();

    // Median of 3 readings — use this for state machine & display
    float getAverageDistance();

    // Returns the last cached valid distance (non-blocking, for API use)
    float getLastValidDistance() const;

    bool isObjectDetected(float limit);

    bool isValidDistance(float distance);
};

extern DistanceSensor distanceSensor;

#endif