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
#include "app_at.h"
#include "fdb_app.h"
#if LED_CONTROL
#include "app_event_led.h"
#endif
#if BLE_AGREEMENT
#include "spp_api.h"
#include "app_spp_ctl.h"

#if DEVICE_SLEEP
// timer
xTimerHandle sleed_state_timer;
xTimerHandle standby_state_timer;
#endif

#if LED_CONTROL
extern xTimerFlag;
#endif

#define SPP_DEV user_bt_env.dev[user_bt_env.last_active_index].spp_dev
SppState current_stat_pack = STATE_WAITING_IDLE;
RecordState current_record_state = STATE_RECORD_IDLE;

void app_event_task_sppsend(void);
void app_event_loop_send_date(void);
bool wait_for_ack(uint32_t timeout_ms);

Individual_struct shared_flags; 
bool recorder_flag = true;
static bool spp_task_running = false;
#define FLASH_PAGE_SIZE   0x1000
uint32_t data_address = 0x000100;//读取开始地址;
#define MAX_RECORDINGS 5
#define ADDR_SIZE 10
#define FILEEND "FILEEND"

char ExternAppData[3];
 NorFlashOpMode nor_flash_addr1[5] = {0};
static uint8_t saved_data_prefix[7] = {0};

//static TimerHandle_t bt_linkloss_connect_timer = NULL;
uint8_t conn_idx_t;
#pragma pack(push, 1)  // 设置1字节对齐
typedef struct {
    uint8_t data_type;
    uint16_t cmd;
    uint32_t session_id;
} ble_receive_app_date;
#pragma pack(pop) 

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
#endif

/** 
  * @brief  FLASH_PAGE_SIZE
  */

 NorFlashOpMode nor_flash_addr = {
    .nor_flash_read  = 0x000100,
    .nor_flash_write = 0x000100,
    .nor_flash_end = 0x000100,
    .nor_flash_RecordWrite = 0x000100,
};//读写地址初始化;

void init_addresses() 
{
    for (size_t i = 0; i < MAX_RECORDINGS; i++) 
    {
        nor_flash_addr1[i].nor_flash_read = 0;
        nor_flash_addr1[i].nor_flash_write = 0;
        nor_flash_addr1[i].nor_flash_end = 0;
        nor_flash_addr1[i].nor_flash_RecordWrite = 0;
    }
}

spp_SnData_t SN_DATA = {
    .QIF_data = {'Q','I','F',':','0','0','0','0','0','0','0','0','0','0','0','0','1','1','1','1'}
};
/** 
  * @brief  GUN CMD BASE ADDR
  */
typedef struct 
{
    uint32_t magic;
    uint16_t length;
    uint16_t counter;
} RECORD_HDR;


BtStatus event_spp_send(SppDev *dev, uint8_t *data, uint16_t datalen)
{
    // printf("SPP Send Data (len=%u): ", datalen);
    // for (size_t i = 0; i < datalen; i++)
    // {
    //     printf("%02X ", data[i]);  // 使用 %02X 以十六进制格式打印，更常用
    // }
    // printf("\r\n");
    
        // 保存数据的前七个字节
    if (datalen >= 7) {
        memcpy(saved_data_prefix, data, 7);
        
        // 打印保存的前七个字节（可选）
        printf("Saved data prefix: ");
        for (int i = 0; i < 7; i++) {
            printf("%0c ", saved_data_prefix[i]);
        }
        printf("\n");
    }

    uint8_t ret = app_spp_send(dev, data, datalen);
    printf("SPP Send Ret: %u\n", ret);
    return ret;
}



/**
  * @brief  app_event_flash_write
  * @param  xxx
  * @arg	xxx
  * @retval xxx
  */
