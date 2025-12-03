#ifndef MODBUS_HANDLER_H
#define MODBUS_HANDLER_H


#include <ModbusRTU.h>
#include "PinConfig.h"


class ModbusHandler {
private:
ModbusRTU mb;
HardwareSerial& serial;


public:
ModbusHandler(HardwareSerial& ser);


void begin();
void process();


uint16_t getPlayTrack();
uint16_t getVolume();
uint16_t getStop();


void resetPlayTrack();
void resetStop();
};


#endif