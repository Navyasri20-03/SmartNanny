#ifndef PLAYER_H
#define PLAYER_H

#include <Arduino.h>
#include <DFRobotDFPlayerMini.h>

class AudioPlayer
{
private:
    DFRobotDFPlayerMini dfPlayer;
    HardwareSerial *serialPort;

    bool initialized;
    uint8_t volume;

public:
    AudioPlayer(HardwareSerial &serial);

    bool begin();

    bool isReady();

    void setVolume(uint8_t vol);

    uint8_t getVolume();

    void play(uint16_t track);

    void stop();

    void pause();

    void resume();

    void playWelcome();

    void playWarning();

    void playCountdown();

    void playTvOff();

    void playSafe();
};

extern HardwareSerial dfSerial;
extern AudioPlayer audioPlayer;

#endif