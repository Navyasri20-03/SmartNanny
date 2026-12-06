#include "tvcontrol.h"

#include "ircontrol.h"
#include "wifi_manager.h"
#include <WiFiUdp.h>
#include <HTTPClient.h>

TVController tvController;

//==========================================
// Constructor
//==========================================

TVController::TVController()
{
    tvState = true;

    autoTvOn = true;

    controlMode = HYBRID;

    sleepTimerActive = false;
    sleepTimerEnd = 0;
}

//==========================================
// Begin
//==========================================

void TVController::begin()
{

}

//==========================================
// Loop
//==========================================

void TVController::loop()
{
    if (sleepTimerActive && millis() >= sleepTimerEnd)
    {
        Serial.println("[TV] Sleep Timer Expired! Turning off TV...");
        turnOff();
        sleepTimerActive = false;
    }
}

//==========================================
// Set Mode
//==========================================

void TVController::setMode(
    TVControlMode mode)
{
    controlMode = mode;
}

//==========================================
// Get Mode
//==========================================

TVControlMode TVController::getMode() const
{
    return controlMode;
}

//==========================================
// Auto TV
//==========================================

void TVController::setAutoTvOn(bool enable)
{
    autoTvOn = enable;
}

bool TVController::getAutoTvOn() const
{
    return autoTvOn;
}

//==========================================
// Sleep Timer
//==========================================

void TVController::setSleepTimer(uint32_t minutes)
{
    if (minutes > 0)
    {
        sleepTimerActive = true;
        sleepTimerEnd = millis() + (minutes * 60000UL);
        Serial.print("[TV] Sleep Timer set for ");
        Serial.print(minutes);
        Serial.println(" minutes");
    }
    else
    {
        sleepTimerActive = false;
        Serial.println("[TV] Sleep Timer cancelled");
    }
}

uint32_t TVController::getSleepTimerRemaining() const
{
    if (!sleepTimerActive)
        return 0;

    unsigned long current = millis();
    if (current >= sleepTimerEnd)
        return 0;

    return (sleepTimerEnd - current) / 60000UL + 1; // Round up to nearest minute
}

//==========================================
// TV State
//==========================================

bool TVController::isTvOn() const
{
    return tvState;
}

void TVController::setTvState(bool state)
{
    tvState = state;
}

//==========================================
// Turn TV ON
//==========================================

bool TVController::turnOn(bool manual)
{
    if(!manual && !autoTvOn)
        return false;

    switch(controlMode)
    {
        case IR_ONLY:

            if(sendIRPower())
            {
                tvState = true;
                return true;
            }

            break;

        case WIFI_ONLY:

            if(sendWiFiPowerOn())
            {
                tvState = true;
                return true;
            }

            break;

        case HYBRID:

            if(sendIRPower())
            {
                sendWiFiPowerOn();

                tvState = true;

                return true;
            }

            break;
    }

    return false;
}

//==========================================
// Turn TV OFF
//==========================================

bool TVController::turnOff(bool manual)
{
    switch(controlMode)
    {
        case IR_ONLY:

            if(sendIRPower())
            {
                tvState = false;
                return true;
            }

            break;

        case WIFI_ONLY:

            if(sendWiFiPowerOff())
            {
                tvState = false;
                return true;
            }

            break;

        case HYBRID:

            if(sendIRPower())
            {
                sendWiFiPowerOff();

                tvState = false;

                return true;
            }

            break;
    }

    return false;
}

//==========================================
// Toggle TV Power
//==========================================

bool TVController::togglePower()
{
    if(tvState)
        return turnOff(true);

    return turnOn(true);
}

//==========================================
// Send IR Power Command
//==========================================

bool TVController::sendIRPower()
{
    irController.powerToggle();
    return true;
}

//==========================================
// Send Wi-Fi Power Command (ON via WOL)
//==========================================

bool TVController::sendWiFiPowerOn()
{
    if(!wifiManager.isConnected()) return false;

    String macStr = settingsManager.get().tvMacAddress;
    if(macStr.length() != 17) {
        Serial.println("[TV] Invalid MAC address for WOL");
        return false;
    }

    byte mac[6];
    for (int i = 0; i < 6; ++i) {
        mac[i] = strtoul(macStr.substring(i * 3, i * 3 + 2).c_str(), NULL, 16);
    }

    byte magicPacket[102];
    for (int i = 0; i < 6; i++) magicPacket[i] = 0xFF;
    for (int i = 1; i <= 16; i++) {
        for (int j = 0; j < 6; j++) {
            magicPacket[i * 6 + j] = mac[j];
        }
    }

    WiFiUDP udp;
    udp.beginPacket(IPAddress(255, 255, 255, 255), 9);
    udp.write(magicPacket, 102);
    udp.endPacket();

    Serial.println("[TV] Wake-on-LAN Magic Packet sent to " + macStr);
    return true;
}

//==========================================
// Send Wi-Fi Power Command (OFF via Webhook)
//==========================================

bool TVController::sendWiFiPowerOff()
{
    if(!wifiManager.isConnected()) return false;

    String webhook = settingsManager.get().haWebhook;
    if(webhook.length() == 0) {
        Serial.println("[TV] No Home Assistant Webhook configured");
        return false;
    }

    HTTPClient http;
    http.begin(webhook);
    http.addHeader("Content-Type", "application/json");

    int httpResponseCode = http.POST("{\"action\": \"turn_off_tv\"}");
    
    if (httpResponseCode > 0) {
        Serial.print("[TV] Webhook sent successfully! Code: ");
        Serial.println(httpResponseCode);
    } else {
        Serial.print("[TV] Error sending webhook: ");
        Serial.println(httpResponseCode);
    }

    http.end();
    return (httpResponseCode > 0);
}