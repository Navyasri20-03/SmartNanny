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

    uint16_t repeats = (repeatCount > 0) ? repeatCount : 1;

    if (protocol == 6)
    {
        Serial.print("[IR] Sending Xiaomi 20-bit code 0x");
        Serial.print((uint32_t)powerCode, HEX);
        Serial.print(" x");
        Serial.print(repeats);
        Serial.println(" times");
        sendXiaomi20((uint32_t)powerCode, 36, repeats);
    }
    else
    {
        Serial.print("[IR] Sending specific code 0x");
        Serial.print((uint32_t)powerCode, HEX);
        Serial.print(" x");
        Serial.print(repeats);
        Serial.println(" times");

        for (uint16_t i = 0; i < repeats; i++)
        {
            irsend.sendNEC(powerCode, bits);

            delay(110); // Standard inter-frame gap for IR
        }
    }

    Serial.println("[IR] Send complete.");
}

// ==================================================================
// Xiaomi 20-bit IR protocol (RC-MM variant, verified working)
// protocol: 1=NEC, 2=Sony SIRC, 3=Samsung, 4=LG, 5=Panasonic, 6=Xiaomi 20-bit
// IRP: {36k,290,msb}<2,-2|2,-3|2,-4|2,-5>(1000u,-2,D:8,F:8,C:4,2,^30m)*
// D=0x3C, F=0xCC, C=(0x3^0xC^0xC^0xC)=0xF => 0x3CCCF
// ==================================================================
static const uint32_t XIAOMI_POWER_CODE = 0x3CCCF;
static const uint16_t XIAOMI_FREQ_KHZ   = 36;

void IRController::sendXiaomi20(uint32_t code,
                                uint16_t freqKHz,
                                uint16_t repeats)
{
    uint16_t raw[23];
    uint16_t idx = 0;

    raw[idx++] = 1000; // Header mark (1000 us)
    raw[idx++] = 580;  // Header space (2 * 290 us)

    for (int shift = 18; shift >= 0; shift -= 2)
    {
        uint8_t pair = (code >> shift) & 0x03;
        raw[idx++] = 580;                          // Mark: 2 * 290 us
        raw[idx++] = (uint16_t)((2 + pair) * 290); // Space: 00=580, 01=870, 10=1160, 11=1450
    }

    raw[idx++] = 580; // Footer mark (2 * 290 us)

    for (uint16_t r = 0; r < repeats; r++)
    {
        irsend.sendRaw(raw, idx, freqKHz);
        if (r + 1 < repeats)
        {
            delay(11); // ~19 ms active + 11 ms gap = ~30 ms period (^30m)
        }
    }
}

// ------------------------------------------------------------------
// Universal power sequence — sends verified Xiaomi 20-bit 0x3CCCF at 36 kHz.
// Sending a single carrier avoids double-toggling the TV back ON.
// ------------------------------------------------------------------
void IRController::sendUniversalPowerSequence()
{
    uint16_t repeats = (repeatCount > 0) ? repeatCount : 1;

    Serial.print("[IR] Xiaomi 20-bit power sequence: 0x");
    Serial.print(XIAOMI_POWER_CODE, HEX);
    Serial.print(" @ ");
    Serial.print(XIAOMI_FREQ_KHZ);
    Serial.print(" kHz x");
    Serial.println(repeats);

    sendXiaomi20(XIAOMI_POWER_CODE, XIAOMI_FREQ_KHZ, repeats);

    Serial.println("[IR] Universal sequence complete.");
}

// ------------------------------------------------------------------
// Fast TV-only OFF sequence used by the child-detection path.
// Sends verified Xiaomi 20-bit 0x3CCCF at 36 kHz (~150 ms for 5 repeats).
// ------------------------------------------------------------------
void IRController::sendTVOffSequence()
{
    uint16_t repeats = (repeatCount > 0) ? repeatCount : 1;

    Serial.print("[IR] Fast TV-off (Xiaomi 20-bit): 0x");
    Serial.print(XIAOMI_POWER_CODE, HEX);
    Serial.print(" @ ");
    Serial.print(XIAOMI_FREQ_KHZ);
    Serial.print(" kHz x");
    Serial.println(repeats);

    sendXiaomi20(XIAOMI_POWER_CODE, XIAOMI_FREQ_KHZ, repeats);

    Serial.println("[IR] Fast TV-off sequence complete.");
}
