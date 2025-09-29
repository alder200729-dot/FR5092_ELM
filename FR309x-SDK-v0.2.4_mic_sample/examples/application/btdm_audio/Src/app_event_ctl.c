#include <string.h>
#include "app_event_ctl.h"
#include "app_ble.h"
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "app_config.h"
#include "fr30xx.h"
#include "user_bt.h"
#include "app_task.h"
#include "app_bt.h"

#if BLE_AGREEMENT
//#include "app_event_ble.h"
//#include "timers.h"
//#include "projdefs.h"
//#include "portmacro.h"
#endif

#define MAX_DATA_LEN 120
#define SPP_DEV      user_bt_env.dev[user_bt_env.last_active_index].spp_dev

int array_readDATA_sendSPP(void);
void app_event_task_sppsend(void);

#if BLE_AGREEMENT
//void app_ble_DmicTimer(void);

//static TimerHandle_t bt_linkloss_connect_timer = NULL;
uint8_t conn_idx_t;
#pragma pack(push, 1)  // 设置1字节对齐
typedef struct {
    uint8_t data_type;
    uint16_t cmd;
    uint32_t session_id;
} ble_receive_app_date;
#pragma pack(pop) 
#endif

uint8_t NOR_Flash_ReadData(uint8_t *buffer, uint8_t length) {

    uint8_t bytesRead = 0;
    
    for (uint8_t i = 0; i < length; i++) {
        buffer[i] = i;//SPI_ReadByte() 
        bytesRead++;
    }

    return bytesRead;
}

void app_event_NORFlashReadData(void) {
    uint8_t data[MAX_DATA_LEN];
    uint8_t length;

    length = NOR_Flash_ReadData(data, sizeof(data));
    if (length > 0) {
        printf("readnorflashdate111");
        ble_send_data(BLE_GetLastCommand(), &data, length);
    }
}

#pragma pack(push, 1)  // 设置1字节对齐
typedef struct {
    uint8_t data_type;  // 数据类型: 0x01-指令, 0x02-音频, 0x03-FOTA
    uint16_t cmd;       // 指令码
    uint8_t payload[];  // 可变长度数据
} ble_cmd_packet_t;

#pragma pack(pop)

uint8_t BLE_GetLastCommand(void)
{
    return conn_idx_t;
}
 

#if BLE_AGREEMENT
void ble_send_data(uint8_t p_msg_conn_idx ,uint8_t *val_date,uint8_t val_len)
{

}

uint16_t swap_uint16(uint16_t val)
{
    return (val << 8) | (val >> 8);
}

uint32_t swap_uint32(uint32_t val)
{
    return ((val << 24) & 0xff000000) | 
           ((val << 8)  & 0x00ff0000) |
           ((val >> 8 ) & 0x0000ff00) |
           ((val >> 24) & 0x000000ff);
}


#pragma pack(push, 1)


