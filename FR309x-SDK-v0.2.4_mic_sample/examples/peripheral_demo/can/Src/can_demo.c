/*
  ******************************************************************************
  * @file    can_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   CAN module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "can_demo.h"

CAN_HandleTypeDef CAN1_Handle;

uint32_t Can1Buffer[4352];

uint8_t TxBuffer[8];
uint8_t RxBuffer[256];

struct_CANRxHeaderDef_t CANRxHeader;

 /************************************************************************************
 * @fn      can_demo
 *
 * @brief   can demo
 */
void can_demo(void)
{
    __SYSTEM_MCAN1_CLK_ENABLE();

    /* CAN init */
    CAN1_Handle.CANx = CAN1;
    CAN1_Handle.Init.AutoRetransmission = CAN_FUNC_ENABLE;
    CAN1_Handle.Init.BusMonitorMode = 0;
    CAN1_Handle.Init.Prescaler     = 24;    // 24M/24=1M  bit rate = 1M/40+7+1+1+1 = 20K
    CAN1_Handle.Init.SyncJumpWidth = 3;
    CAN1_Handle.Init.TimeSeg1      = 40;
    CAN1_Handle.Init.TimeSeg2      = 7;
    can_init(&CAN1_Handle);
    /* CAN Message RAM config */
    CAN1_Handle.RAMConfig.StartAddress = (uint32_t)Can1Buffer;
    CAN1_Handle.RAMConfig.StandardIDFilterNums = 128;
    CAN1_Handle.RAMConfig.ExtendedIDFilterNums = 64;
    CAN1_Handle.RAMConfig.TxQueueNums  = 32;
    CAN1_Handle.RAMConfig.RxFIFO0Nums  = 64;
    CAN1_Handle.RAMConfig.RxFIFO1Nums  = 64;
    CAN1_Handle.RAMConfig.RxBufferNums = 64;
    can_message_ram_init(&CAN1_Handle);
    
    /* Tx tset */
    printf("CAN send message teset\r\n");

    TxBuffer[0] = 0xA1;
    TxBuffer[1] = 0xA2;
    TxBuffer[2] = 0xA3;
    TxBuffer[3] = 0xA4;
    TxBuffer[4] = 0xA5;
    TxBuffer[5] = 0xA6;
    TxBuffer[6] = 0xA7;
    TxBuffer[7] = 0xA8;
    
    struct_CANTxHeaderDef_t TxHeader;
    TxHeader.DLC = 8;
    TxHeader.IdType     = CAN_ID_STANDARD;
    TxHeader.FrameType  = CAN_DATA_FRAME;
    TxHeader.Identifier = 0x501;
    can_add_tx_message(&CAN1_Handle, TxHeader, TxBuffer);
    printf("can1_tx, ID:0x501\r\n");

    TxBuffer[6] = 0xBB;
    TxBuffer[7] = 0xBB;
    TxHeader.Identifier = 0x502;
    can_add_tx_message(&CAN1_Handle, TxHeader, TxBuffer);
    printf("can1_tx, ID:0x502\r\n");
    
    TxBuffer[6] = 0xFF;
    TxBuffer[7] = 0xFF;
    TxHeader.Identifier = 0x7F3;
    can_add_tx_message(&CAN1_Handle, TxHeader, TxBuffer);
    printf("can1_tx, ID:0x7F3\r\n"); 

    /* Rx tset */
    printf("CAN receive message teset\r\n");
    struct_FilterCfg_t FilterCfg;    
    FilterCfg.FilterType  = CAN_FILTER_RANGE_FILTER;
    FilterCfg.ProcessMode = FILTER_PROCESS_SET_PRIORITY_AND_STORE_IN_RxFIFO0;
    FilterCfg.StdFilterID_1 = 0x500;
    FilterCfg.StdFilterID_2 = 0x505;
    can_add_standard_filter(&CAN1_Handle, FilterCfg, 0);
    printf("can1_rx, config filter. type: range. 0x500 ~ 0x505\r\n");

    FilterCfg.FilterType = CAN_FILTER_SINGLE_ID_FILTER;
    FilterCfg.ProcessMode = FILTER_PROCESS_SET_PRIORITY_AND_STORE_IN_RxFIFO0;
    FilterCfg.StdFilterID_1 = 0x5AA;
    FilterCfg.StdFilterID_2 = 0x5AA;
    can_add_standard_filter(&CAN1_Handle, FilterCfg, 1);
    printf("can1_rx, config filter. type: single ID. 0x5AA\r\n");
    
    FilterCfg.FilterType = CAN_FILTER_DUAL_ID_FILTER;
    FilterCfg.ProcessMode = FILTER_PROCESS_SET_PRIORITY_AND_STORE_IN_RxFIFO0;
    FilterCfg.StdFilterID_1 = 0x511;
    FilterCfg.StdFilterID_2 = 0x522;
    can_add_standard_filter(&CAN1_Handle, FilterCfg, 2);
    printf("can1_rx, config filter. type: dual ID. 0x511 and 0x522\r\n");
    
    FilterCfg.FilterType = CAN_FILTER_CLASSIC_FILTER;
    FilterCfg.ProcessMode = FILTER_PROCESS_SET_PRIORITY_AND_STORE_IN_RxFIFO0;
    FilterCfg.StdFilterID_1 = 0x7F0;
    FilterCfg.StdFilterID_2 = 0x0F0;
    can_add_standard_filter(&CAN1_Handle, FilterCfg, 3);
    printf("can1_rx, config filter. type: filter & mask. 0x7F0 & 0x0F0 = 0x0F0\r\n"); 

    FilterCfg.FilterType  = CAN_FILTER_RANGE_FILTER;
    FilterCfg.ProcessMode = FILTER_PROCESS_SET_PRIORITY_AND_STORE_IN_RxFIFO0;
    FilterCfg.StdFilterID_1 = 0x100000;
    FilterCfg.StdFilterID_2 = 0x100005;
    can_add_extended_filter(&CAN1_Handle, FilterCfg, 0);
    printf("can1_rx, config extended filter. type: range. 0x100000 ~ 0x100005\r\n");

    FilterCfg.FilterType = CAN_FILTER_CLASSIC_FILTER;
    FilterCfg.ProcessMode = FILTER_PROCESS_SET_PRIORITY_AND_STORE_IN_RxFIFO0;
    FilterCfg.StdFilterID_1 = 0x7FFFF;
    FilterCfg.StdFilterID_2 = 0x0FFFF;
    can_add_extended_filter(&CAN1_Handle, FilterCfg, 1);
    printf("can1_rx, config extended filter. type: filter & mask. 0x7FFFF & 0x0FFFF = 0xFFFF\r\n"); 
    
    while(1)
    {
        if (can_get_rxfifo0_fill_level(&CAN1_Handle))
        {
            can_get_rxfifo0_message(&CAN1_Handle, &CANRxHeader, RxBuffer);
            
            printf("Timestamp: %04X, ", CANRxHeader.Timestamp);
            
            if (CANRxHeader.IdType == CAN_ID_STANDARD)
                printf("Standard ID: %08X, ", CANRxHeader.Identifier);
            else 
                printf("Extended ID: %08X, ", CANRxHeader.Identifier);

            if (CANRxHeader.FrameType == CAN_DATA_FRAME)
                printf("Data_Frame, ");
            else
                printf("Remote_Frame, ");
            
            printf("Length: %d, ", CANRxHeader.DLC);
            printf("Data: ");
            for (int i = 0; i < CANRxHeader.DLC; i++)
                printf("%02X,", RxBuffer[i]);
            printf("\r\n");
        }
    }
}
