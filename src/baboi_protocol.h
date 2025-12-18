#ifndef baboi_protocol_h
#define baboi_protocol_h

//Data Sentences
#define ID_DATA 'D'   //Motion Data
#define ID_QUERY 'Q'  //Info Query
#define ID_INFO 'I'   //Answer to Query
#define ID_SETUP 'S'  //Setup Parameters
#define ID_PING 'P'   //Timeout Ping from Host 
#define ID_LED 'L'    //16x3 comma seperated numbers of LED Data
#define ID_REQUEST 'R' //Request to start sending data

//After receiving the Info query the host softare evaluates 
//Its local firmware package version umber against the information received.
//If the FW number is higher then it will show the FW update option.

#define ID_FW_REQUEST 'F' //Request FW Update (Sends size of FW in bytes, or 0 to end FW update mode)
#define ID_FW_ACCEPT 'A'   //0= FW ready for update package, 1 = FW update rejected, 1= Request resend of last package
#define ID_FW_DATA 'U'    //FW Data Packet 255 bytes gets acknowledged by 'A' command until all data is sent)
#define ID_DEBUG 'X'    //Any data up to 250 byte thats judt gets dumperd to the shell on host...

typedef enum{
    COMM_SERIAL,
    COMM_WIFI
}t_comm_channel;

#define SEND_DATA_LENGTH 255
#define RECEIVE_DATA_LENGTH 255
#define UDP_BROADCAST_PORT 2255

void build_processing_data(bool senddata);
void send_processing_data(bool senddata);
void build_info_data(void);
void send_info_data(void);
void send_fw_uygrade_response(uint8_t response_code);
void send_debug_response(char* dstr);
bool process_incoming_data(t_comm_channel commChannel);
void incoming_protocol_request(void);
bool checkCommTimeout(void);
void init_protocol(void);
bool checkForUpgrading(void);
#endif