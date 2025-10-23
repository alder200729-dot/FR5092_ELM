/*
  ******************************************************************************
  * @file    usb_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   USB module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "usb_demo.h"

CODEC_HandleTypeDef CODEC_handle;

volatile uint16_t MIC_Buffer[960];    // max 96K, 1channel, 16bit, 10packet
volatile uint32_t MIC_Packet;
volatile uint32_t MIC_RxCount;
volatile uint32_t MIC_TxCount;
volatile bool     MIC_Start;

volatile uint32_t Speaker_Buffer[192 * 2 * 10];    // max 48K, 2channel, 24bit, 10packet
volatile uint32_t Speaker_Packet;
volatile uint32_t Speaker_RxCount;
volatile uint32_t Speaker_TxCount;
volatile bool     Speaker_Start;

volatile bool Send_HID_Report;

/************************************************************************************
 * @fn      Porting_Speaker_fifo_status
 *
 * @brief   Whether the Speaker FIFO can store a packet of data
 */
bool Porting_Speaker_fifo_status(void)
{
    if (__CODEC_GET_INT_STATUS() & CODEC_INT_DACFF_L_AEMPTY)
        return 1;
    else
        return 0;
}

void Porting_Speaker_write_fifo(uint32_t fu32_Size, uint32_t *fp_Data)
{
    if (usb_Audio_get_Speaker_Mute_status())
        return;

    if (usb_Audio_get_Speaker_Bit_Width() == USB_AUDIO_DATA_WIDTH_16BIT)
    {
        if (usb_Audio_get_Speaker_SamplingFreq() >= 96000)
        {
            while(fu32_Size--)
            {
                while(__CODEC_GET_INT_STATUS() & CODEC_INT_DACFF_L_FULL);
                __CODEC_DACFF_L_WRITE(*fp_Data++);
            }
        }
        else
        {
            while(fu32_Size--)
            {
                __CODEC_DACFF_L_WRITE(*fp_Data++);
            }
        }
    }
    else if (usb_Audio_get_Speaker_Bit_Width() == USB_AUDIO_DATA_WIDTH_24BIT)
    {
        while(fu32_Size)
        {
            while(__CODEC_GET_INT_STATUS() & CODEC_INT_DACFF_L_FULL);
            __CODEC_DACFF_L_WRITE(*fp_Data);
            fp_Data += 2;
            fu32_Size -= 2;
        }
    }
}

/************************************************************************************
 * @fn      Porting_Mic_fifo_status
 *
 * @brief   Whether the Mic FIFO store a packet of data.
 */
bool Porting_Mic_fifo_status(void)
{
    if (__CODEC_GET_INT_STATUS() & CODEC_INT_ADCFF_L_AFULL)
        return 1;
    else
        return 0;
}

void Porting_Mic_read_fifo(uint32_t fu32_Size, uint16_t *fp_Data)
{
    if (usb_Audio_get_Mic_Mute_status())
    {
        while(fu32_Size--)
        {
            *fp_Data++ = 0;
        }
    }
    else
    {
        while(fu32_Size--)
        {
            *fp_Data++ = __CODEC_ADCFF_L_READ();
        }
    }
}