int app_event_flash_write(const void *array, uint16_t *array_size_ptr)
{

        // 当前扇区边界计算
    uint16_t array_size = *array_size_ptr;
    uint32_t sector_start = nor_flash_addr.nor_flash_write & ~(FLASH_SECTOR_SIZE - 1);
    uint32_t sector_end = sector_start + FLASH_SECTOR_SIZE - 1;
    uint32_t remaining_space = sector_end - nor_flash_addr.nor_flash_write + 1;
    // printf("Addr:%06X, Sector:%06X-%06X, Remain:%u, ArraySize:%u\n", 
    //     data_address, sector_start, sector_end, remaining_space, array_size);
    // 需要跨扇区写入时
    if (array_size >= remaining_space) 
    {
        if (remaining_space > 0) 
        {
            IC_W25Qxx_PageProgram_Quad((uint8_t *)array, nor_flash_addr.nor_flash_write, remaining_space);
            array = (uint8_t *)array + remaining_space;
            array_size -= remaining_space;
            nor_flash_addr.nor_flash_write += remaining_space;
        }

        // 第二阶段：处理剩余数据到新扇区
        uint32_t next_sector = sector_start + FLASH_SECTOR_SIZE;
        if (next_sector >= FLASH_BASE_ADDR + FLASH_TOTAL_SIZE) {
            next_sector = FLASH_BASE_ADDR;
        }
        //printf("2222222222222222222");
        IC_W25Qxx_EraseSector(next_sector);
        nor_flash_addr.nor_flash_write = next_sector;
    }


        // 处理剩余数据，确保不会跨越页边界
    while (array_size > 0) {
        uint32_t current_page_end = (nor_flash_addr.nor_flash_write & ~(PAGE_SIZE - 1)) + PAGE_SIZE;
        uint32_t space_in_page = current_page_end - nor_flash_addr.nor_flash_write;
        uint32_t write_size = (array_size < space_in_page) ? array_size : space_in_page;

        IC_W25Qxx_PageProgram_Quad((uint8_t *)array, nor_flash_addr.nor_flash_write, write_size);
        nor_flash_addr.nor_flash_write += write_size;
        array = (uint8_t *)array + write_size;
        array_size -= write_size;

        // 如果写入跨越了当前页，则更新地址
        if (nor_flash_addr.nor_flash_write >= current_page_end) {
            // 处理页边界情况
            nor_flash_addr.nor_flash_write = current_page_end;
        }
    }

    // 写入数组
    //IC_W25Qxx_PageProgram_Quad((uint8_t *)array, data_address, array_size);
    ///data_address += array_size;
    // printf("Written to %06x",nor_flash_addr.nor_flash_write);
    nor_flash_addr.nor_flash_end = nor_flash_addr.nor_flash_write;
    // update Flash address
    if (nor_flash_addr.nor_flash_write >= FLASH_BASE_ADDR + FLASH_TOTAL_SIZE) {
        nor_flash_addr.nor_flash_write = FLASH_BASE_ADDR;  // Flash Address rollback
    }

    return 0;
}

/**
  * @brief  app_event_flash_read
  * @param  xxx
  * @arg	xxx
  * @retval xxx
  */
int app_event_flash_read(void *array, uint16_t max_size, uint16_t *real_size, uint16_t *counter)
{

    IC_W25Qxx_Read_Quad_Output((uint8_t *)array, nor_flash_addr.nor_flash_read, max_size);
    // printf("\r\naddress %06x \r\n",nor_flash_addr.nor_flash_read);
    nor_flash_addr.nor_flash_read += max_size;
    if (nor_flash_addr.nor_flash_read >= FLASH_TOTAL_SIZE) {
        nor_flash_addr.nor_flash_read = FLASH_BASE_ADDR;  // Flash Address rollback
    }


    return 0;
}

uint32_t app_event_flashaddr_difference(void)
{
    for (size_t i = 0; i < MAX_RECORDINGS; i++)
    {
        if(nor_flash_addr1[i].nor_flash_RecordWrite != 0)
        {
            if(nor_flash_addr1[i].nor_flash_RecordWrite >= nor_flash_addr1[i].nor_flash_end)
            {
                return 0;
            }
            nor_flash_addr.nor_flash_read = nor_flash_addr1[i].nor_flash_RecordWrite;
            nor_flash_addr.nor_flash_end = nor_flash_addr1[i].nor_flash_end;
            return nor_flash_addr1[i].nor_flash_end - nor_flash_addr1[i].nor_flash_RecordWrite;
        }

    };

    // if(nor_flash_addr.nor_flash_RecordWrite >= nor_flash_addr.nor_flash_end)
    // {
    //     return 0;
    // }

    // return nor_flash_addr.nor_flash_end - nor_flash_addr.nor_flash_RecordWrite;
}