#if 1
void handle_handshake(uint8_t *date ,uint8_t p_msg_conn_idx,uint16_t len)
{
    ble_cmd_packet_t *cmd =  (ble_cmd_packet_t *)date;
    cmd->cmd = swap_uint16(cmd->cmd);

    printf("handle cmd 0x%02X \r\n" ,cmd->data_type);
    printf("handle cmd 0x%04X \r\n" ,cmd->cmd);
    if(cmd->cmd == CMD_HANDSHAKE_REQ) 
    {
        uint8_t app_type = cmd->payload[0];
        uint8_t ble_ver = cmd->payload[1];
        uint8_t app_verify = cmd->payload[2];
        char *token = (char *)&cmd->payload[3];
        
        // 构造响应
        uint8_t resp[64];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_HANDSHAKE_REQ);
        
        if(app_verify == 0) {
            char device_ssn="112233445566778811111111111111111111112222222222222222233";
            char fw_version_flag="T";
            memcpy(resp_cmd->payload, device_ssn, 56);
            resp_cmd->payload[56] = fw_version_flag;
            // ...其他字段填充
        } else {
            // 校验token
            // ...处理逻辑
        }
        
        spp_send(SPP_DEV,&resp,sizeof(resp));
    }
    else if(cmd->cmd == CMD_SSN)
    {
        uint32_t fw_version_value = 0x11223344;
        char device_ssn="ELEME2025822";
        char fw_version_flag="T";

        uint8_t resp[63];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_SSN);
        memcpy(resp_cmd->payload, device_ssn, 12);
        resp_cmd->payload[12] = fw_version_flag;
        memcpy(&resp_cmd->payload[13], &fw_version_value, 4);
        resp_cmd->payload[17] = 1;//binded;

        spp_send(SPP_DEV,&resp,sizeof(resp));
    }
    else if(cmd->cmd == CMD_REAT_STATE)
    {
        uint8_t resp[12];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_REAT_STATE);
        resp_cmd->payload[0] = 0x00;
        resp_cmd->payload[1] = 0x11;
        resp_cmd->payload[2] = 0x22;
        resp_cmd->payload[3] = 0x33;
        resp_cmd->payload[4] = 0;
        resp_cmd->payload[5] = 0;
        resp_cmd->payload[6] = 0;
        resp_cmd->payload[7] = 0;
        resp_cmd->payload[8] = 0;
        spp_send(SPP_DEV,&resp,sizeof(resp));
    }
    else if (0)//(cmd->cmd == CMD_TIME_LOCK)
    {
        uint8_t resp[16];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = CMD_TIME_LOCK;
        
        if(cmd->payload[0] == 1) { // 读取时间
            get_rtc_time(resp_cmd->payload); // 填充6字节BCD时间
            resp_cmd->payload[6] = 0; // 成功标志
        } 
        else if(cmd->payload[0] == 2) { // 设置时间
            if(validate_time(cmd->payload + 1)) {
                set_rtc_time(cmd->payload + 1);
                memcpy(resp_cmd->payload, cmd->payload + 1, 6);
                resp_cmd->payload[6] = 0;
            } else {
                resp_cmd->payload[6] = 0x01; // 无效时间错误
            }
        }
        spp_send(SPP_DEV,&resp,sizeof(resp));
    }
    else if(cmd->cmd == CMD_GET_RAMSIZE)
    {
        uint8_t resp[13];
        uint32_t total_kb     = 0x0FF00000;
        uint32_t free_kb      = 0xFFFFFFFF;
        uint32_t rec_size_ps  = 0x00001F40;
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;

        resp_cmd->data_type = 0x01;
        resp_cmd->cmd       = swap_uint16(CMD_GET_RAMSIZE);
        memcpy(resp_cmd->payload,total_kb,4);
        memcpy(resp_cmd->payload[4],free_kb,4);
        memcpy(resp_cmd->payload[8],rec_size_ps,4);
        resp_cmd->payload[9] = 0;
        spp_send(SPP_DEV,&resp,sizeof(resp));
    }
    else if(cmd->cmd == CMD_RESET_CODE)
    {
        uint8_t resp[6];
        uint8_t default_pwd_h  = 0x11;
        uint8_t default_pwd_m  = 0x22;
        uint8_t default_pwd_l  = 0x33;
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;

        resp_cmd->data_type = 0x01;
        resp_cmd->cmd       = swap_uint16(CMD_RESET_CODE);
        resp_cmd->payload[0] = default_pwd_h;
        resp_cmd->payload[1] = default_pwd_m;
        resp_cmd->payload[2] = default_pwd_l;
        spp_send(SPP_DEV,&resp,sizeof(resp));
    }
    else if(cmd->cmd == CMD_GEN_SETTING)
    {   
        //APP notification
        uint8_t action = cmd->payload[0];

        //Device notification
        uint8_t resp[8];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_GEN_SETTING);
        if(action != 1)
        {
            uint8_t rec_secret = cmd->payload[1];
            uint8_t rec_scene = cmd->payload[2];
            uint8_t rec_mode = cmd->payload[3];
            uint8_t mic_gain = cmd->payload[4];
            uint8_t adc_gain = cmd->payload[5];
            uint16_t *auto_shutdown = &cmd->payload[6];

            resp_cmd->payload[0] = rec_secret;
            resp_cmd->payload[1] = rec_scene;
            resp_cmd->payload[2] = rec_mode;
            resp_cmd->payload[3] = mic_gain;
            resp_cmd->payload[4] = adc_gain;
            resp_cmd->payload[5] = auto_shutdown;
        }
        spp_send(SPP_DEV,&resp,sizeof(resp));
    }
    else if(cmd->cmd == CMD_BATTERY)
{
        //Device notification
        uint8_t charging = 0;
        uint8_t volume = 0;

        uint8_t resp[8];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_SSN);
        resp_cmd->payload[0] = charging;
        resp_cmd->payload[1] = volume;
        spp_send(SPP_DEV,&resp,sizeof(resp));
    }
    else if(cmd->cmd == CMD_RESET)
    {
        //clean zice

        //disconnected bt
    }
    else if(cmd->cmd == CMD_APP_RECORD)
    {
        uint8_t rec_type = cmd->payload[0];
        uint8_t scene = cmd->payload[1];
        uint32_t session_id = (uint32_t)&cmd->payload[2];

        uint8_t resp[13];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_APP_RECORD);
        memcpy(resp_cmd->payload,session_id,4);
        resp_cmd->payload[4] = scene;
        resp_cmd->payload[5] = 0;
        resp_cmd->payload[6] = 0;
        resp_cmd->payload[7] = 0;
        resp_cmd->payload[8] = 0;
        resp_cmd->payload[9] = 0;
        spp_send(SPP_DEV,&resp,sizeof(resp));

        //xTimerChangePeriod(bt_linkloss_connect_timer, 10, portMAX_DELAY);
        //vTimerSetTimerID(bt_linkloss_connect_timer,(void *)(uint32_t)user_bt_env.dev[dev_index].connect_profile);
        //xTimerStart(bt_linkloss_connect_timer,portMAX_DELAY);
    }
    else if(0)
    {
        uint8_t rec_type = cmd->payload[0];
        uint8_t scene = cmd->payload[1];
        uint32_t session_id = (uint32_t)&cmd->payload[2];

        uint8_t resp[13];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_APP_RECORD);
        memcpy(resp_cmd->payload,session_id,4);
        resp_cmd->payload[4] = scene;
        resp_cmd->payload[5] = 0;
        resp_cmd->payload[6] = 0;
        resp_cmd->payload[7] = 0;
        resp_cmd->payload[8] = 0;
        resp_cmd->payload[9] = 0;
        spp_send(SPP_DEV,&resp,sizeof(resp));
    }
    else if(cmd->cmd == CMD_APPSTOP_RECORD)
    {
        uint32_t session_id = (uint32_t)&cmd->payload[0];

        uint8_t resp[13];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_APPSTOP_RECORD);
        memcpy(resp_cmd->payload,session_id,4);
        resp_cmd->payload[4] = 0;
        resp_cmd->payload[5] = 0;
        resp_cmd->payload[6] = 0;
        resp_cmd->payload[7] = 0;
        resp_cmd->payload[8] = 0;
        resp_cmd->payload[9] = 0;
        spp_send(SPP_DEV,&resp,sizeof(resp));
        app_event_task_sppsend();
        //xTimerStop(bt_linkloss_connect_timer, 0);
    }
    else if(cmd->cmd == CMD_APPRET_RECORD)
    {
        uint8_t rec_type = cmd->payload[0];
        uint8_t scene = cmd->payload[1];
        uint32_t session_id = (uint32_t)&cmd->payload[2];

        uint8_t resp[13];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_APPRET_RECORD);
        memcpy(resp_cmd->payload,session_id,4);
        resp_cmd->payload[4] = scene;
        resp_cmd->payload[5] = 0;
        resp_cmd->payload[6] = 0;
        resp_cmd->payload[7] = 0;
        resp_cmd->payload[8] = 0;
        resp_cmd->payload[9] = 0;
        spp_send(SPP_DEV,&resp,sizeof(resp));

        //app_ble_DmicTimer();
    }
    else if(cmd->cmd == CMD_APP_CLOSE)
    {
        uint32_t session_id = (uint32_t)&cmd->payload[0];

        uint8_t resp[13];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_APP_CLOSE);
        memcpy(resp_cmd->payload,session_id,4);
        resp_cmd->payload[4] = 0;
        resp_cmd->payload[5] = 0;
        resp_cmd->payload[6] = 0;
        resp_cmd->payload[7] = 0;
        resp_cmd->payload[8] = 0;
        resp_cmd->payload[9] = 0;
        spp_send(SPP_DEV,&resp,sizeof(resp));