void audio_thread(void)
{
    while(1)
    {
        if (Porting_Mic_fifo_status())
        {
            uint32_t Mic_Packet_Length = usb_Audio_get_Mic_Packet_Length();
            
            MIC_RxCount = MIC_Packet * Mic_Packet_Length;

            /* 96K sample rate is read twice */
            if (Mic_Packet_Length == 96)
            {
                static bool TwiceFlag;
                /* first */
                if (TwiceFlag == false)
                {
                    Porting_Mic_read_fifo(48, (uint16_t *)&MIC_Buffer[MIC_RxCount]);
                    TwiceFlag = true;
                }
                else
                {
                    Porting_Mic_read_fifo(48, (uint16_t *)&MIC_Buffer[MIC_RxCount+48]);
                    TwiceFlag = false;
                    
                    MIC_Packet += 1;
                }
            }
            else
            {
                Porting_Mic_read_fifo(Mic_Packet_Length, (uint16_t *)&MIC_Buffer[MIC_RxCount]);

                MIC_Packet += 1;
            }

            if (MIC_Packet >= 10) 
            {
                MIC_Packet = 0;
            }

            if (MIC_Packet >= 5 && MIC_Start == false) 
            {
                usb_selecet_endpoint(ENDPOINT_1);
                
                // start the frist packet transmission
                if (usb_Endpoints_GET_TxPktRdy() == false) 
                {
                    usb_write_fifo(ENDPOINT_1, (uint8_t *)&MIC_Buffer[MIC_TxCount], Mic_Packet_Length*2);
                    usb_Endpoints_SET_TxPktRdy();

                    MIC_TxCount += Mic_Packet_Length;

                    MIC_Start = true;
                }
                // start fail
                else 
                {
                    MIC_Packet  = 0;
                    MIC_RxCount = 0;
                    MIC_TxCount = 0;
                    MIC_Start   = false;
                }
            }

            if (MIC_Start) 
            {
                if (MIC_RxCount == MIC_TxCount) 
                {
                    MIC_Packet  = 0;
                    MIC_RxCount = 0;
                    MIC_TxCount = 0;
                    MIC_Start   = false;
                }
            }
            
            /* Modify Mic sampling frequency */
            static uint32_t Mic_SamplingFreq_backup;
            if (Mic_SamplingFreq_backup != usb_Audio_get_Mic_SamplingFreq())
            {
                Mic_SamplingFreq_backup = usb_Audio_get_Mic_SamplingFreq();

                __CODEC_ADCFIFO_RESET();
                __CODEC_DACFIFO_LR_RESET();
                __CODEC_DACFIFO_01_RESET();
                
                if (Mic_SamplingFreq_backup == 16000)
                {
                    CODEC_handle.InputConfig.ADC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
                    CODEC_handle.InputConfig.ADC_SampleRate         = CODEC_SAMPLE_RATE_16000;
                }
                else if (Mic_SamplingFreq_backup == 32000)
                {
                    CODEC_handle.InputConfig.ADC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
                    CODEC_handle.InputConfig.ADC_SampleRate = CODEC_SAMPLE_RATE_32000;
                }
                else if (Mic_SamplingFreq_backup == 48000)
                {
                    CODEC_handle.InputConfig.ADC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
                    CODEC_handle.InputConfig.ADC_SampleRate = CODEC_SAMPLE_RATE_48000;
                }
                else if (Mic_SamplingFreq_backup == 96000)
                {
                    CODEC_handle.InputConfig.ADC_Oversampling_Level = CODEC_OVERSAMPLING_LOW;
                    CODEC_handle.InputConfig.ADC_SampleRate = CODEC_SAMPLE_RATE_96000;
                }

                codec_init(&CODEC_handle);
            }
            /* Modify volume */
            static uint32_t Mic_Volume_backup;
            if (Mic_Volume_backup != usb_Audio_get_Mic_Volume())
            {
                Mic_Volume_backup = usb_Audio_get_Mic_Volume();

                codec_Set_ADC_Volume((0x1FFFF*Mic_Volume_backup)/USB_AUDIO_VOLUME_MAX);
            }
        }

        if (Send_HID_Report)
        {
            if (usb_hid_send_Audio_report() == 0)
                Send_HID_Report = 0;
        }

        if (Speaker_Start) 
        {
            switch (usb_Audio_get_Speaker_Bit_Width())
            {
                case USB_AUDIO_DATA_WIDTH_16BIT:
                {
                    if (Porting_Speaker_fifo_status())
                    {
                        uint32_t Speaker_Packet_Length = usb_Audio_get_Speaker_Packet_Length();

                        Porting_Speaker_write_fifo(Speaker_Packet_Length, (uint32_t *)&Speaker_Buffer[Speaker_TxCount]);

                        Speaker_TxCount += Speaker_Packet_Length;

                        if (Speaker_TxCount >= Speaker_Packet_Length*10) 
                        {
                            Speaker_TxCount = 0;
                        }

                        if (Speaker_TxCount == Speaker_RxCount) 
                        {
                            Speaker_Packet  = 0;
                            Speaker_RxCount = 0;
                            Speaker_TxCount = 0;
                            Speaker_Start   = false;
                        }
                    }
                }break;

                case USB_AUDIO_DATA_WIDTH_24BIT:
                {
                    if (Porting_Speaker_fifo_status())
                    {
                        uint32_t Speaker_Packet_Length = usb_Audio_get_Speaker_Packet_Length();

                        Porting_Speaker_write_fifo(Speaker_Packet_Length*2, (uint32_t *)&Speaker_Buffer[Speaker_TxCount]);

                        Speaker_TxCount += (Speaker_Packet_Length*2);

                        if (Speaker_TxCount >= Speaker_Packet_Length*2*10) 
                        {
                            Speaker_TxCount = 0;
                        }

                        if (Speaker_TxCount == Speaker_RxCount) 
                        {
                            Speaker_Packet  = 0;
                            Speaker_RxCount = 0;
                            Speaker_TxCount = 0;
                            Speaker_Start   = false;
                        }
                    }
                }break;

                default:break;
            }
            
            /* Modify volume */
            static uint32_t Speaker_Volume_backup;
            if (Speaker_Volume_backup != usb_Audio_get_Speaker_Volume())
            {
                Speaker_Volume_backup = usb_Audio_get_Speaker_Volume();

                codec_Set_DAC_Volume((0xFFFF*Speaker_Volume_backup)/USB_AUDIO_VOLUME_MAX);
            }
            /* Modify Speaker sampling frequency */
            static uint32_t Speaker_SamplingFreq_backup;
            if (Speaker_SamplingFreq_backup != usb_Audio_get_Speaker_SamplingFreq())
            {
                Speaker_SamplingFreq_backup = usb_Audio_get_Speaker_SamplingFreq();

                __CODEC_ADCFIFO_RESET();
                __CODEC_DACFIFO_LR_RESET();
                __CODEC_DACFIFO_01_RESET();
                
                if (Speaker_SamplingFreq_backup == 16000)
                {
                    CODEC_handle.OutputConfig.DAC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
                    CODEC_handle.OutputConfig.DAC_SampleRate = CODEC_SAMPLE_RATE_16000;
                }
                else if (Speaker_SamplingFreq_backup == 32000)
                {
                    CODEC_handle.OutputConfig.DAC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
                    CODEC_handle.OutputConfig.DAC_SampleRate = CODEC_SAMPLE_RATE_32000;
                }
                else if (Speaker_SamplingFreq_backup == 48000)
                {
                    CODEC_handle.OutputConfig.DAC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
                    CODEC_handle.OutputConfig.DAC_SampleRate = CODEC_SAMPLE_RATE_48000;
                }
                else if (Speaker_SamplingFreq_backup == 96000)
                {
                    CODEC_handle.OutputConfig.DAC_Oversampling_Level = CODEC_OVERSAMPLING_LOW;
                    CODEC_handle.OutputConfig.DAC_SampleRate = CODEC_SAMPLE_RATE_96000;
                }

                codec_init(&CODEC_handle);
            }
            /* Modify Speaker Bit Width */
            static uint32_t Speaker_SpeakerBitWidth_backup;
            if (Speaker_SpeakerBitWidth_backup != usb_Audio_get_Speaker_Bit_Width())
            {
                Speaker_SpeakerBitWidth_backup = usb_Audio_get_Speaker_Bit_Width();

                __CODEC_ADCFIFO_RESET();
                __CODEC_DACFIFO_LR_RESET();
                __CODEC_DACFIFO_01_RESET();

                if (Speaker_SpeakerBitWidth_backup == USB_AUDIO_DATA_WIDTH_16BIT)
                {
                    CODEC_handle.Init.DAC_LR_DataFormat = CODEC_FIFO_FORMAT_16BIT;
                    CODEC_handle.Init.DAC_01_DataFormat = CODEC_FIFO_FORMAT_16BIT;
                }
                else if (Speaker_SpeakerBitWidth_backup == USB_AUDIO_DATA_WIDTH_24BIT)
                {
                    CODEC_handle.Init.DAC_LR_DataFormat = CODEC_FIFO_FORMAT_24BIT;
                    CODEC_handle.Init.DAC_01_DataFormat = CODEC_FIFO_FORMAT_24BIT;
                }
                
                codec_init(&CODEC_handle);
            }
        }
    }
}

 /************************************************************************************
 * @fn      usb_demo
 *
 * @brief   usb demo
 */