uint32_t app_event_dataRound(uint32_t value)
{
    return ((value - 1) / 500 + 1) * 500;
}

int app_event_flash_read_end(void)
{
    if(nor_flash_addr.nor_flash_read >= nor_flash_addr.nor_flash_end)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

uint32_t get_digit_length(int num) {
    if (num == 0) {
        return 1;  
    }

    int length = 0;
    while (num != 0) {
        num /= 10; 
        length++; 
    }
    
    return 13+length;//13为FILESTART:bFR的长度，length是数据的长度；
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


void event_flash_libm_write(uint8_t* value,uint16_t len)
{
    fdb_err_t err;
    err = flashdb_set(FDB_KEY_LIBMO_BASE,value,len);
    printf("flash write state %d\r\n",err);

}

void event_flash_libm_read(uint8_t* value,uint16_t len)
{
    fdb_err_t err;
    err = flashdb_get(FDB_KEY_LIBMO_BASE,value,len);
    printf("flash read state %d\r\n",err);
}

void event_flash_libm_delete(void)
{
    fdb_err_t err;
    err = flashdb_del(FDB_KEY_LIBMO_BASE);
    printf("flash delete state %d\r\n",err);
}

void event_send_recoder_Stopped(void)
{
    uint32_t header_size = get_digit_length(app_event_dataRound(app_event_flashaddr_difference()));
    char header[header_size];
    snprintf(header, sizeof(header), "PREPARE:bFR:%d", app_event_dataRound(app_event_flashaddr_difference()));
    
    // vTaskDelay(50);
    if (app_audio_getrecoder_state() == 0)
    {
        event_spp_send(user_bt_env.dev[user_bt_env.last_active_index].spp_dev
                ,&header, sizeof(header));
    }
    else
    {
        return;
    }
    

}

void remove_address_by_index(size_t index) {
    if (index < MAX_RECORDINGS) 
    {
        nor_flash_addr1[index].nor_flash_read = 0;
        nor_flash_addr1[index].nor_flash_write = 0;
        nor_flash_addr1[index].nor_flash_end = 0;
        nor_flash_addr1[index].nor_flash_RecordWrite = 0;
    }
}

int spp_communication_pack(uint8_t *date ,uint8_t p_msg_conn_idx,uint16_t len) 
{
    BtStatus status;
    char AppData[len+1];
    spp_DeviceData_t DeviceData;
    for (size_t i = 0; i < sizeof(AppData); i++)
    {
        AppData[i] = (char*)date[i];
    }

    printf("Received len %d\r\n",len);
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
                        if (memcmp(saved_data_prefix, FILEEND, strlen(FILEEND)) == 0) {
                            printf("Found FILEEND marker\n");
                            app_event_loop_send_date();
                        }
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
                memcpy(ExternAppData, "NAK", 3);
                current_stat_pack = STATE_WAITING_ACK_NAK;
                // 执行NAK相关逻辑
            }
        break;
        case CMD_READY_REC:
            if(AppData[2] == 'A' ) //READY
            {
                if (strncmp(AppData, "READY",5) == 0) {
                    printf("Received READY: System prepared\n");
                    current_stat_pack = STATE_WAITING_ACK_READY;
                    memcpy(DeviceData.pkt_data_A, "ACK", 3);
                    memcpy(DeviceData.pkt_data_F, "FILESTART:bFR", 13);
                    // vTaskDelay(150);
                    event_spp_send(SPP_DEV, (uint8_t *)&DeviceData.pkt_data_A, 3);
                    vTaskDelay(50);
                    event_spp_send(SPP_DEV, (uint8_t *)&DeviceData.pkt_data_F, 13);
                }
            }
            else //RECORDER
            {
                if(AppData[4] == 1)
                {

#if DEVICE_SLEEP
                    printf("system_prevent_sleep_get %8X \r\n",system_prevent_sleep_get());
#endif
                    spp_task_running = true;
                    
                    if(app_audio_getrecoder_state())
                    {
                        //recoder_stop();
                        memcpy(DeviceData.pkt_data_A, "NAK", 3);
                        // vTaskDelay(100);
                        event_spp_send(SPP_DEV, (uint8_t *)&DeviceData.pkt_data_A, 3);
#if DEVICE_SLEEP
                        //if(system_prevent_sleep_get() == 0)
                        //{
                            //system_prevent_sleep_set(SYSTEM_PREVENT_SLEEP_TYPE_DISABLE);
                            // vTaskDelay(100);
                           // printf("NAK sleep Wakeup \r\n");
                        //}
#endif
                    }
                    else
                    {
                        printf("recoder start %d %C \r\n",AppData[4],AppData[2]);
#if DEVICE_SLEEP
                        // Before starting the recording, check if it is in sleep mode. If so, wake it up
                        if(system_prevent_sleep_get() == 0)
                        {
                            system_prevent_sleep_set(SYSTEM_PREVENT_SLEEP_TYPE_DISABLE);
                            // vTaskDelay(150);
                            spim_demo();//spi init
                            spp_send_init(SPP_DEV);
                            // vTaskDelay(150);
                            printf("ACK sleep Wakeup \r\n");
                        }
                        standby_stop_countdown();
#endif
                        memcpy(DeviceData.pkt_data_A, "ACK", 3);

                        event_spp_send(SPP_DEV, (uint8_t *)&DeviceData.pkt_data_A, 3);
                        if (recorder_flag == false)
                        {
                            uint8_t data_end[7] = "FILEEND";
                            event_spp_send(SPP_DEV, (uint8_t *)&data_end, sizeof(data_end));
                        }

                        recorder_flag = false;
#if LED_CONTROL
                        // Notify LED task to start LED indication
                        if(xTimerFlag)
                        {
                            led_timer_start();
                        }
                        LED_Set_Parameters(LED_RECORDER_ON);
#endif
                        recoder_start(0, NULL, NULL);
                        nor_flash_addr.nor_flash_read = nor_flash_addr.nor_flash_write;
                        nor_flash_addr.nor_flash_RecordWrite = nor_flash_addr.nor_flash_write;

                        current_record_state = STATE_SPP_RECORDING;
                    }
                }
                else
                {
                        //The APP controls the stop and start of the recording
                        spp_task_running = false;
                        if(app_audio_getrecoder_state())
                        {
                            printf("recoder stop %d %C \r\n",AppData[4],AppData[2]);

                            if(nor_flash_addr1[4].nor_flash_RecordWrite != 0)
                            {
                                remove_address_by_index(0);
                                for (size_t j = 0; j < MAX_RECORDINGS - 1; j++) {
                                    nor_flash_addr1[j] = nor_flash_addr1[j + 1];
                                }
                                remove_address_by_index(4);
                            }
                            for (size_t i = 0; i < MAX_RECORDINGS; i++)
                            {
                                if(nor_flash_addr1[i].nor_flash_RecordWrite == 0)
                                {
                                    nor_flash_addr1[i].nor_flash_read        =nor_flash_addr.nor_flash_read;
                                    nor_flash_addr1[i].nor_flash_write       =nor_flash_addr.nor_flash_write;
                                    nor_flash_addr1[i].nor_flash_end         =nor_flash_addr.nor_flash_end;
                                    nor_flash_addr1[i].nor_flash_RecordWrite =nor_flash_addr.nor_flash_RecordWrite;
                                    break;
                                }

                            };


                            memcpy(DeviceData.pkt_data_A, "ACK", 3);
                            // vTaskDelay(150);
                            event_spp_send(SPP_DEV, (uint8_t *)&DeviceData.pkt_data_A, 3);
                            recoder_stop();
                            // vTaskDelay(150);
                            event_send_recoder_Stopped();

                            current_record_state = STATE_RECORD_IDLE;
                        }  
                        else
                        {
                            // vTaskDelay(100);
                            memcpy(DeviceData.pkt_data_A, "ACK", 3);
                            event_spp_send(SPP_DEV, (uint8_t *)&DeviceData.pkt_data_A, 3);
                        }
                }
            }
        break;
        case CMD_CFG:
            if(!recorder_flag)
            {
                memcpy(DeviceData.pkt_data_A, "NAK", 3);
                // vTaskDelay(150);
                status = event_spp_send(SPP_DEV, (uint8_t *)&DeviceData.pkt_data_A, 3);
                printf("spp status %d\r\n",status);
            }
            else
            {
                // if (len >= 5) {
                //     event_flash_libm_write((uint8_t*)&AppData[len-5], 5);
                // }

                memcpy(DeviceData.pkt_data_A, "ACK", 3);
                // vTaskDelay(150);
                status = event_spp_send(SPP_DEV, (uint8_t *)&DeviceData.pkt_data_A, 3);
                printf("spp status %d\r\n",status);

                printf("CFG:\r\n");
                for (size_t i = 4; i < len; i++)
                {
                    printf("%d ",AppData[i]);
                }


                if (AppData[8] >= 0 && AppData[8] <= 8)
                {
                    event_flash_libm_write((uint8_t[]){0, 0, 0, 0, AppData[8]}, 5);
                }

                if (AppData[8] > 10 && AppData[8] < 21)
                {
                    uint8_t mac_address;
                    app_ble_set_device(AppData[8] - 11);
                    mac_address = AppData[8] - 11;
                    flash_erase(QSPI0, 0x190000, 1);
                    flash_write(QSPI0, 0x190000, 1, &mac_address);
                }
                
                printf("\r\n");
            }
            break;
        case CMD_QIF:
            {
                uint8_t value[16];
                flash_read(QSPI0,0x100000, 16,value);
                printf("QIF:\r\n");
                for (size_t i = 0; i < 16; i++)
                {
                    printf("%d ",value[i]);
                    SN_DATA.QIF_data[4+i] = value[i];
                }
                printf("\r\n");
                // printf("SN_DATA:\r\n");
                // for (size_t i = 0; i < 20; i++)
                // {
                //     printf("%2x ",SN_DATA.QIF_data[i]);
                // }
                // printf("\r\n");
                vTaskDelay(150);
                event_spp_send(SPP_DEV, (uint8_t *)&SN_DATA.QIF_data, sizeof(SN_DATA.QIF_data));
                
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
    uint32_t seq_num = 0x00000001; // 序列号
    TickType_t send_tick = xTaskGetTickCount();
    uint16_t consecutive_00 = 0;
    uint8_t data_end[7] = "FILEEND";
    memset(ExternAppData, 0, sizeof(ExternAppData));
    printf("buffer size %d\r\n",app_event_flashaddr_difference());
    printf("dataRound size %d\r\n",    app_event_dataRound(app_event_flashaddr_difference()));

    while(1) {
        vTaskDelay(1);
        switch(state) {
            case STATE_IDLE:
                // printf("STATE_IDLE\r\n");
                // 填充缓冲区
                memset(buffer_t, 0xFF, sizeof(buffer_t));
                uint8_t ret = app_event_flash_read(buffer_t, sizeof(buffer_t), NULL, NULL);
                for (int i = 0; i < MAX_PACKET_SIZE_t; i++) {
                    buffer.data[write_pos] = buffer_t[i];
                    // printf("%02x ",buffer.data[write_pos]);
                    write_pos++;
                }
                
                if(write_pos >= MAX_PACKET_SIZE) {

                    memcpy(buffer.header, "FDATA:", SPP_HEADER_SIZE);
                    buffer.seq_num = seq_num++;
                    buffer.seq_num = swap_uint32(buffer.seq_num);
                    buffer.crc = calc_crc16(buffer.data,MAX_PACKET_SIZE);
                    printf("STATE_IDLE data tail  crc check %04x \r\n ",buffer.crc);
                    TickType_t send_tick = xTaskGetTickCount();
                    state = STATE_SENDING;
                }
                break;
                
            case STATE_SENDING:
                printf("STATE_SENDING\r\n");
                // vTaskDelay(100);
                if (spp_task_running)
                {
                    /* code */
                    return 0;
                }
                
                if(event_spp_send(SPP_DEV, (uint8_t *)&buffer, sizeof(buffer)) == 2) {
                    state = STATE_WAITING_ACK;
                    // retry_count = 0;
                } else {
                    state = STATE_ERROR;
                }
                break;
                
            case STATE_WAITING_ACK: {
                //int len = sizeof(ExternAppData);
                if(retry_count < 8) {
                    printf("ExternAppData %s \r\n", ExternAppData);
                    if(strncmp(ExternAppData, "ACK", 3) == 0) {
                        memset(buffer.data, 0, sizeof(buffer));
                        memset(ExternAppData, 0, sizeof(ExternAppData));
                        write_pos = 0;
                        retry_count = 0;
                        state = STATE_IDLE;
                    } else if(strncmp(ExternAppData, "NAK", 3) == 0) {
                        state = STATE_SENDING;
                        memset(buffer.data, 0, sizeof(buffer));
                        memset(ExternAppData, 0, sizeof(ExternAppData));
                        printf("Resend\r\n");
                        retry_count++;
                    }
                    else
                    {
                        retry_count++;
                        vTaskDelay(50);
                        state = STATE_WAITING_ACK;
                    }
                } else if(retry_count >= 8) {
                    printf("retry_count > 8\r\n");
                    // 2000ms超时检测
                    state = STATE_ERROR;
                    retry_count =0;
                    
                } 
                break;
            }
                
            case STATE_ERROR:
                if((retry_count < 8) && (user_bt_get_state(0) == 3))
                {
                    // 发送失败重发机制
                    printf("\r\nSTATE_ERROR\r\n");
                    memcpy(buffer.header, "FDATA:", SPP_HEADER_SIZE);
                    buffer.seq_num = seq_num++;
                    buffer.seq_num = swap_uint32(buffer.seq_num);
                    buffer.crc = calc_crc16(buffer.data,MAX_PACKET_SIZE);
                    printf("data tail  crc check %04x \r\n ",buffer.crc);
                    event_spp_send(SPP_DEV, (uint8_t *)&buffer, sizeof(buffer));
                    // vTaskDelay(100);
                    event_spp_send(SPP_DEV, (uint8_t *)&data_end, sizeof(data_end));


                    retry_count++;
                    uint32_t header_size = get_digit_length(app_event_dataRound(app_event_flashaddr_difference()));
                    char header[header_size];
                    snprintf(header, sizeof(header), "PREPARE:bFR:%d", app_event_dataRound(app_event_flashaddr_difference()));
                    
                    nor_flash_addr.nor_flash_read = nor_flash_addr.nor_flash_RecordWrite;
                    // vTaskDelay(50);
                    event_spp_send(user_bt_env.dev[user_bt_env.last_active_index].spp_dev
                            ,&header, sizeof(header));

                }
                else
                {

#if DEVICE_SLEEP
                    standby_start_countdown();
#if LED_CONTROL
                    if(PMU_Battery_get_charge_state())
                    {
                        LED_Set_Parameters(LED_CHARGE_ONN);
                    }
                    else
                    {
                        LED_Set_Parameters(LED_RECORDER_OFF);
                    }
#endif
#endif
                        return 0;
                }
                break;
        }
        
            if(app_event_flash_read_end() && !spp_task_running) {               
                    printf("state %d \r\n",state);
                    if(state == STATE_SENDING)
                    {
                        event_spp_send(SPP_DEV, (uint8_t *)&buffer, sizeof(buffer));
                        // 等待ACK确认（200ms超时）
                        if (wait_for_ack(200)) {
                            printf("ACK received, sending data_end\r\n");
                        } else {
                            printf("Timeout waiting for ACK, sending data_end anyway\r\n");
                        }  
                        event_spp_send(SPP_DEV, (uint8_t *)&data_end, sizeof(data_end));
#if LED_CONTROL
#if GHARGE_CONTROL
                        if(PMU_Battery_get_charge_state())
                        {
                            LED_Set_Parameters(LED_CHARGE_ONN);
                        }
                        else
                        {
                            LED_Set_Parameters(LED_RECORDER_OFF);
                        }
#else
                            LED_Set_Parameters(LED_RECORDER_OFF);
#endif
#endif                  
                        return 0;
                    }
                    memcpy(buffer.header, "FDATA:", SPP_HEADER_SIZE);
                    buffer.seq_num = seq_num++;
                    buffer.seq_num = swap_uint32(buffer.seq_num);
                    buffer.crc = calc_crc16(buffer.data,MAX_PACKET_SIZE);
                    printf("data tail  crc check %04x \r\n ",buffer.crc);
                    event_spp_send(SPP_DEV, (uint8_t *)&buffer, sizeof(buffer));
                    // 等待ACK确认（500ms超时）
                    if (wait_for_ack(200)) {
                        printf("ACK received, sending data_end\r\n");
                    } else {
                        printf("Timeout waiting for ACK, sending data_end anyway\r\n");
                    }                    
                    event_spp_send(SPP_DEV, (uint8_t *)&data_end, sizeof(data_end));
#if LED_CONTROL
#if GHARGE_CONTROL
                    if(PMU_Battery_get_charge_state())
                    {
                        LED_Set_Parameters(LED_CHARGE_ONN);
                    }
                    else
                    {
                        LED_Set_Parameters(LED_RECORDER_OFF);
                    }
#else
                    LED_Set_Parameters(LED_RECORDER_OFF);
#endif
#endif                  
                    return 0;
            }

    }
}

// 等待ACK的函数
bool wait_for_ack(uint32_t timeout_ms) 
{
    uint32_t timeout_count = 0;
    const uint32_t max_timeout = timeout_ms / 10; // 转换为50ms的次数
    
    while (timeout_count < max_timeout) {
        vTaskDelay(10);
        
        if (strncmp(ExternAppData, "ACK", 3) == 0) {
            return true;
        }
        
        timeout_count++;
    }
    
    return false;
}

void app_event_loop_send_date(void)
{
    if(app_audio_getrecoder_state() == 0)
    {
        // Delete the address starting from index 1 and move it forward
        remove_address_by_index(0);
        // Move the subsequent address forward
        if(nor_flash_addr1[1].nor_flash_RecordWrite != 0)
        {
            for (size_t j = 0; j < MAX_RECORDINGS - 1; j++) {
                nor_flash_addr1[j] = nor_flash_addr1[j + 1];
            }
            remove_address_by_index(4);

            for (size_t i = 0; i < MAX_RECORDINGS; i++)
            {
                printf("RecordWrite2222222222:%12X\r\n",nor_flash_addr1[i].nor_flash_RecordWrite);
            }
            event_send_recoder_Stopped();
        }
        else
        {
#if DEVICE_SLEEP
            standby_start_countdown();
            recorder_flag = true;
#endif
        }
    }
    // Reset record flag
}

int app_event_get_record_state(void)
{
    return recorder_flag;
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

/******************* (C) COPYRIGHT 2011SDelectronics *****END OF FILE****/

#if DEVICE_SLEEP
/// @brief 
/// @param xTimer 
// Sleep Timer Handler
static void app_event_sleed_timer_handler( TimerHandle_t xTimer)
{
    printf("sleed_start\r\n");
    app_ble_stop_advertising(0);
    bt_exit_pairing();
    led_timer_stop();

#if ADC_BATTERY_CONVERSION
    adc_timer_stop();
#endif
}

void sleed_start_countdown(void)
{
        return;//disable sleep function
#if GHARGE_CONTROL
    if(PMU_Battery_get_charge_state() && adc_get_current_battery() < 100 /*|| app_ble_conn_state()*/)
    {
        printf("charge state ,not enter sleep countdown\r\n");
        return;
    }
#endif
    printf("sleed_start_countdown\r\n");
    xTimerChangePeriod(sleed_state_timer, 300000,0);
    xTimerStart(sleed_state_timer,0);
}

void sleed_stop_countdown(void)
{
    printf("sleed_stop_countdown\r\n");
    xTimerStop(sleed_state_timer,0);
}

// Standby Timer Handler
static void app_event_standby_timer_handler( TimerHandle_t xTimer)
{
    system_prevent_sleep_clear(SYSTEM_PREVENT_SLEEP_TYPE_DISABLE);
    printf("standby_start\r\n");
}

void standby_start_countdown(void)
{        //return;
#if GHARGE_CONTROL
    if(PMU_Battery_get_charge_state() && adc_get_current_battery() < 100 /*|| app_ble_conn_state()*/)
    {
        printf("charge state ,not enter standby countdown\r\n");
        return;
    }
#endif
    printf("standby_start_countdown\r\n");
    xTimerChangePeriod(standby_state_timer, 20000,0);
    xTimerStart(standby_state_timer,0);
}

void standby_stop_countdown(void)
{
    printf("standby_stop_countdown\r\n");
    xTimerStop(standby_state_timer,0);
}

void bt_pairing(void)
{
        BtAccessModeInfo access_mode_nc = {
        .inqInterval = 0x800,
        .inqWindow = 0x12,
        .pageInterval = 0x800,
        .pageWindow = 0x12,
    };
    bt_enter_pairing(BAM_GENERAL_ACCESSIBLE, &access_mode_nc);
}

/**
 * @brief 上位机中断触发录音控制函数
 * 
 * 该函数根据PP6引脚状态控制录音的开始和停止。
 * PP6引脚高电平：开始录音；PP6引脚低电平：停止录音。
 * 
 * @param 无
 * @return 无
 */
void app_event_interrupt_recorder(void)
{
    printf("app_event_interrupt_recorder11:%d\r\n",pmu_get_pin_value(PMU_PIN_6));
    if(pmu_get_pin_value(PMU_PIN_6)) 
    {
        if(app_audio_getrecoder_state())
        {
            printf("Recording is underway.\r\n");
        }
        else
        {
            spp_task_running = true;
            current_record_state = STATE_GPIO_RECORDING;

            if(system_prevent_sleep_get() == 0)
            {
                system_prevent_sleep_set(SYSTEM_PREVENT_SLEEP_TYPE_DISABLE);
                // vTaskDelay(150);
                spim_demo();//spi init
                spp_send_init(SPP_DEV);
                // vTaskDelay(150);
                printf("ACK sleep Wakeup \r\n");
            }
            standby_stop_countdown();

            if (recorder_flag == false)
            {
                printf("app_event_interrupt_recorder22:%d\r\n",recorder_flag);
                uint8_t data_end[7] = "FILEEND";
                event_spp_send(SPP_DEV, (uint8_t *)&data_end, sizeof(data_end));
            }
            recorder_flag = false;
            recoder_start(0, NULL, NULL);
            nor_flash_addr.nor_flash_read = nor_flash_addr.nor_flash_write;
            nor_flash_addr.nor_flash_RecordWrite = nor_flash_addr.nor_flash_write;

        }


    }
    else 
    {
        if (current_record_state == STATE_GPIO_RECORDING)
        {
            spp_task_running = false;
            if(app_audio_getrecoder_state())
            {

                if(nor_flash_addr1[4].nor_flash_RecordWrite != 0)
                {
                    remove_address_by_index(0);
                    for (size_t j = 0; j < MAX_RECORDINGS - 1; j++) {
                        nor_flash_addr1[j] = nor_flash_addr1[j + 1];
                    }
                    remove_address_by_index(4);
                }
                for (size_t i = 0; i < MAX_RECORDINGS; i++)
                {
                    if(nor_flash_addr1[i].nor_flash_RecordWrite == 0)
                    {
                        nor_flash_addr1[i].nor_flash_read        =nor_flash_addr.nor_flash_read;
                        nor_flash_addr1[i].nor_flash_write       =nor_flash_addr.nor_flash_write;
                        nor_flash_addr1[i].nor_flash_end         =nor_flash_addr.nor_flash_end;
                        nor_flash_addr1[i].nor_flash_RecordWrite =nor_flash_addr.nor_flash_RecordWrite;
                        break;
                    }

                };

                recoder_stop();
                current_record_state = STATE_RECORD_IDLE;

                if(user_bt_get_state(0) == 3)
                {
                    uint32_t header_size = get_digit_length(app_event_dataRound(app_event_flashaddr_difference()));
                    char header[header_size];
                    snprintf(header, sizeof(header), "PREPARE:bFR:%d", app_event_dataRound(app_event_flashaddr_difference()));

                    memcpy(saved_data_prefix, header, 7);
                    spp_send(user_bt_env.dev[user_bt_env.last_active_index].spp_dev
                            ,&header, sizeof(header));
                }
                else
                {
                    standby_start_countdown();
                }
            }  
        }
    }
}




void app_event_task(uint8_t event_type)
{
    struct app_task_event *event;

    event = app_task_event_alloc(event_type, 0, false);
    if ( event )
    {
        app_task_event_post_battery( event, false );
    }
}



void app_event_init(void)
{
    init_addresses();
    sleed_state_timer = xTimerCreate("sleed_state_timer",  10000 , pdFALSE, NULL, app_event_sleed_timer_handler);
    standby_state_timer = xTimerCreate("standby_state_timer",  1000 , pdFALSE, NULL, app_event_standby_timer_handler);

    //event_flash_libm_write((uint8_t[]){5, 5, 5, 5, 5}, 5);
    spp_send_init(SPP_DEV);
    
}
#endif
#endif