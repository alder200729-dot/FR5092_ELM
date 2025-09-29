/*
  ******************************************************************************
  * @file    yuv2rgb_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   YUV2RGB module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "yuv2rgb_demo.h"

YUV2RGB_HandleTypeDef YUV2RGB_Handle;

#define TEST_LENGTH    (200)

uint16_t YUV422Buffer[TEST_LENGTH];
uint32_t YUV444Buffer[TEST_LENGTH];

uint32_t RGB888[TEST_LENGTH];
uint16_t RGB565[TEST_LENGTH];
uint8_t  RGB332[TEST_LENGTH];

 /************************************************************************************
 * @fn      yuv2rgb_demo
 *
 * @brief   yuv2rgb demo
 */
void yuv2rgb_demo(void)
{
    int i;
    
    for (i = 0; i < TEST_LENGTH; i++)
    {
        YUV422Buffer[i] = i | i << 8;
        YUV444Buffer[i] = i | i << 8 | i << 16;
    }
    
    __SYSTEM_YUV2RGB_CLK_ENABLE();
    
    YUV2RGB_Handle.YUV2RGBx = YUV2RGB;
    YUV2RGB_Handle.Init.YUV_Format = YUV_FORMAT_422;
    YUV2RGB_Handle.Init.RGB_Format = RGB_FORMAT_565;
    YUV2RGB_Handle.Init.YUV_CalculateMode = YUV2RGB_CALCULATE_MODE_A;
    yuv2rgb_init(&YUV2RGB_Handle);
    
    yuv2rgb_convert(&YUV2RGB_Handle, YUV422Buffer, RGB565, TEST_LENGTH);
    printf("\r\n YUV422 -> RGB565 \r\n");
    for (i = 0; i < TEST_LENGTH; i++)
    {
        printf("0x%04X\r\n", RGB565[i]);
    }

    YUV2RGB_Handle.YUV2RGBx = YUV2RGB;
    YUV2RGB_Handle.Init.YUV_Format = YUV_FORMAT_422;
    YUV2RGB_Handle.Init.RGB_Format = RGB_FORMAT_888;
    YUV2RGB_Handle.Init.YUV_CalculateMode = YUV2RGB_CALCULATE_MODE_A;
    yuv2rgb_init(&YUV2RGB_Handle);
    
    yuv2rgb_convert(&YUV2RGB_Handle, YUV422Buffer, RGB888, TEST_LENGTH);
    printf("\r\n YUV422 -> RGB888 \r\n");
    for (i = 0; i < TEST_LENGTH; i++)
    {
        printf("0x%06X\r\n", RGB888[i]);
    }

    YUV2RGB_Handle.YUV2RGBx = YUV2RGB;
    YUV2RGB_Handle.Init.YUV_Format = YUV_FORMAT_444;
    YUV2RGB_Handle.Init.RGB_Format = RGB_FORMAT_565;
    YUV2RGB_Handle.Init.YUV_CalculateMode = YUV2RGB_CALCULATE_MODE_A;
    yuv2rgb_init(&YUV2RGB_Handle);
    
    yuv2rgb_convert(&YUV2RGB_Handle, YUV444Buffer, RGB565, TEST_LENGTH);
    printf("\r\n YUV444 -> RGB565 \r\n");
    for (i = 0; i < TEST_LENGTH; i++)
    {
        printf("0x%04X\r\n", RGB565[i]);
    }
    
    YUV2RGB_Handle.YUV2RGBx = YUV2RGB;
    YUV2RGB_Handle.Init.YUV_Format = YUV_FORMAT_444;
    YUV2RGB_Handle.Init.RGB_Format = RGB_FORMAT_888;
    YUV2RGB_Handle.Init.YUV_CalculateMode = YUV2RGB_CALCULATE_MODE_A;
    yuv2rgb_init(&YUV2RGB_Handle);
    
    yuv2rgb_convert(&YUV2RGB_Handle, YUV444Buffer, RGB888, TEST_LENGTH);
    printf("\r\n YUV444 -> RGB888 \r\n");
    for (i = 0; i < TEST_LENGTH; i++)
    {
        printf("0x%06X\r\n", RGB888[i]);
    }
}
