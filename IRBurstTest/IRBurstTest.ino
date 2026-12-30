#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>

#define IR_LED_PIN   4
#define BURST_COUNT  5

// Only code used: 0x3CCCF (20-bit: D=0x3C, F=0xCC, C=0xF)
// Checksum check: 0x3 ^ 0xC ^ 0xC ^ 0xC = 0xF (matches Xiaomi 20-bit IR)
const uint32_t TEST_CODE = 0x3CCCF;

IRsend irsend(IR_LED_PIN);

// Xiaomi 20-bit IR (RC-MM variant):
// IRP: {36k,290,msb}<2,-2|2,-3|2,-4|2,-5>(1000u,-2,D:8,F:8,C:4,2,^30m)*
void sendXiaomiIR(uint32_t code, uint16_t freqKHz, uint16_t repeats)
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
        delay(11); // ~19 ms active + 11 ms gap = ~30 ms period (^30m)
    }
}

void setup()
{
    Serial.begin(115200);
    delay(500);

    irsend.begin();

    Serial.println("=== Universal IR Test (ONLY 0x3CCCF) ===");
    Serial.print("GPIO: ");
    Serial.println(IR_LED_PIN);
    Serial.print("Code: 0x");
    Serial.println(TEST_CODE, HEX);
}

void loop()
{
    Serial.println("\n[1/7] Xiaomi 20-bit (36 kHz, uint16_t raw)");
    sendXiaomiIR(TEST_CODE, 36, BURST_COUNT);
    delay(3000);

    Serial.println("[2/7] Xiaomi 20-bit (38 kHz, uint16_t raw)");
    sendXiaomiIR(TEST_CODE, 38, BURST_COUNT);
    delay(3000);

    Serial.println("[3/7] Philips RC-MM 20-bit (36 kHz)");
    irsend.sendRCMM(TEST_CODE, (uint16_t)20, (uint16_t)(BURST_COUNT - 1));
    delay(3000);

    Serial.println("[4/7] Sony SIRC 20-bit (40 kHz)");
    irsend.sendSony(TEST_CODE, (uint16_t)20);
    delay(3000);

    Serial.println("[5/7] Sony38 20-bit (38 kHz)");
    irsend.sendSony38(TEST_CODE, (uint16_t)20);
    delay(3000);

    Serial.println("[6/7] NEC 20-bit (38 kHz)");
    for (int i = 0; i < BURST_COUNT; i++)
    {
        irsend.sendNEC(TEST_CODE, (uint16_t)20);
        delay(80);
    }
    delay(3000);

    Serial.println("[7/7] NEC 32-bit (38 kHz)");
    for (int i = 0; i < BURST_COUNT; i++)
    {
        irsend.sendNEC(TEST_CODE, (uint16_t)32);
        delay(80);
    }
    delay(3000);
}