//xTimerStop(bt_linkloss_connect_timer, 0);
    }
    else if(cmd->cmd == CMD_HIDE_RECORD_G)
    {
        uint8_t status = 0;//在此处获取当前灯效

        uint8_t resp[4];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_GET_LED);
        resp_cmd->payload[0] = status;
    }
    else if(cmd->cmd == CMD_HIDE_RECORD_A)
    {
        uint8_t status = cmd->payload[0];

        uint8_t resp[4];
        ble_cmd_packet_t *resp_cmd = (ble_cmd_packet_t *)resp;
        resp_cmd->data_type = 0x01;
        resp_cmd->cmd = swap_uint16(CMD_ALTER_LED);
        resp_cmd->payload[0] = status;

        //做灯效处理
    }
}
#else
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <time.h>

#define MAX_RETRIES 8
#define ACK_TIMEOUT_MS 2000
#define PACKET_INTERVAL_MS 20
#define MAX_PACKET_SIZE 512

// 串口文件描述符
int serial_fd = -1;

// CRC16计算函数
unsigned short crc16(const unsigned char *data, int length) {
    unsigned short crc = 0xFFFF;
    for (int pos = 0; pos < length; pos++) {
        crc ^= (unsigned short)data[pos];
        for (int i = 8; i != 0; i--) {
            if ((crc & 0x0001) != 0) {
                crc >>= 1;
                crc ^= 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

// 初始化串口
int init_serial(const char *port) {
    serial_fd = open(port, O_RDWR | O_NOCTTY | O_NDELAY);
    if (serial_fd == -1) {
        perror("Unable to open serial port");
        return -1;
    }

    struct termios options;
    tcgetattr(serial_fd, &options);
    cfsetispeed(&options, B115200);
    cfsetospeed(&options, B115200);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    options.c_oflag &= ~OPOST;
    options.c_cc[VMIN] = 0;
    options.c_cc[VTIME] = 1;
    tcsetattr(serial_fd, TCSANOW, &options);

    return 0;
}

// 发送数据包并等待ACK
int send_packet(const unsigned char *data, int length, unsigned int seq_num) {
    if (serial_fd == -1) {
        fprintf(stderr, "Serial port not initialized\n");
        return -1;
    }

    // 构建完整数据包: FDATA: + 序号(4字节) + 数据 + CRC16(2字节)
    unsigned char packet[MAX_PACKET_SIZE + 10];
    int packet_len = 0;
    
    // 添加包头
    memcpy(packet, "FDATA:", 6);
    packet_len += 6;
    
    // 添加序号(大端序)
    packet[packet_len++] = (seq_num >> 24) & 0xFF;
    packet[packet_len++] = (seq_num >> 16) & 0xFF;
    packet[packet_len++] = (seq_num >> 8) & 0xFF;
    packet[packet_len++] = seq_num & 0xFF;
    
    // 添加数据
    memcpy(packet + packet_len, data, length);
    packet_len += length;
    
    // 计算并添加CRC16
    unsigned short crc = crc16(data, length);
    packet[packet_len++] = (crc >> 8) & 0xFF;
    packet[packet_len++] = crc & 0xFF;

    int retries = 0;
    while (retries < MAX_RETRIES) {
        // 发送数据包
        write(serial_fd, packet, packet_len);
        
        // 等待ACK/NAK响应
        struct timespec start, current;
        clock_gettime(CLOCK_MONOTONIC, &start);
        
        while (1) {
            unsigned char response[3] = {0};
            int bytes_read = read(serial_fd, response, 3);
            
            if (bytes_read > 0) {
                if (strncmp((char *)response, "ACK", 3) == 0) {
                    return 0; // 发送成功
                } else if (strncmp((char *)response, "NAK", 3) == 0) {
                    break; // 需要重试
                }
            }
            
            clock_gettime(CLOCK_MONOTONIC, &current);
            long elapsed_ms = (current.tv_sec - start.tv_sec) * 1000 + 
                             (current.tv_nsec - start.tv_nsec) / 1000000;
            if (elapsed_ms >= ACK_TIMEOUT_MS) {
                break; // 超时
            }
            
            usleep(10000); // 10ms轮询间隔
        }
        
        retries++;
        usleep(PACKET_INTERVAL_MS * 1000); // 保持包间隔
    }
    
    return -1; // 重试次数耗尽
}

// 主函数示例
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <serial_port>\n", argv[0]);
        return 1;
    }

    if (init_serial(argv[1]) != 0) {
        return 1;
    }

    // 示例: 发送测试数据
    unsigned char test_data[] = "Hello, SPP Protocol!";
    unsigned int seq_num = 0;
    
    if (send_packet(test_data, sizeof(test_data) - 1, seq_num) == 0) {
        printf("Packet sent successfully\n");
    } else {
        printf("Failed to send packet after %d retries\n", MAX_RETRIES);
    }

    close(serial_fd);
    return 0;
}
#endif
#endif

/** 
  * @brief  FLASH_PAGE_SIZE
  */
#define FLASH_PAGE_SIZE   0x1000

/** 
  * @brief  GUN CMD BASE ADDR
  */
#define FLASH_BASE_ADDR   0x000100   // 起始地址
#define FLASH_TOTAL_SIZE  (128*1024*1024)    // 128MB
#define FLASH_SECTOR_SIZE (4*1024)     // 每次擦除 4KB
#define EMPTY_DATA 0xFF
#define MAX_PACKET_SIZE 896
#define MAX_PACKET_SIZE_t 64
#define RECORD_MAGIC 0xA5A55A5A
/** 
  * @brief  GUN CMD BASE ADDR
  */
typedef struct 
{
    uint32_t magic;
    uint16_t length;
    uint16_t counter;
} RECORD_HDR;


/**
  * @brief  next_addr
  * @param  xxx
  * @arg	xxx
  * @retval xxx
  */
static uint32_t next_addr(uint32_t addr, uint32_t len)
{
    addr += len;
    if (addr >= FLASH_BASE_ADDR + FLASH_TOTAL_SIZE)
        addr = FLASH_BASE_ADDR + (addr - (FLASH_BASE_ADDR + FLASH_TOTAL_SIZE));
    return addr;
}

/**
  * @brief  get_last_record_addr
  * @param  xxx
  * @arg	xxx
  * @retval xxx
  */
static uint32_t get_last_record_addr(RECORD_HDR *hdr)
{
    uint32_t addr = FLASH_BASE_ADDR;
    RECORD_HDR tmp;
    uint32_t last_addr = FLASH_BASE_ADDR;

    while (addr < FLASH_BASE_ADDR + FLASH_TOTAL_SIZE)
    {
        IC_W25Qxx_Read_Quad_Output((uint8_t *)&tmp, addr, sizeof(RECORD_HDR));
        if (tmp.magic != RECORD_MAGIC) break;
        if (hdr) *hdr = tmp;
        last_addr = addr;
        addr = next_addr(addr, tmp.length);
    }

    return last_addr;
}

/**
  * @brief  array_save
  * @param  xxx
  * @arg	xxx
  * @retval xxx
  */
int array_save(const void *array, uint16_t array_size)
{
    static uint32_t data_address = 0x000100;

        // 当前扇区边界计算
    uint32_t sector_start = data_address & ~(FLASH_SECTOR_SIZE - 1);
    uint32_t sector_end = sector_start + FLASH_SECTOR_SIZE - 1;
    uint32_t remaining_space = sector_end - data_address + 1;
    /*printf("Addr:%06X, Sector:%06X-%06X, Remain:%u, ArraySize:%u\n", 
        data_address, sector_start, sector_end, remaining_space, array_size);*/
    // 需要跨扇区写入时
    if (array_size > remaining_space || remaining_space == 0) 
    {
        if (remaining_space > 0) 
        {
            IC_W25Qxx_PageProgram_Quad((uint8_t *)array, data_address, remaining_space);
            array = (uint8_t *)array + remaining_space;
            array_size -= remaining_space;
            data_address += remaining_space;
        }

        // 第二阶段：处理剩余数据到新扇区
        uint32_t next_sector = sector_start + FLASH_SECTOR_SIZE;
        if (next_sector >= FLASH_BASE_ADDR + FLASH_TOTAL_SIZE) {
            next_sector = FLASH_BASE_ADDR;
        }
        //printf("2222222222222222222");
        IC_W25Qxx_EraseSector(next_sector);
        data_address = next_sector;
    }

    // 写入数组
    IC_W25Qxx_PageProgram_Quad((uint8_t *)array, data_address, array_size);
    printf("Written to %06x",data_address);
    // update Flash address
    data_address += array_size;
    if (data_address >= FLASH_BASE_ADDR + FLASH_TOTAL_SIZE) {
        data_address = FLASH_BASE_ADDR;  // Flash Address rollback
    }

    return 0;
}

/**
  * @brief  array_load
  * @param  xxx
  * @arg	xxx
  * @retval xxx
  */
int array_load(void *array, uint16_t max_size, uint16_t *real_size, uint16_t *counter)
{
    static uint32_t data_address = 0x000100;

    IC_W25Qxx_Read_Quad_Output((uint8_t *)array, data_address, max_size);
    printf("\r\naddress %06x \r\n",data_address);
    data_address += max_size;
    if (data_address >= FLASH_TOTAL_SIZE) {
        data_address = FLASH_BASE_ADDR;  // Flash Address rollback
    }


    return 0;
}

int array_readDATA_sendSPP(void)
{
    uint8_t buffer[MAX_PACKET_SIZE]; // 准备足够大的缓冲区
    uint8_t buffer_t[MAX_PACKET_SIZE_t]; // 临时的缓冲区
    uint8_t MARKER_COUNT = 3;
    uint32_t write_pos = 0;
    uint16_t consecutive_00 = 0;
    for (int i = 0; i < MAX_PACKET_SIZE; i++)
    {
        buffer[i] = 0;
    }
    
    while(1)
    {
        vTaskDelay(30);
        memset(buffer_t, 0, MAX_PACKET_SIZE_t); 
        uint8_t ret = array_load(buffer_t, sizeof(buffer_t), NULL, NULL);
        for (int i = 0; i < MAX_PACKET_SIZE_t; i++)
        {
           buffer[write_pos++] = buffer_t[i];
        }
        if(sizeof(buffer) >= MAX_PACKET_SIZE)
        {
            spp_send(SPP_DEV,&buffer,sizeof(buffer));
            memset(buffer, 0, MAX_PACKET_SIZE);  // 重置缓冲区
            write_pos = 0;
            vTaskDelay(30);
        }
        printf("ret\r\n");
        for (size_t i = 0; i < 32; i++)
        {
            printf("%02x ",buffer[i]);
            if(buffer[i] == 0xFF) {
                if(++consecutive_00 >= MARKER_COUNT) {
                    spp_send(SPP_DEV,&buffer,sizeof(buffer));
                    return 0; // 成功检测到终止条件
                }
            } else {
                consecutive_00 = 0;
            }
        }
        
    }	

}

uint16_t calc_crc16(const uint8_t *data, size_t len) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 1) {
                crc >>= 1;
                crc ^= 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

 char ExternAppData[3];
 SppState current_stat_pack = STATE_WAITING_IDLE;
int spp_communication_pack(uint8_t *date ,uint8_t p_msg_conn_idx,uint16_t len) 
{
     char AppData[len+1];
     spp_DeviceData_t DeviceData;
    for (size_t i = 0; i < sizeof(AppData); i++)
    {
        AppData[i] = (char*)date[i];
    }

    printf("Received: %.*s\r\n", (int)len, AppData);
    switch (AppData[0])
    {
        case CMD_ACK:
            if (strncmp(AppData, "ACK",3) == 0) {
                printf("Received ACK: Positive acknowledgment\n");
                switch (current_stat_pack) {
                    case STATE_WAITING_ACK_ACK:
                        printf("ACK is response to ACK\r\n");
                        memcpy(ExternAppData, "ACK", 3);
                        current_stat_pack = STATE_WAITING_ACK_ACK;
                        break;
                    case STATE_WAITING_ACK_NAK:
                        printf("ACK is response to NAK\r\n");
                        current_stat_pack = STATE_IDLE;
                        break;
                        
                    case STATE_WAITING_ACK_READY:
                        printf("ACK is response to READY\r\n");
                        current_stat_pack = STATE_IDLE;
                        app_event_task_sppsend();
                        break;
                        
                    default:
                        printf("Unexpected ACK received\r\n");
                }
                current_stat_pack = STATE_WAITING_ACK_ACK;
                // 执行ACK相关逻辑
            }
        break;
        case CMD_NAK:
            if (strncmp(AppData, "NAK",3) == 0) {
                printf("Received NAK: Negative acknowledgment\n");
                current_stat_pack = STATE_WAITING_ACK_NAK;
                // 执行NAK相关逻辑
            }
        break;
        case CMD_READY:
            if (strncmp(AppData, "READY",5) == 0) {
                printf("Received READY: System prepared\n");
                current_stat_pack = STATE_WAITING_ACK_READY;
                memcpy(DeviceData.pkt_data_A, "ACK", 3);
                memcpy(DeviceData.pkt_data_F, "FILESTART:pcm", 13);
                spp_send(SPP_DEV, (uint8_t *)&DeviceData.pkt_data_A, 3);
                spp_send(SPP_DEV, (uint8_t *)&DeviceData.pkt_data_F, 13);
            }
        break;
        default:
            break;
    }

}

int spp_communication_task(void) {
    spp_state_t state = STATE_IDLE;
    uint32_t retry_count = 0; // 重发数据包计数
    uint8_t buffer_t[MAX_PACKET_SIZE_t]; // 临时的缓冲区
    uint8_t MARKER_COUNT = 3; // 结束检测次数
    uint16_t write_pos = 0; // 用于循环存储512个字节
    spp_packet_t buffer; // 数据包
    static uint32_t seq_num = 0x00000001; // 序列号
    TickType_t send_tick = xTaskGetTickCount();
    uint16_t consecutive_00 = 0;
    uint8_t data_end[7] = "FILEEND";
    memset(ExternAppData, 0, sizeof(ExternAppData));

    while(1) {
        vTaskDelay(1);
        switch(state) {
            case STATE_IDLE:
                printf("STATE_IDLE");
                // 填充缓冲区
                memset(buffer_t, 0xFF, sizeof(buffer_t));
                uint8_t ret = array_load(buffer_t, sizeof(buffer_t), NULL, NULL);
                for (int i = 0; i < MAX_PACKET_SIZE_t; i++) {
                    buffer.data[write_pos++] = buffer_t[i];
                }
                
                if(write_pos >= MAX_PACKET_SIZE) {

                    memcpy(buffer.header, "FDATA:", SPP_HEADER_SIZE);
                    buffer.seq_num = seq_num++;
                    buffer.seq_num = swap_uint32(buffer.seq_num);
                    buffer.crc = calc_crc16(&buffer.data,MAX_PACKET_SIZE);
                    TickType_t send_tick = xTaskGetTickCount();
                    state = STATE_SENDING;
                }
                break;
                
            case STATE_SENDING:
                printf("STATE_SENDING");
                //vTaskDelay(5);
                if(spp_send(SPP_DEV, (uint8_t *)&buffer, sizeof(buffer)) == 2) {
                    state = STATE_WAITING_ACK;
                    retry_count = 0;
                } else {
                    state = STATE_ERROR;
                }
                break;
                
            case STATE_WAITING_ACK: {
                int len = sizeof(ExternAppData);
                if(len > 0) {
                    for (size_t i = 0; i < 3; i++)
                    {
                       printf("ACK  %c" ,ExternAppData[i]);
                    }
                    
                    if(strncmp(ExternAppData, "ACK", 3) == 0) {
                        memset(buffer.data, 0, sizeof(buffer));
                        memset(ExternAppData, 0, sizeof(ExternAppData));
                        write_pos = 0;
                        state = STATE_IDLE;
                    } else if(strncmp(ExternAppData, "NAK", 3) == 0) {
                        state = STATE_SENDING;
                        memset(ExternAppData, 0, sizeof(ExternAppData));
                        retry_count++;
                    }
                } else if(retry_count < 8) {
                    // 2000ms超时检测
                    if((xTaskGetTickCount() - send_tick) > pdMS_TO_TICKS(2000)) {
                        state = STATE_SENDING;
                        retry_count++;
                    }
                } else {
                    state = STATE_ERROR;
                }
                break;
            }
                
            case STATE_ERROR:
                printf("STATE_ERROR");
                // 错误处理逻辑
                vTaskDelay(1000);
                state = STATE_IDLE;
                break;
        }
        
        // 终止条件检测（原逻辑保留）
        for (size_t i = 0; i < MAX_PACKET_SIZE_t; i++) {
            printf("%02x ",buffer.data[i]);
            if(buffer.data[i] == 0xFF) {
                if(++consecutive_00 >= MARKER_COUNT) {
                    memcpy(buffer.header, "FDATA:", SPP_HEADER_SIZE);
                    buffer.seq_num = seq_num++;
                    buffer.seq_num = swap_uint32(buffer.seq_num);
                    buffer.crc = calc_crc16(buffer.data,MAX_PACKET_SIZE);
                    spp_send(SPP_DEV, (uint8_t *)&buffer, sizeof(buffer));
                    spp_send(SPP_DEV, (uint8_t *)&data_end, sizeof(data_end));
                    return 0;
                }
            } else {
                consecutive_00 = 0;
            }
        }
    }
}

void app_event_task_sppsend(void)
{
    struct app_task_event *event;

    event = app_task_event_alloc(APP_TASK_SPP_SEND, 0, true);
    if ( event )
    {
        app_task_event_post( event, false );
    }
}
/**
  * @brief  array_get_counter
  * @param  xxx
  * @arg	xxx
  * @retval xxx
  */
uint16_t array_get_counter(void)
{
    RECORD_HDR hdr;
    get_last_record_addr(&hdr);
    return hdr.magic == RECORD_MAGIC ? hdr.counter : 0;
}

/**
  * @brief  get_write_addr
  * @param  xxx
  * @arg	xxx
  * @retval xxx
  */
static uint32_t get_write_addr(void)
{
    RECORD_HDR hdr;
    uint32_t last_addr = get_last_record_addr(&hdr);
    if (hdr.magic != RECORD_MAGIC)
        return FLASH_BASE_ADDR;
    return next_addr(last_addr, hdr.length);
}

/**
  * @brief  array_get_free_space
  * @param  xxx
  * @arg	xxx
  * @retval xxx
  */
uint32_t array_get_free_space(void)
{
    uint32_t write_addr = get_write_addr();

    // 当前扇区的结尾地址
    uint32_t sector_start = (write_addr - FLASH_BASE_ADDR) / FLASH_SECTOR_SIZE * FLASH_SECTOR_SIZE + FLASH_BASE_ADDR;
    uint32_t sector_end   = sector_start + FLASH_SECTOR_SIZE;

    // 当前扇区剩余可用空间
    if (write_addr < sector_end)
        return sector_end - write_addr;
    else
        return 0;
}

/******************* (C) COPYRIGHT 2011SDelectronics *****END OF FILE****/




#if 0
// nor flash write an read
#define DATA_SIZE 32  // 每次写入的数据大小（字节）
#define FLASH_SIZE (128 * 1024 * 1024)  // Flash 总大小
#define END_MARKER 0xFF  // 假设我们用 0xFF 作为数据的结束符

// 定义 PCM 数据缓冲区和索引
uint8_t pcm_audio_data[];
uint32_t pcm_audio_index;

// Flash 存储函数
void store_audio_to_flash(void) {
    static uint32_t data_address = 0x000100;

    if (1) {
        uint8_t data_to_write[DATA_SIZE];

        // copy PCM data
        for (uint32_t i = 0; i < DATA_SIZE; i++) {
            data_to_write[i] = pcm_audio_data[i];
        }

        printf("\r\npcm_audio_data\r\n ");
        for (size_t i = 0; i < 32; i++)
        {
                printf(" %02x ",pcm_audio_data[i]);
        }

        printf("\r\npcm_audio_data\r\n ");
        for (size_t i = 0; i < 32; i++)
        {
                printf("%02x ",data_to_write[i]);
        }
        printf("\r\n ");
        //  Flash write 
        IC_W25Qxx_EraseSector(data_address);
        IC_W25Qxx_PageProgram_Quad(data_to_write, data_address, DATA_SIZE);

        // update Flash address
        data_address += DATA_SIZE;
        if (data_address >= FLASH_SIZE) {
            data_address = 0;  // Flash Address rollback
        }

        // clear PCM data index
        pcm_audio_index = 0;
    }

    //IC_W25Qxx_PowerDown();  // 关闭 Flash 电源
}

// 定义 PCM 数据缓冲区
uint8_t pcm_read_data[ DATA_SIZE ]; // 总共存储的数据缓冲区

// 读取 Flash 中所有有效数据
void read_all_audio_from_flash1(void) {
     uint32_t data_address = 0x000100; // Flash 起始地址
    uint32_t total_pages = FLASH_SIZE / DATA_SIZE;  // 计算需要读取的页数

    // 循环读取每一页的数据
    for (uint32_t page = 0; page < total_pages; page++) {
        uint8_t data_to_read[DATA_SIZE];
        
        // 执行 Flash 读取操作
        IC_W25Qxx_Read_Quad_Output(data_to_read, data_address, DATA_SIZE);
        
        // 检查数据块是否有效
        bool valid_data = false;
        for (uint32_t i = 0; i < DATA_SIZE; i++) {
            if (data_to_read[i] != END_MARKER) {
                valid_data = true;
                break;
            }
        }

        // 如果数据块有效，则存储到 PCM 数据缓冲区
        if (valid_data) {
            for (uint32_t i = 0; i < DATA_SIZE; i++) {
                pcm_read_data[i] = data_to_read[i];
                printf("%02X ",pcm_audio_data[i]);
            }
        } else {
            break;  // 如果读取到无效数据，结束读取
        }

        // if pcm_audio_data size > 128 bty
        /*if(sizeof(pcm_read_data) > 128)
        {

            printf("send SPP date1111");
            for (size_t i = 0; i < 128; i++)
            {
                pcm_read_data[i] = 0;
            }
            
        }*/

        // 更新 Flash 地址
        data_address += DATA_SIZE;
        if (data_address >= FLASH_SIZE) {
            data_address = 0;  // 如果地址超出 Flash 范围，则回绕
        }
    }

    //IC_W25Qxx_PowerDown();  // 关闭 Flash 电源
}
#endif
void read_and_erase_flash(void) {
    uint32_t data_address = 0x000100;  // NOR Flash 的起始地址
    uint8_t read_buffer[256];

    // 唤醒 Flash 存储器
    //IC_W25Qxx_Wakeup();

    IC_W25Qxx_Read_Quad_Output(&read_buffer, data_address, 256);

        //data_address += DATA_SIZE;

        // 读取数据并擦除
    /*while (data_address < (128 * 1024 * 1024)) {
        // 读取 64 字节数据
        IC_W25Qxx_Read_Data(read_buffer, data_address, DATA_SIZE);

        // 数据处理（这里可以根据需要对数据进行处理）
        // 假设数据处理完成后我们擦除当前扇区

        // 擦除当前扇区
        //IC_W25Qxx_EraseSector(data_address);

        // 更新地址
        data_address += DATA_SIZE;
    }*/
    printf("read_buffer\r\n");
    for (size_t i = 0; i < 256; i++)
    {
        printf("%02X ",read_buffer[i]) ;
    }

    /*// 读取数据并擦除
    /hile (data_address < (128 * 1024 * 1024)) {
        // 读取 64 字节数据
        IC_W25Qxx_Read_Data(read_buffer, data_address, DATA_SIZE);

        // 数据处理（这里可以根据需要对数据进行处理）
        // 假设数据处理完成后我们擦除当前扇区

        // 擦除当前扇区
        IC_W25Qxx_EraseSector(data_address);

        // 更新地址
        data_address += DATA_SIZE;
    }*/

    // 完成读取和擦除后，进入省电模式
    //IC_W25Qxx_PowerDown();
}

void app_event_init(void)
{

}