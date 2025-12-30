#include <string.h>
#include "FreeRTOS.h"
#include "timers.h"
#include "fr30xx.h"
#include "app_config.h"
#include "simple_gatt_service.h"
#include "me_api.h" // 用于ME_ReadLocalBdAddr函数
#include "bt_types.h" // 用于BD_ADDR类型
#include "driver_pmu_rtc.h" // 用于RTC相关函数

#include "app_event_ble.h"

// 协议常量定义
#define PACKET_TYPE_TIME_SYNC             0x01    // 认证包类型
#define PACKET_TYPE_APPLY_AUTH        0x02    // 认证包类型
#define PACKET_TYPE_VERIFY_AUTH        0x03    // 认证包类型
#define DESCRIPTOR_APP_SEND          0x00    // APP发送描述符
#define DESCRIPTOR_DEV_REPLY_SUCCESS 0x00  // 设备回复成功
#define DESCRIPTOR_DEV_REPLY_FAIL    0x01  // 设备回复操作失败
#define DESCRIPTOR_DEV_REPLY_BUSY    0x02  // 设备回复失败
#define AUTH_DATA_LENGTH             0x29   // 0x29 = 41字节
#define REPLY_DATA_LENGTH            0x02   // 0x02 = 2字节
#define MAX_PACKET_SIZE              64     // 最大数据包大小

/**
 * @brief 计算校验码
 * 
 * @param data 数据指针
 * @param len 数据长度
 * @return uint16_t 计算出的校验码
 */
