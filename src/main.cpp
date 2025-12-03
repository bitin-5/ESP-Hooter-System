#include <Arduino.h>
#include "PinConfig.h"
#include "DFPlayer.h"
#include "ModbusHandler.h"


// HardwareSerial instances
HardwareSerial dfSerial(1);
HardwareSerial rs485Serial(2);


// Managers
DFPlayer dfPlayer(dfSerial);
ModbusHandler modbus(rs485Serial);


void setup() {
Serial.begin(115200);
delay(300);


Serial.println("\nESP32 Hooter System Booting...");


dfPlayer.begin();
modbus.begin();


Serial.println("System Ready.");
}


void loop() {
// Process Modbus
modbus.process();


// Handle playback
if (uint16_t track = modbus.getPlayTrack()) {
// play the track number (expects 1..n) — original logic
dfPlayer.playTrack((uint8_t)track);
modbus.resetPlayTrack();
}


// Volume control (original reliable version)
uint16_t currentVolume = modbus.getVolume();
if (currentVolume <= 30) {
dfPlayer.setVolume((uint8_t)currentVolume);
}


// Handle stop
if (modbus.getStop() == 1) {
dfPlayer.stop();
modbus.resetStop();
}


delay(10);
}