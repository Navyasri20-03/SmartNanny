#include "sensor.h"
#include "config.h"

DistanceSensor distanceSensor(TRIG_PIN, ECHO_PIN);

DistanceSensor::DistanceSensor(uint8_t trig, uint8_t echo)
{
    trigPin = trig;
    echoPin = echo;
    lastValidDistance = 0.0f;
}

void DistanceSensor::begin()
{
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    digitalWrite(trigPin, LOW);
}

//============================================================
// Single raw reading — may return -1 on timeout/no echo
//============================================================

float DistanceSensor::getDistance()
{
    // Ensure TRIG is clean
    digitalWrite(trigPin, LOW);
    delayMicroseconds(4);

    // Send 10us pulse
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Timeout: 30000us → max ~514 cm (well within HC-SR04 range)
    long duration = pulseIn(echoPin, HIGH, 30000);

    if (duration == 0)
        return -1.0f;

    // Speed of sound: 0.0343 cm/us, /2 for round trip
    float distance = (float)duration * 0.0343f / 2.0f;

    return distance;
}

//============================================================
// Median of 3 readings — stable, accurate measurement
//============================================================

float DistanceSensor::getAverageDistance()
{
    float readings[3];
    int validCount = 0;

    for (int i = 0; i < 3; i++)
    {
        float d = getDistance();
        if (isValidDistance(d))
        {
            readings[validCount++] = d;
        }
        delay(60); // HC-SR04 needs min 60ms between pings to avoid echo crosstalk
    }

    if (validCount == 0)
        return lastValidDistance; // Return cached if all reads fail

    if (validCount == 1)
    {
        lastValidDistance = readings[0];
        return readings[0];
    }

    // Sort ascending (simple insertion sort for 3 elements)
    for (int i = 1; i < validCount; i++)
    {
        float key = readings[i];
        int j = i - 1;
        while (j >= 0 && readings[j] > key)
        {
            readings[j + 1] = readings[j];
            j--;
        }
        readings[j + 1] = key;
    }

    // Return median
    float median = readings[validCount / 2];
    lastValidDistance = median;
    return median;
}

//============================================================
// Returns last cached valid distance — safe for API use
//============================================================

float DistanceSensor::getLastValidDistance() const
{
    return lastValidDistance;
}

//============================================================
// Detect object within limit
//============================================================

bool DistanceSensor::isObjectDetected(float limit)
{
    float distance = getAverageDistance();

    if (distance <= 0)
        return false;

    return (distance <= limit);
}

//============================================================
// Validate reading (HC-SR04 reliable range: 2–400 cm)
//============================================================

bool DistanceSensor::isValidDistance(float distance)
{
    return (distance > 2.0f && distance < 400.0f);
}