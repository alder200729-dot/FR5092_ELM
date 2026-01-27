#ifndef _APP_SPP_CTL_H_
#define _APP_SPP_CTL_H_

// 发送数据结构
typedef struct {
    uint8_t *data;
    uint16_t length;
} SppSendItem;

// 固定发送间隔：30ms
#define SPP_SEND_INTERVAL_MS 30

void spp_send_init(SppDev *dev);
BtStatus app_spp_send(SppDev *dev, uint8_t *data, uint16_t datalen);

#endif  // _APP_SPP_CTL_H_
