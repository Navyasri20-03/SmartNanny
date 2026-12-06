#include "player.h"
#include "config.h"
#include "settings.h"

HardwareSerial dfSerial(2);
AudioPlayer audioPlayer(dfSerial);

AudioPlayer::AudioPlayer(HardwareSerial &serial)
{
    serialPort = &serial;
    initialized = false;
    volume = 30; // Max volume for clear audio
}

bool AudioPlayer::begin()
{
    // CRITICAL FIX: ESP32 HardwareSerial(2) requires explicit RX/TX pin assignment
    // Without this, the DFPlayer never receives commands and stays silent
    serialPort->begin(DFPLAYER_BAUD, SERIAL_8N1, DFPLAYER_RX, DFPLAYER_TX);

    Serial.println("[Audio] Waiting for DFPlayer to boot...");
    delay(1500); // DFPlayer needs time to boot and read SD card

    Serial.println("[Audio] Initializing DFPlayer...");

    if (!dfPlayer.begin(*serialPort, /*isACK=*/true, /*doReset=*/true))
    {
        Serial.println("[Audio] DFPlayer init FAILED! Check wiring.");
        Serial.println("[Audio] - Is SD card inserted?");
        Serial.println("[Audio] - Is RX->TX and TX->RX crossed?");
        Serial.println("[Audio] - Is 1k resistor on RX line present?");
        initialized = false;
        return false;
    }

    Serial.println("[Audio] DFPlayer Ready!");

    // Configure DFPlayer hardware
    dfPlayer.outputDevice(DFPLAYER_DEVICE_SD);  // Use SD card
    dfPlayer.EQ(DFPLAYER_EQ_NORMAL);            // Flat EQ

    // Apply saved volume from NVS settings (overrides constructor default of 30)
    uint8_t savedVol = settingsManager.get().volume;
    if (savedVol > 30) savedVol = 30;
    volume = savedVol;
    dfPlayer.volume(volume);

    delay(1500); // Allow settings to apply and give extra time after reset before playing welcome sound

    initialized = true;
    return true;
}

bool AudioPlayer::isReady()
{
    return initialized;
}

void AudioPlayer::setVolume(uint8_t vol)
{
    if (vol > 30)
        vol = 30;

    volume = vol;

    if (initialized)
        dfPlayer.volume(volume);
}

uint8_t AudioPlayer::getVolume()
{
    return volume;
}

void AudioPlayer::play(uint16_t track)
{
    if (!initialized)
    {
        Serial.println("[Audio] Cannot play — DFPlayer not initialized.");
        return;
    }

    Serial.print("[Audio] Playing track: ");
    Serial.println(track);

    // NOTE: User only has 0001.mp3 on the SD card.
    // The DFPlayer uses the folder "mp3/" and file 0001.mp3
    // We use playMp3Folder which plays from the /mp3/ folder
    dfPlayer.playMp3Folder(track);
}

void AudioPlayer::stop()
{
    if (!initialized)
        return;

    dfPlayer.stop();
}

void AudioPlayer::pause()
{
    if (!initialized)
        return;

    dfPlayer.pause();
}

void AudioPlayer::resume()
{
    if (!initialized)
        return;

    dfPlayer.start();
}

void AudioPlayer::playWelcome()
{
    play(TRACK_WELCOME); // 0001.mp3
}

void AudioPlayer::playWarning()
{
    play(TRACK_WARNING); // 0002.mp3
}

void AudioPlayer::playCountdown()
{
    // User deleted 0003.mp3, so we can keep this silent or play something else. 
    // Since we don't have a file for this, we skip playing audio to prevent errors.
    // Or we could try playing TRACK_COUNTDOWN and if the file is missing the DFPlayer handles it.
    // Let's just pass TRACK_COUNTDOWN for consistency.
    play(TRACK_COUNTDOWN); // 0003.mp3 (if available)
}

void AudioPlayer::playTvOff()
{
    play(TRACK_TV_OFF); // 0004.mp3
}

void AudioPlayer::playSafe()
{
    play(TRACK_SAFE); // 0005.mp3
}