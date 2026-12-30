#include "app.h"

#include <time.h>
#include "config.h"
#include "sensor.h"
#include "state.h"
#include "player.h"
#include "tvcontrol.h"
#include "ircontrol.h"
#include "statistics.h"
#include "webserver.h"
#include "wifi_manager.h"
#include "settings.h"

Application app;

//======================================
// Warning Integrity — session globals
// Exposed via app.h for webserver access
//======================================

int  warningCount   = 0;     // How many warnings fired this session
bool tvEnforcedOff  = false; // True while TV is forced off by integrity system

//======================================
// Buzzer Helpers
//======================================

void buzzerStart()
{
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("[BUZZER] ON");
}

void buzzerStop()
{
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("[BUZZER] OFF");
}

//======================================
// Reset Warnings (auto or manual)
// Called automatically when TV turns back on,
// and also exposed to webserver for manual reset button.
//======================================

void resetWarnings()
{
    warningCount  = 0;
    tvEnforcedOff = false;
    buzzerStop();
    Serial.println("[INTEGRITY] Warning counter reset. System ready.");
}

//====================================
// Begin
//====================================

void Application::begin()
{
    Serial.begin(115200);
    delay(250);

    settingsManager.begin();

    wifiManager.begin();

    distanceSensor.begin();

    audioPlayer.begin();   // Blocks ~1.5s for DFPlayer boot

    irController.begin();

    tvController.begin();

    statistics.begin();

    stateManager.begin();

    // Buzzer setup (Active Buzzer mode)
    pinMode(BUZZER_PIN, OUTPUT);
    buzzerStop(); // Ensure buzzer is silent on boot

    webServer.begin();

    Serial.println("Smart Nanny v2.2 Started");
    Serial.printf("[INTEGRITY] Warning limit: %d | Cooldown: %dms\n",
                  WARNING_LIMIT, WARNING_COOLDOWN_MS);

    // Play welcome sound to confirm speaker is working
    audioPlayer.playWelcome();
}

//====================================
// Main Update
//====================================

void Application::update()
{
    wifiManager.loop();

    updateSensor();

    updateStateMachine();

    updateAudio();

    updateTV();

    updateStatistics();

    updateWeb();
}

//====================================
// Sensor Update
// Reads averaged distance every 300ms
// and caches it in statistics for API
//====================================

void Application::updateSensor()
{
    static unsigned long lastSensorUpdate = 0;

    if (millis() - lastSensorUpdate >= 300)
    {
        lastSensorUpdate = millis();

        // Use averaged (median-of-3) reading for accuracy
        float dist = distanceSensor.getAverageDistance();

        if (distanceSensor.isValidDistance(dist))
        {
            statistics.updateDistance(dist); // Caches to statistics.lastDistance
        }
    }
}

//====================================
// State Machine
//
// Warning Flow:
//   SAFE → CHILD_DETECTED → PLAY_WARNING
//     (< WARNING_LIMIT warnings) → COUNTDOWN (10s)
//       child leaves → SAFE, warningCount reset
//       child returns → CHILD_DETECTED (loop)
//     (> WARNING_LIMIT warnings) → TV_OFF
//       child leaves 3s → TV ON, warningCount reset → SAFE
//       child stays   → keep buzzing
//====================================

