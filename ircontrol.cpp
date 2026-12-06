#include "ircontrol.h"

#include "config.h"

IRController irController(IR_LED_PIN);

IRController::IRController(uint8_t pin)
    : irsend(pin)
{
    powerCode   = 0;
    protocol    = 0;
    bits        = 32;
    repeatCount = 5; // Increased from 3 → 5 for more reliable TV response
}

void IRController::begin()
{
    irsend.begin();
    Serial.print("[IR] Controller ready on GPIO pin ");
    Serial.println(IR_LED_PIN);
}

void IRController::setPowerCode(uint64_t code,
                                uint16_t proto,
                                uint16_t bitLength)
{
    powerCode = code;
    protocol  = proto;
    bits      = bitLength;

    Serial.print("[IR] Power code set: 0x");
    Serial.print((uint32_t)code, HEX);
    Serial.print(" | Protocol: ");
    Serial.print(proto);
    Serial.print(" | Bits: ");
    Serial.println(bitLength);
}

void IRController::setRepeatCount(uint8_t repeat)
{
    repeatCount = repeat;
}

uint8_t IRController::getRepeatCount()
{
    return repeatCount;
}

bool IRController::isConfigured()
{
    return powerCode != 0;
}

void IRController::powerToggle()
{
    Serial.println("[IR] powerToggle() called");

    if (!isConfigured())
    {
        Serial.println("[IR] No specific code set — using Universal TV-B-Gone sequence");
        sendUniversalPowerSequence();
        return;
    }

    Serial.print("[IR] Sending specific code 0x");
    Serial.print((uint32_t)powerCode, HEX);
    Serial.print(" x");
    Serial.print(repeatCount);
    Serial.println(" times");

    for (uint8_t i = 0; i < repeatCount; i++)
    {
        irsend.sendNEC(powerCode, 32);

        delay(110); // Standard inter-frame gap for IR
    }

    Serial.println("[IR] Send complete.");
}

// ==================================================================
// IR Code table
// protocol: 1=NEC, 2=Sony SIRC, 3=Samsung, 4=LG, 5=Panasonic
// isProjector: true → two-step confirm sequence is sent (2 s gap)
// Verified against IRremoteESP8266 + LIRC community databases
// ==================================================================
const uint32_t universalCodes[] = {
    0xFE0110EF, // Xiaomi TV 1
    0xFD0210EF, // Xiaomi TV 2
    0xFE01CC33, // Xiaomi/Realme (FE01)
    0x8686CC33, // Xiaomi/Realme (8686)
};

// ------------------------------------------------------------------
// Universal TV + Projector power sequence
//
// TV      --> sent repeatCount times with 80 ms gap between frames.
// Projector --> sent 3 times, then a 2000 ms cooling-lock delay,
//              then sent 3 more times to confirm shutdown
//              (most projectors require a second press to confirm OFF)
// ------------------------------------------------------------------
void IRController::sendUniversalPowerSequence()
{
    int numCodes = sizeof(universalCodes) / sizeof(universalCodes[0]);

    Serial.print("[IR] Universal sequence: ");
    Serial.print(numCodes);
    Serial.println(" entries");

    for (int i = 0; i < numCodes; i++)
    {
        uint32_t code = universalCodes[i];

        Serial.print("[IR] > 0x");
        Serial.println(code, HEX);

        for (uint8_t r = 0; r < repeatCount; r++)
        {
            irsend.sendNEC(code, 32);
            delay(80);
        }

        delay(120); // gap before next TV code
    }

    Serial.println("[IR] Universal sequence complete.");
}

// ------------------------------------------------------------------
// Fast TV-only OFF sequence — no projectors, no blocking delays.
// Used by the child-detection path to keep the device responsive.
// Sends each TV brand code 3 times with minimal gaps (~3s total).
// ------------------------------------------------------------------
void IRController::sendTVOffSequence()
{
    int numCodes = sizeof(universalCodes) / sizeof(universalCodes[0]);

    Serial.println("[IR] Fast TV-off sequence started.");

    for (int i = 0; i < numCodes; i++)
    {
        uint32_t code = universalCodes[i];

        Serial.print("[IR] >> 0x");
        Serial.println(code, HEX);

        for (uint8_t r = 0; r < 3; r++)
        {
            irsend.sendNEC(code, 32);
            delay(80);
        }

        delay(50); // Short gap between brands — keeps total time ~3s
    }

    Serial.println("[IR] Fast TV-off sequence complete.");
}
