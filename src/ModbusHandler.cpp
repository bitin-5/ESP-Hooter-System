#include "ModbusHandler.h"
#include <Arduino.h>


ModbusHandler::ModbusHandler(HardwareSerial& ser) : serial(ser) {}


void ModbusHandler::begin() {
serial.begin(9600, SERIAL_8N1, RS485_RX_PIN, RS485_TX_PIN);
mb.begin(&serial, RS485_CTRL_PIN);
mb.slave(1);


mb.addHreg(0, 0); // Track play
mb.addHreg(1, 25); // Volume
mb.addHreg(2, 0); // Stop
Serial.println("Modbus initialized");
}


void ModbusHandler::process() {
mb.task();
}


uint16_t ModbusHandler::getPlayTrack() {
uint16_t val = mb.Hreg(0);
if (val > 0) Serial.printf("Got play command: %d\n", val);
return val;
}


uint16_t ModbusHandler::getVolume() { return mb.Hreg(1); }


uint16_t ModbusHandler::getStop() {
uint16_t val = mb.Hreg(2);
if (val == 1) Serial.println("Got stop command");
return val;
}


void ModbusHandler::resetPlayTrack() { mb.Hreg(0, 0); }
void ModbusHandler::resetStop() { mb.Hreg(2, 0); }