void Application::updateStateMachine()
{
    SmartNannySettings &settings = settingsManager.get();

    // Boot grace period: 5s
    if (millis() < 5000) return;

    // Throttle state machine to 300ms
    static unsigned long lastStateUpdate = 0;
    if (millis() - lastStateUpdate < 300) return;
    lastStateUpdate = millis();

    float distance       = distanceSensor.getLastValidDistance();
    bool hasValidReading = distanceSensor.isValidDistance(distance);
    bool detected        = hasValidReading && (distance <= settings.distanceLimit);

    switch (stateManager.getState())
    {
        //-------------------------------
        case STATE_SAFE:
        //-------------------------------
            if (hasValidReading && detected)
            {
                stateManager.setState(STATE_CHILD_DETECTED);
            }
            break;

        //-------------------------------
        case STATE_CHILD_DETECTED:
        //-------------------------------
            if (!detected)
            {
                stateManager.setState(STATE_SAFE);
            }
            else if (stateManager.getStateTime() >= 300) // 300ms debounce
            {
                stateManager.setState(STATE_PLAY_WARNING);
            }
            break;

        //-------------------------------
        case STATE_PLAY_WARNING:
        // Runs once per entry — immediately transitions out.
        //-------------------------------
        {
            warningCount++;
            statistics.incrementWarning();

            Serial.printf("[INTEGRITY] Warning %d / %d\n", warningCount, WARNING_LIMIT);
            statistics.addLog("Warning #" + String(warningCount) + ": Child too close!");

            audioPlayer.playWarning(); // 0002.mp3

            if (warningCount > WARNING_LIMIT)
            {
                // ─── ENFORCE: too many warnings → TV OFF ───
                Serial.println("[INTEGRITY] Limit exceeded — playing audio, will turn TV OFF in 2s.");
                stateManager.setState(STATE_WAIT_UNTIL_SAFE); // Borrowing this state for the non-blocking delay
            }
            else
            {
                // ─── WARNING: still within limit → 10s cooldown ───
                Serial.printf("[INTEGRITY] %d/%d warnings — 10s cooldown.\n",
                              warningCount, WARNING_LIMIT);
                stateManager.setState(STATE_COUNTDOWN);
            }
            break;
        }

        //-------------------------------
        case STATE_WAIT_UNTIL_SAFE:
        // Borrowed this state to handle the 2.8s audio delay non-blockingly
        //-------------------------------
        {
            static bool tvOffAudioPlayed = false;
            
            if (stateManager.getStateTime() == 0) {
                tvOffAudioPlayed = false; // Reset flag on entry
            }

            // At 800ms, play the "Turning off TV" audio
            if (stateManager.getStateTime() >= 800 && !tvOffAudioPlayed) {
                audioPlayer.playTvOff();
                tvOffAudioPlayed = true;
            }

            // At 2800ms, actually turn off the TV and switch to STATE_TV_OFF
            if (stateManager.getStateTime() >= 2800) {
                irController.sendTVOffSequence();
                tvController.setTvState(false);
                tvEnforcedOff = true;

                statistics.incrementTvOff();
                statistics.addLog("TV turned OFF (integrity limit exceeded).");

                buzzerStart(); // Continuous until child leaves

                stateManager.setState(STATE_TV_OFF);
            }
            break;
        }

        //-------------------------------
        case STATE_COUNTDOWN:
        // 10-second cooldown after a warning.
        // If child stays away for 15s → safe (reset counter).
        // If child stays/returns → re-detect after 10s cooldown.
        //-------------------------------
        {
            static unsigned long childLeftTime = 0;
            
            // Reset the absence timer if we just entered the state
            if (stateManager.getStateTime() == 0) {
                childLeftTime = 0;
            }

            if (!detected)
            {
                // Child has left. Start timing their absence if we haven't already.
                if (childLeftTime == 0) childLeftTime = millis();

                // If child has been away for 15 continuous seconds
                if (millis() - childLeftTime >= 15000)
                {
                    Serial.println("[INTEGRITY] Child away for 15s — resetting warnings.");
                    resetWarnings();
                    
                    // Note: We DO NOT play 'safe' audio or turn TV ON here,
                    // because the TV was never forced off (limit was not reached).
                    stateManager.setState(STATE_SAFE);
                }
            }
            else
            {
                // Child is still here or came back — abort the 15s absence timer
                childLeftTime = 0;

                // If the 10s warning cooldown is up, issue the next warning
                if (stateManager.getStateTime() >= WARNING_COOLDOWN_MS)
                {
                    Serial.println("[INTEGRITY] Cooldown expired, child still detected — re-checking.");
                    stateManager.setState(STATE_CHILD_DETECTED);
                }
            }
            break;
        }

        //-------------------------------
        case STATE_TV_OFF:
        // TV is off, buzzer is buzzing continuously.
        // Wait for child to leave for 3 consecutive seconds.
        //-------------------------------
            if (!detected)
            {
                if (stateManager.getStateTime() >= 3000) // 3s clear
                {
                    // ─── SAFE: child left → restore everything ───
                    Serial.println("[INTEGRITY] Child left — buzzer OFF, TV ON, warnings RESET.");

                    buzzerStop();
                    tvEnforcedOff = false;
                    resetWarnings(); // Auto-reset warning counter when TV turns back on

                    audioPlayer.playSafe(); // 0005.mp3
                    tvController.turnOn(false);

                    statistics.addLog("Child left — TV restored, warnings reset automatically.");

                    stateManager.setState(STATE_SAFE);
                }
                // else: child just left — wait the 3s before restoring
            }
            else
            {
                // Child still there — reset the 3s clear-timer
                stateManager.forceResetTimer();
            }
            break;
    }
}

void Application::updateAudio()
{
    // Audio events are handled directly in state transitions.
}

//====================================
// TV & Bedtime
//====================================

void Application::updateTV()
{
    tvController.loop();

    SmartNannySettings &settings = settingsManager.get();
    if (!settings.bedtimeEnabled) return;

    static unsigned long lastTimeCheck = 0;
    if (millis() - lastTimeCheck < 10000) return; // Check every 10 seconds
    lastTimeCheck = millis();

    struct tm timeinfo;
    if (!getLocalTime(&timeinfo, 0))
    {
        return; // Failed to obtain time (no NTP sync yet)
    }

    static int lastActionDay  = -1;
    static int lastActionType = 0; // 1 = OFF, 2 = ON

    if (timeinfo.tm_hour == settings.bedtimeOffHour &&
        timeinfo.tm_min  == settings.bedtimeOffMinute)
    {
        if (lastActionDay != timeinfo.tm_yday || lastActionType != 1)
        {
            Serial.println("[Bedtime] Turning TV OFF.");
            statistics.addLog("Bedtime: TV turned OFF");
            tvController.turnOff(true);
            lastActionDay  = timeinfo.tm_yday;
            lastActionType = 1;
        }
    }
    else if (timeinfo.tm_hour == settings.bedtimeOnHour &&
             timeinfo.tm_min  == settings.bedtimeOnMinute)
    {
        if (lastActionDay != timeinfo.tm_yday || lastActionType != 2)
        {
            Serial.println("[Bedtime] Wake up! Turning TV ON.");
            statistics.addLog("Wake up: TV turned ON");
            tvController.turnOn(true);
            lastActionDay  = timeinfo.tm_yday;
            lastActionType = 2;
        }
    }
}

//====================================
// Statistics
//====================================

void Application::updateStatistics()
{
    static unsigned long lastTick = 0;
    if (millis() - lastTick >= 1000)
    {
        lastTick = millis();
        statistics.addProtectionTime(1);
    }
}

//====================================
// Web Server
//====================================

void Application::updateWeb()
{
    webServer.loop();
}