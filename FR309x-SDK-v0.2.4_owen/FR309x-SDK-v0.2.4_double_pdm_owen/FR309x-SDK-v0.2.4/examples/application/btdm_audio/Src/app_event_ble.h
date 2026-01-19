#ifndef __APP_EVENT_BLE__
#define __APP_EVENT_BLE__

// 状态机状态定义
typedef enum {
    RX_STATE_IDLE,          // 空闲状态，等待新数据包
    RX_STATE_HEADER1,       // 接收校验码第一字节
    RX_STATE_HEADER2,       // 接收校验码第二字节
    RX_STATE_PACKET_TYPE,  // 接收包类型
    RX_STATE_DESCRIPTOR,   // 接收描述符
    RX_STATE_SEQ1,         // 接收序列号第一字节
    RX_STATE_SEQ2,         // 接收序列号第二字节
    RX_STATE_SEQ3,         // 接收序列号第三字节
    RX_STATE_SEQ4,         // 接收序列号第四字节
    RX_STATE_LENGTH1,      // 接收数据长度第一字节
    RX_STATE_LENGTH2,      // 接收数据长度第二字节
    RX_STATE_DATA,         // 接收数据内容
    RX_STATE_COMPLETE      // 数据包接收完成状态
} rx_state_t;

// 数据包结构定义
typedef struct {
    uint8_t checksum[2];    // 校验码 (2字节)
    uint8_t packet_type;    // 包类型
    uint8_t descriptor;     // 描述符
    uint32_t sequence;      // 序列号 (4字节)
    uint16_t data_length;   // 数据长度
    uint8_t *data;          // 数据内容指针
} auth_packet_t;

// 接收缓冲区状态机结构
typedef struct {
    rx_state_t state;       // 当前状态
    uint8_t *buffer;        // 接收缓冲区
    uint16_t buffer_size;   // 缓冲区大小
    uint16_t received_len;  // 已接收的数据长度
    uint16_t expected_len;  // 期望接收的数据长度
    auth_packet_t packet;   // 当前数据包
    uint16_t packet_count;  // 接收到的数据包计数
} rx_state_machine_t;

// 在文件开头添加设备上报数据结构
typedef struct {
    uint32_t system_time;      // BYTE1-4: u32格式系统时间
    uint32_t helmet_features;  // BYTE5-8: 头盔相关功能
    uint8_t voice_event;       // BYTE9: 离线语音事件
} device_report_data_t;


void process_received_data(uint8_t *write_buf, uint16_t len, uint16_t att_idx);
void print_system_time(void);
#endif