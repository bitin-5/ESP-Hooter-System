#ifndef DFPLAYER_H
#define DFPLAYER_H


#include <HardwareSerial.h>
#include "PinConfig.h"


class DFPlayer {
private:
HardwareSerial& serial;
uint16_t lastVolume = 25;


void sendCommand(uint8_t cmd, uint8_t p1, uint8_t p2);


public:
DFPlayer(HardwareSerial& ser);


void begin();
void playTrack(uint8_t track);
void setVolume(uint8_t volume);
void stop();
uint16_t getCurrentVolume();
};


#endif