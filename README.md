# ESP32 Hooter System (PlatformIO)


Industrial hooter system using ESP32 + DFPlayer Mini + RS485 Modbus RTU.


## Features
- DFPlayer Mini controlled over UART (HardwareSerial1)
- RS-485 Modbus RTU (HardwareSerial2) using emelianov/modbus-esp8266
- Modbus holding registers:
- Hreg(0): play track number (>0 plays that track; reset to 0 after)
- Hreg(1): volume (0–30)
- Hreg(2): stop (1 stops playback; reset to 0 after)


## Wiring
- DFPlayer TX -> ESP32 GPIO17 (DFPLAYER_TX_PIN)
- DFPlayer RX -> ESP32 GPIO16 (DFPLAYER_RX_PIN)
- RS485 DI -> ESP32 GPIO21 (RS485_TX_PIN)
- RS485 RO -> ESP32 GPIO22 (RS485_RX_PIN)
- RS485 RE/DE -> ESP32 GPIO4 (RS485_CTRL_PIN)


## Build
1. Open this folder in VS Code
2. Install PlatformIO extension
3. `platformio run` to build
4. `platformio upload` to flash
5. `platformio device monitor -b 115200` to open serial monitor


## Notes
- Place audio files on the SD card in `/mp3/001.mp3`, etc., or in the DFPlayer's USB/SD structure as required by your module.
- This project intentionally mirrors the logic from the original combined project.


## License
bitin