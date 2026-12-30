#ifndef IRCONTROL_H
#define IRCONTROL_H

#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>

class IRController
{
private:
    IRsend irsend;

    uint64_t powerCode;
    uint16_t protocol;
    uint16_t bits;
    uint8_t repeatCount;

    void sendXiaomi20(uint32_t code,
                      uint16_t freqKHz,
                      uint16_t repeats);

public:
    IRController(uint8_t pin);

    void begin();

    void setPowerCode(uint64_t code,
                      uint16_t proto,
                      uint16_t bitLength);

    void setRepeatCount(uint8_t repeat);

    uint8_t getRepeatCount();

    bool isConfigured();

    void powerToggle();

    void sendUniversalPowerSequence();

    // Fast TV-only sequence (no projectors, no blocking 2s delays).
    // Use this for child-detection events to keep the MCU responsive.
    void sendTVOffSequence();
};

extern IRController irController;

#endif