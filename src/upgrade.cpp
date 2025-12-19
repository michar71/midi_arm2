#include "upgrade.h"
#include <Update.h>
#include "baboi_protocol.h"
#include "baboi_led.h"


uint8_t upgradeState = UPGRADE_READY;
bool startUpgrade(void)
{
    bool updateStarted = false;
    //Serial.println("Upgrade requested");

    updateStarted = Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH);
    if (updateStarted) 
    {
        upgradeState = UPGRADE_READY_DATA;
        //Serial.println("Upgrade Started");
        return true;
    }
    else
    {
        String errorMsg = "Failed to begin update: ";
        errorMsg += Update.errorString();
        //Serial.println(errorMsg);
        upgradeState = UPGRADE_ERROR;
        return false;
    }
}

bool processUpgradeData(uint8_t* data,uint8_t length)
{
    //Extract size and checksum
    uint8_t size = data[0];
    uint8_t checksum = data[1]; 
    uint8_t payload[length ];
    uint8_t calc_checksum = 0;

    //Packet with size 0 signals end of upgrade
    if (size == 0)
    {
        send_debug_response("FW Finalizing Upgrade"); 
        //Serial.println("Finalizing Update");
        if(Update.end(true))
        {        
            upgradeState = UPGRADE_COMPLETE;
            send_debug_response("FW Update Complete, Restarting"); 
            //Process incoming data
            //Set both leds to cyan to indicate we processed the data
            setLED(0,0,255,0,true);
            setLED(1,0,255,0,true);       
            {
                //Blink both leds to indicate we are processing the data
                setLED(0,0,255,0,true);
                setLED(1,0,255,0,true);       
                delay(500);
                setLED(0,0,0,0,true);
                setLED(1,0,0,0,true);       
                delay(500);
                //Blink both leds to indicate we are processing the data
                setLED(0,0,255,0,true);
                setLED(1,0,255,0,true);       
                delay(500);
                setLED(0,0,0,0,true);
                setLED(1,0,0,0,true);       
                delay(500);                
            }        
            ESP.restart();  
            return true;            
        }
        else
        {
            String errorMsg = "FW Failed to finalize update: ";
            errorMsg += Update.errorString();
            send_debug_response((char *)errorMsg.c_str());        
            upgradeState = UPGRADE_ERROR;

            //Blink both leds to indicate we are processing the data
            setLED(0,255,0,0,true);
            setLED(1,255,0,0,true);       
            delay(500);
            setLED(0,0,0,0,true);
            setLED(1,0,0,0,true);       
            delay(500);           
            return false;
        }

    }

    for (int i=0; i<size; i++)
    {
        payload[i] = data[i+2];
        //XOR Data for checksum
        calc_checksum ^= data[i+2];
    }
    if (calc_checksum != checksum) 
    {
        send_debug_response("FW Checksum error");
        upgradeState = UPGRADE_ERROR;
        return false;
    }

    size_t written = Update.write(payload, size);
    if(written != size)
    {
        send_debug_response("FW Failed to write update data");
        Update.abort();
        upgradeState = UPGRADE_READY;
        return false;
    }
    send_debug_response("FW Update Data Written");
    upgradeState = UPGRADE_CHECKSUM_OK;
    return true;
}

uint8_t getUpgradeStatus(void)
{
    return upgradeState;
}


// Function to convert a single hex character to its integer value
unsigned char hexCharToValue(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return 0; // Handle invalid hex characters (or error out)
}

// Function to parse an ASCII hex string into binary data
void hexStringToBinary(const char *hexString, unsigned char *binaryData, size_t *binaryLength) 
{
    size_t hexLen = strlen(hexString)-1;  //-1 because of line feed character
    *binaryLength = 0;

    // Hex string must have an even number of characters
    if (hexLen % 2 != 0) {
        char msg[128];
        sprintf(msg, "FW Error Hex string length must be even %d", hexLen);
        send_debug_response(msg);
        return;
    }

    for (size_t i = 0; i < hexLen; i += 2) {
        unsigned char highNibble = hexCharToValue(hexString[i]);
        unsigned char lowNibble = hexCharToValue(hexString[i+1]);
        binaryData[*binaryLength] = (highNibble << 4) | lowNibble;
        (*binaryLength)++;
    }
}

bool processUpgradeString(const char* hexString)
{
    //Convert hex string to binary data
    size_t binaryLength = 0;
    unsigned char binaryData[128]; //Max 126 bytes payload + 2 bytes overhead
    hexStringToBinary(hexString, binaryData, &binaryLength);

    if (binaryLength < 2)
    {
        send_debug_response("FW Error Binary data too short");            
        return false;
    }

    //Process the binary data as upgrade data
    return processUpgradeData(binaryData, binaryLength);
}
