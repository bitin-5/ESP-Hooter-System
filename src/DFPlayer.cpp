#include "DFPlayer.h"
#include <Arduino.h>


DFPlayer::DFPlayer(HardwareSerial& ser) : serial(ser) {}


void DFPlayer::sendCommand(uint8_t cmd, uint8_t p1, uint8_t p2) {
uint8_t buf[10] = {0x7E, 0xFF, 0x06, cmd, 0x00, p1, p2, 0x00, 0x00, 0xEF};
uint16_t sum = 0;
for (int i = 1; i < 7; i++) sum += buf[i];
sum = 0xFFFF - sum + 1;
buf[7] = sum >> 8;
buf[8] = sum & 0xFF;


serial.write(buf, 10);
serial.flush();
delay(20); // keep small delay as in original
}


void DFPlayer::begin() {
serial.begin(9600, SERIAL_8N1, DFPLAYER_RX_PIN, DFPLAYER_TX_PIN);
delay(1000);
sendCommand(0x06, 0, lastVolume); // set initial volume
Serial.println("DFPlayer ready");
}


void DFPlayer::playTrack(uint8_t track) {
Serial.printf("Playing track %d\n", track);
sendCommand(0x0F, 1, track);
}


void DFPlayer::setVolume(uint8_t volume) {
if (volume <= 30 && volume != lastVolume) {
Serial.printf("Volume set to %d\n", volume);
sendCommand(0x06, 0, volume);
lastVolume = volume;
}
}


void DFPlayer::stop() {
Serial.println("Playback stopped");
sendCommand(0x16, 0, 0);
}


uint16_t DFPlayer::getCurrentVolume() { return lastVolume; }
