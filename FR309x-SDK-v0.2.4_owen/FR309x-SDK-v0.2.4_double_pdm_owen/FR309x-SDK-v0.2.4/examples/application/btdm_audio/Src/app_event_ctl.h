#ifndef _APP_EVENT_CTL_H_
#define _APP_EVENT_CTL_H_

#include "app_config.h"
#include "fr30xx.h"

#if BLE_AGREEMENT


#define SPP_HEADER_SIZE 6      // "FDATA:"
#define SEQ_NUM_SIZE 4         // 序列号
#define CRC_SIZE 2             // CRC校验
#define MAX_DATA_SIZE 500      // 有效数据
#define TOTAL_PACKET_SIZE (SPP_HEADER_SIZE + SEQ_NUM_SIZE + CRC_SIZE + MAX_DATA_SIZE) // 524字节

/** 
  * @brief  GUN CMD BASE ADDR
  */
#define FLASH_BASE_ADDR   0x000100   // 起始地址
#define FLASH_TOTAL_SIZE  (128*1024*1024)    // 128MB
#define FLASH_SECTOR_SIZE (4*1024)     // 每次擦除 4KB
#define PAGE_SIZE 256
#define EMPTY_DATA 0xFF
#define MAX_PACKET_SIZE MAX_DATA_SIZE
#define MAX_PACKET_SIZE_t 50
#define RECORD_MAGIC 0xA5A55A5A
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
    char pkt_data_A[3]; 
    char pkt_data_F[13]; 
} spp_DeviceData_t;

// SN号查询（QIF）
typedef struct {
    uint8_t QIF_data[20]; 
} spp_SnData_t;

// 协议命令类型定义
typedef enum {
    CMD_ACK       = 'A',
    CMD_NAK       = 'N',
    CMD_READY_REC = 'R',
    CMD_CFG       = 'C',
    CMD_OTA       = 'O',
    CMD_QIF       = 'Q'
} SppCommand;

typedef enum {
    STATE_WAITING_IDLE,
    STATE_WAITING_ACK_ACK,
    STATE_WAITING_ACK_NAK,
    STATE_WAITING_ACK_READY
} SppState;

typedef enum {
    STATE_RECORD_IDLE,
    STATE_SPP_RECORDING,
    STATE_GPIO_RECORDING
} RecordState;

typedef struct {
    uint32_t nor_flash_read;
    uint32_t nor_flash_write;
    uint32_t nor_flash_end;
    uint32_t nor_flash_RecordWrite;
} NorFlashOpMode;
typedef struct {
    bool First_Byte_Discard;
} Individual_struct;

extern Individual_struct shared_flags; 
extern NorFlashOpMode nor_flash_addr;
void ble_send_data(uint8_t p_msg_conn_idx ,uint8_t *val_date,uint8_t val_len);
uint8_t BLE_GetLastCommand(void);
void event_flash_libm_write(uint8_t* value,uint16_t len);
void event_flash_libm_read(uint8_t* value,uint16_t len);
void event_flash_libm_delete(void);
#if DEVICE_SLEEP
void app_event_init(void);
void sleed_start_countdown(void);
void sleed_stop_countdown(void);
void standby_start_countdown(void);
void standby_stop_countdown(void);
#endif
void bt_pairing(void);
//void app_ble_DmicTimer(void);
#endif
int app_event_get_record_state(void);
#endif  // _APP_EVENT_CTL_H
