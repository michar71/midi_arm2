
#ifndef UPGRADE_H
#define UPGRADE_H

#include <Arduino.h>

#define UPGRADE_READY 0
#define UPGRADE_REQUEST 1
#define UPGRADE_READY_DATA 2
#define UPGRADE_CHECKSUM_OK 3
#define UPGRADE_ERROR 4
#define UPGRADE_COMPLETE 5

bool startUpgrade(void);

//Length is total length of data (up to 255 bytes...) byte 0 = size of payload, byte 1 = checksum, bytes 2... = payload
bool processUpgradeData(uint8_t* data,uint8_t length); 
uint8_t getUpgradeStatus(void);

//Data is presented as a string of hexadecimals. Maximum trasnmission length of 1 packet is 255 bytes.
//The frist 2 vytes are the ID and a colon. The last byte is a line feed. So the maximum length of hex data is 252 bytes.
//Data is ASCII hexadecimal encoded so it takes up 2 byes ASCII per 1 binary bte. Therefore the maximum binary data length is 126 bytes.
bool processUpgradeString(const char* hexString);
#endif