uint16_t calculate_checksum(const uint8_t *data, size_t len) {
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



/**
 * @brief 通用发送数据包回复函数
 * 
 * @param packet_type 包类型
 * @param sequence 序列号
 * @param descriptor 描述符
 * @param data 数据内容指针
 * @param data_length 数据长度
 */
void send_packet_reply(uint8_t packet_type, uint32_t sequence, uint8_t descriptor, 
                      uint8_t *data, uint16_t data_length)
{
    // 计算总长度：校验码(2) + 包类型(1) + 描述符(1) + 序列号(4) + 长度(2) + 数据
    uint16_t total_length = 10 + data_length;
    uint8_t reply_buffer[MAX_PACKET_SIZE]; // 使用最大包大小
    
    // 构建临时缓冲区用于计算校验和
    uint8_t temp_buffer[8 + data_length]; // 包类型到数据
    temp_buffer[0] = packet_type;
    temp_buffer[1] = descriptor;
    temp_buffer[2] = (uint8_t)(sequence & 0xFF);
    temp_buffer[3] = (uint8_t)((sequence >> 8) & 0xFF);
    temp_buffer[4] = (uint8_t)((sequence >> 16) & 0xFF);
    temp_buffer[5] = (uint8_t)((sequence >> 24) & 0xFF);
    temp_buffer[6] = (uint8_t)(data_length & 0xFF);
    temp_buffer[7] = (uint8_t)((data_length >> 8) & 0xFF);
    
    // 复制数据内容
    if (data_length > 0 && data != NULL) {
        memcpy(&temp_buffer[8], data, data_length);
    }
    
    // 计算校验和
    uint16_t checksum = calculate_checksum(temp_buffer, 8 + data_length);
    
    // 填充回复缓冲区
    reply_buffer[0] = (uint8_t)(checksum & 0xFF);
    reply_buffer[1] = (uint8_t)((checksum >> 8) & 0xFF);
    reply_buffer[2] = packet_type;
    reply_buffer[3] = descriptor;
    reply_buffer[4] = (uint8_t)(sequence & 0xFF);
    reply_buffer[5] = (uint8_t)((sequence >> 8) & 0xFF);
    reply_buffer[6] = (uint8_t)((sequence >> 16) & 0xFF);
    reply_buffer[7] = (uint8_t)((sequence >> 24) & 0xFF);
    reply_buffer[8] = (uint8_t)(data_length & 0xFF);
    reply_buffer[9] = (uint8_t)((data_length >> 8) & 0xFF);
    
    // 复制数据内容
    if (data_length > 0 && data != NULL) {
        memcpy(&reply_buffer[10], data, data_length);
    }
    
    // 发送回复
    Send_Data2App_notificate(SP_IDX_CHAR4_VALUE, reply_buffer, total_length);
    
    printf("Sent packet reply: Type=0x%02X, Descriptor=0x%02X, DataLength=%d\r\n", 
           packet_type, descriptor, data_length);
}

/**
 * @brief 获取当前状态机状态
 * 
 * @return rx_state_t 当前状态
 */
// rx_state_t get_rx_state(void)
// {
//     return g_rx_state_machine.state;
// }

bool set_system_time(uint32_t timestamp)
{
    // 将时间戳转换为RTC计数值
    // RTC计数值 = 时间戳 × LPRC时钟频率
    uint32_t rtc_count = timestamp * system_get_LPRCCLK();
    
    // 更新RTC计数器
    rtc_CountUpdate(rtc_count);
    
    printf("System time updated to: %u seconds\r\n", timestamp);
    
    return true;
}

// 添加获取BLE MAC地址的函数
void get_ble_mac_address(uint8_t *mac_addr)
{
    BD_ADDR local_addr;
    
    // 尝试读取本地蓝牙地址
    if (ME_ReadLocalBdAddr(&local_addr) == BT_STATUS_SUCCESS) {
        // 成功读取地址，复制到输出缓冲区
        memcpy(mac_addr, local_addr.A, 6);
    } else {
        // 读取失败，使用备用方法获取唯一ID
        uint8_t id_length = 6;
        system_get_unique_ID(mac_addr, &id_length);
    }
}

/**
 * @brief 处理认证逻辑
 * 
 * @param id 身份ID
 * @param auth_code 授权码
 * @param verify_code 鉴权码
 * @return bool 认证结果
 */
bool process_authentication(uint8_t id, uint8_t *auth_code, uint8_t *verify_code)
{
    // 这里实现您的认证逻辑
    // 示例：简单的ID和授权码检查
    
    printf("Processing authentication for ID: 0x%02X\r\n", id);
    
    // 示例：检查ID是否在有效范围内
    if (id < 0x01 || id > 0x0F) {
        printf("Invalid ID\r\n");
        return false;
    }
    
    // 示例：检查授权码
    uint8_t ble_mac[6];
    get_ble_mac_address(ble_mac);
    uint8_t expected_auth_code[8];
    memcpy(expected_auth_code, ble_mac, 6);
    expected_auth_code[6] = 0x00;
    expected_auth_code[7] = 0x00;

    if (memcmp(auth_code, expected_auth_code, 8) != 0) {
        printf("Invalid authorization code\r\n");
        return false;
    }
    
    uint8_t key[] = {0x3B, 0x15, 0x74, 0x6B, 0x24, 0x16, 0xE2, 0xAD};

    uint8_t digest[32];
    hmac_sha256(key, sizeof(key), expected_auth_code, strlen((char *)expected_auth_code), digest);
    printf("HMAC-SHA256: ");
    for (size_t i = 0; i < 32; ++i) {
        printf("%02X", digest[i]);
    }
    printf("\r\n");

    // 示例：检查鉴权码
    if (memcmp(verify_code, digest, 32) != 0) {
        printf("Invalid verification code\r\n");
        return false;
    }
    
    printf("Authentication successful\r\n");
    return true;
}

/**
 * @brief 处理完整的数据包
 * 
 * @param packet 数据包指针
 * @param data 数据内容指针
 */
void handle_complete_packet(auth_packet_t *packet, uint8_t *data)
{
    printf("Processing complete packet:\n");
    printf("  Type: 0x%02X\n", packet->packet_type);
    printf("  Descriptor: 0x%02X\n", packet->descriptor);
    printf("  Sequence: %u\n", packet->sequence);
    printf("  Data Length: %d\r\n", packet->data_length);
    
    switch(packet->packet_type)
    {
        case PACKET_TYPE_TIME_SYNC:
            // 处理授时指令
            if (packet->descriptor == DESCRIPTOR_APP_SEND) {
                // 解析系统时间
                uint32_t system_time = (uint32_t)data[0] |
                                     (uint32_t)data[1] << 8 |
                                     (uint32_t)data[2] << 16 |
                                     (uint32_t)data[3] << 24;
                
                printf("System time: %u\r\n", system_time);
                
                // 处理授时
                bool result = set_system_time(system_time);
                
                packet->descriptor = result ? DESCRIPTOR_DEV_REPLY_SUCCESS : DESCRIPTOR_DEV_REPLY_BUSY;
                // 发送回复
                send_packet_reply(packet->packet_type,packet->sequence, packet->descriptor,
                                    NULL,NULL);
            }
            break;
        case PACKET_TYPE_APPLY_AUTH:
            // 处理申请授权码指令
            if (packet->descriptor == DESCRIPTOR_APP_SEND) {
                // 生成随机授权码
                // 获取BLE的MAC地址
                uint8_t ble_mac[6];
                get_ble_mac_address(ble_mac);
                
                // 创建8字节的授权码，前6字节是BLE MAC地址，后2字节填充0
                uint8_t auth_code[8];
                memcpy(auth_code, ble_mac, 6);
                auth_code[6] = 0x00;
                auth_code[7] = 0x00;

                // 发送回复
                send_packet_reply(packet->packet_type,packet->sequence, DESCRIPTOR_DEV_REPLY_SUCCESS,
                                    &auth_code[0],sizeof(auth_code));
                }
            break;
        case PACKET_TYPE_VERIFY_AUTH:
            // 处理下发鉴权码指令
            if (packet->descriptor == DESCRIPTOR_APP_SEND ) {
                // 解析数据
                uint8_t id = data[0];  // 身份ID
                uint8_t auth_code[8];  // 授权码
                uint8_t verify_code[32];  // 鉴权码
                
                memcpy(auth_code, &data[1], 8);
                memcpy(verify_code, &data[9], 32);
                
                printf("ID: 0x%02X\n", id);
                printf("Auth Code: ");
                for (int i = 0; i < 8; i++) {
                    printf("%02X ", auth_code[i]);
                }
                printf("\r\n");
                
                // 处理鉴权
                bool result = process_authentication(id, auth_code, verify_code);
                
                packet->descriptor = result ? DESCRIPTOR_DEV_REPLY_SUCCESS : DESCRIPTOR_DEV_REPLY_BUSY;
                // 发送回复
                send_packet_reply(packet->packet_type,packet->sequence, packet->descriptor,
                                    NULL,NULL);
            }
            break;
        default:
            break;
    }   

}


/**
 * @brief 处理接收到的数据
 * 
 * @param write_buf 接收到的数据缓冲区
 * @param len 数据长度
 * @param att_idx 特征值索引
 */
void process_received_data(uint8_t *write_buf, uint16_t len, uint16_t att_idx)
{
    // 只处理特定特征值的数据
    if (att_idx != SP_IDX_CHAR4_VALUE) {
        return;
    }
    auth_packet_t date_packet;

    date_packet.checksum[0] = write_buf[0];
    date_packet.checksum[1] = write_buf[1];
    date_packet.packet_type = write_buf[2];
    date_packet.descriptor  = write_buf[3];
    date_packet.sequence    = (uint32_t)write_buf[4] << 24 |
                              (uint32_t)write_buf[5] << 16 |
                              (uint32_t)write_buf[6] << 8  |
                              (uint32_t)write_buf[7];
    date_packet.data_length = (uint16_t)write_buf[8] << 8  |
                              (uint16_t)write_buf[9];
    date_packet.data        = &write_buf[10];

    uint8_t temp_buffer[MAX_PACKET_SIZE + 7]; // 包类型到数据
    temp_buffer[0] = date_packet.packet_type;
    temp_buffer[1] = date_packet.descriptor;
    temp_buffer[2] = (uint8_t)(date_packet.sequence & 0xFF);
    temp_buffer[3] = (uint8_t)((date_packet.sequence >> 8) & 0xFF);
    temp_buffer[4] = (uint8_t)((date_packet.sequence >> 16) & 0xFF);
    temp_buffer[5] = (uint8_t)((date_packet.sequence >> 24) & 0xFF);
    temp_buffer[6] = (uint8_t)(date_packet.data_length & 0xFF);
    temp_buffer[7] = (uint8_t)((date_packet.data_length >> 8) & 0xFF);
    if (date_packet.data_length > 0) {
        memcpy(&temp_buffer[8], date_packet.data, date_packet.data_length);
    }

    // 计算校验和
    uint16_t calculated_checksum = calculate_checksum(temp_buffer, 8 + date_packet.data_length);
    uint16_t received_checksum = (date_packet.checksum[1] << 8) | date_packet.checksum[0];
    
    if (1/*calculated_checksum == received_checksum*/) {
        
        // 处理完整的数据包
        handle_complete_packet(&date_packet, date_packet.data);
        
    } else {
            // 出现校验错误时，返回报错信息给APP;
        printf("Checksum error! Expected: 0x%04X, Received: 0x%04X\r\n", 
                calculated_checksum, received_checksum);
        send_packet_reply(date_packet.packet_type,date_packet.sequence, DESCRIPTOR_DEV_REPLY_BUSY,
                            NULL,NULL);
    }

}

