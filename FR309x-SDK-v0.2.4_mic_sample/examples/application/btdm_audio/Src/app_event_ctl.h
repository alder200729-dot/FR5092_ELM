#ifndef _APP_EVENT_CTL_H_
#define _APP_EVENT_CTL_H_

#include "app_config.h"
#include "fr30xx.h"

#ifdef BLE_AGREEMENT
typedef enum {
    CMD_HANDSHAKE_REQ = 0x0001,
    CMD_SSN           = 0x0002,
    CMD_REAT_STATE    = 0x0003,
    CMD_TIME_LOCK     = 0x0004,
    CMD_GET_RAMSIZE   = 0x0006,
    CMD_RESET_CODE    = 0x0007,
    CMD_GEN_SETTING   = 0x0008,
    CMD_BATTERY       = 0x0009,
    CMD_RESET         = 0x0102,
    CMD_APP_RECORD    = 0x0020,
    CMD_APPSTOP_RECORD= 0x0021,
    CMD_APPRET_RECORD = 0x0022,
    CMD_APP_CLOSE     = 0x0023,
    CMD_HIDE_RECORD_G = 0x0024,
    CMD_HIDE_RECORD_A = 0x0025,
    CMD_GET_LED       = 0X0033,
    CMD_ALTER_LED     = 0X0033,
} BLE_cmd;

#define SPP_HEADER_SIZE 6      // "FDATA:"
#define SEQ_NUM_SIZE 4         // 序列号
#define CRC_SIZE 2             // CRC校验
#define MAX_DATA_SIZE 896      // 有效数据
#define TOTAL_PACKET_SIZE (SPP_HEADER_SIZE + SEQ_NUM_SIZE + CRC_SIZE + MAX_DATA_SIZE) // 908字节

typedef enum {
    STATE_IDLE,
    STATE_SENDING,
    STATE_WAITING_ACK,
    STATE_ERROR
} spp_state_t;

#pragma pack(push, 1)
typedef struct {
    uint8_t header[SPP_HEADER_SIZE]; // "FDATA:"
    uint32_t seq_num;                // 大端格式序列号
    uint16_t crc;                    // CRC16校验
    uint8_t data[MAX_DATA_SIZE];     // 有效数据
} spp_packet_t;
#pragma pack(pop) 
typedef struct {
    uint8_t pkt_data[16]; 
} spp_AppData_t;

typedef struct {
    char pkt_data_A[3]; 
    char pkt_data_F[13]; 
} spp_DeviceData_t;

// 协议命令类型定义
typedef enum {
    CMD_ACK = 'A',
    CMD_NAK = 'N',
    CMD_READY = 'R'
} SppCommand;

typedef enum {
    STATE_WAITING_IDLE,
    STATE_WAITING_ACK_ACK,
    STATE_WAITING_ACK_NAK,
    STATE_WAITING_ACK_READY
} SppState;

void ble_send_data(uint8_t p_msg_conn_idx ,uint8_t *val_date,uint8_t val_len);
uint8_t BLE_GetLastCommand(void);
//void app_ble_DmicTimer(void);
#endif

void app_event_NORFlashReadData(void);

#endif  // _APP_EVENT_CTL_H