void usb_demo(void)
{
    GPIO_InitTypeDef USB_PAD;
    
    __SYSTEM_USB_CLK_SELECT_SPLL();
    __SYSTEM_USB_CLK_DIV(2);
    __SYSTEM_USB_CLK_ENABLE();

    USB_PAD.Pin  = GPIO_PIN_14 | GPIO_PIN_15;
    USB_PAD.Mode = GPIO_MODE_AF_PP;
    USB_PAD.Pull = GPIO_PULLDOWN;
    USB_PAD.Alternate = GPIO_FUNCTION_9;
    gpio_init(GPIOD, &USB_PAD);
    
    usb_device_init();
    usb_audio_init();
    
    NVIC_ClearPendingIRQ(USBOTG_IRQn);
    NVIC_SetPriority(USBOTG_IRQn, 0);
    NVIC_EnableIRQ(USBOTG_IRQn);
    
    /* audio power enable */
    pmu_auldo_power_ctrl(true);
    
    __SYSTEM_CODEC_CLK_ENABLE();
    
    CODEC_handle.Init.Codec_Input_sel          = INPUT_SELECT_ADC;
    CODEC_handle.Init.Codec_Input_Routing_sel  = INPUT_ROUTING_ASRC0_GPF0_ALC_ADCFF;
    CODEC_handle.Init.Codec_Output_sel         = OUTPUT_SELECT_DAC;
    CODEC_handle.Init.Codec_Output_Routing_sel = OUTPUT_ROUTING_DACFFLR_ASRC1_GPF1_DRC;
    CODEC_handle.Init.ADC_DataFormat    = CODEC_FIFO_FORMAT_16BIT;
    CODEC_handle.Init.DAC_LR_DataFormat = CODEC_FIFO_FORMAT_16BIT;
    CODEC_handle.Init.DAC_01_DataFormat = CODEC_FIFO_FORMAT_16BIT;
    
    CODEC_handle.InputConfig.ADC_ClockSource        = CODEC_CLOCK_SOURCE_24M_MODE;
    CODEC_handle.InputConfig.ADC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
    CODEC_handle.InputConfig.ADC_SampleRate         = CODEC_SAMPLE_RATE_48000;

    CODEC_handle.OutputConfig.DAC_ClockSource        = CODEC_CLOCK_SOURCE_24M_MODE;
    CODEC_handle.OutputConfig.DAC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
    CODEC_handle.OutputConfig.DAC_SampleRate         = CODEC_SAMPLE_RATE_48000;

    codec_init(&CODEC_handle);

    __CODEC_ADCFF_L_FULL_THRESHOLD(48);
    __CODEC_ADCFF_R_FULL_THRESHOLD(48);
    __CODEC_DACFF_L_EMPTY_THRESHOLD(10);
    __CODEC_DACFF_R_EMPTY_THRESHOLD(10);
    __CODEC_DACFF_0_EMPTY_THRESHOLD(10);
    __CODEC_DACFF_1_EMPTY_THRESHOLD(10);
    
    codec_mute_output(1);

    audio_thread();
}
