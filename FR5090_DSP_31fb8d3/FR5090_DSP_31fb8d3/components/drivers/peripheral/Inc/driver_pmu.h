#ifndef _DRIVER_PMU_H
#define _DRIVER_PMU_H

#include <stdint.h>

/// PMU module clock source
#define PMU_REG_CLK                 0x00
/// 1: external XTAL32768, 0: internal 62K RC
#define PMU_SYSCLK_SEL_POS          0
#define PMU_SYSCLK_SEL_BIT          0x01

/// configure PMU on-off base timing dividor
#define PMU_REG_FSM_TIMER           0x01
#define PMU_FSM_OFF_DIV_LSB         5
#define PMU_FSM_OFF_DIV_MSK         0xE0
#define PMU_FSM_ON_DIV_LSB          0
#define PMU_FSM_ON_DIV_MSK          0x1F

/// configure debounce module dividor
#define PMU_REG_DEB_CLK_DIV         0x02

/// configure PMU reset source
#define PMU_REG_RST_SRC_EN          0x03
#define PMU_LOW_BAT_RST_POS         2
#define PMU_LOW_BAT_RST_BIT         (1<<2)
#define PMU_WDT_RST_POS             1
#define PMU_WDT_RST_BIT             (1<<1)
#define PMU_PIN_RST_POS             0
#define PMU_PIN_RST_BIT             (1<<0)

/// configure module clock enalbe
#define PMU_REG_CLK_EN              0x04
#define PMU_EFUSE_CLK_EN_POS        7
#define PMU_EFUSE_CLK_EN_BIT        (1<<7)
#define PMU_FILTER_CLK_EN_POS       6
#define PMU_FILTER_CLK_EN_BIT       (1<<6)
#define PMU_QDEC_CLK_EN_POS         5
#define PMU_QDEC_CLK_EN_BIT         (1<<5)
#define PMU_KEYSCAN_CLK_EN_POS      4
#define PMU_KEYSCAN_CLK_EN_BIT      (1<<4)
#define PMU_DEB_CLK_EN_POS          3
#define PMU_DEB_CLK_EN_BIT          (1<<3)
#define PMU_RTC_CLK_EN_POS          2
#define PMU_RTC_CLK_EN_BIT          (1<<2)
#define PMU_WDT_CLK_EN_POS          1
#define PMU_WDT_CLK_EN_BIT          (1<<1)
#define PMU_LP_TICK_CLK_EN_POS      0
#define PMU_LP_TICK_CLK_EN_BIT      (1<<0)

/// reset modules inside PMU
#define PMU_REG_RST                 0x05
#define PMU_EFUSE_SFT_RST_POS       7
#define PMU_EFUSE_SFT_RST_BIT       (1<<7)
#define PMU_FILTER_SFT_RST_POS      6
#define PMU_FILTER_SFT_RST_BIT      (1<<6)
#define PMU_QDEC_SFT_RST_POS        5
#define PMU_QDEC_SFT_RST_BIT        (1<<5)
#define PMU_KEYSCAN_SFT_RST_POS     4
#define PMU_KEYSCAN_SFT_RST_BIT     (1<<4)
#define PMU_DEB_SFT_RST_POS         3
#define PMU_DEB_SFT_RST_BIT         (1<<3)
#define PMU_RTC_SFT_RST_POS         2
#define PMU_RTC_SFT_RST_BIT         (1<<2)
#define PMU_WDT_SFT_RST_POS         1
#define PMU_WDT_SFT_RST_BIT         (1<<1)
#define PMU_LP_TICK_SFT_RST_POS     0
#define PMU_LP_TICK_SFT_RST_BIT     (1<<0)

/// indicate which module could put PMU into sleep mode or wake up PMU
#define PMU_REG_SLP_WK_SRC          0x06
#define PMU_WK_IRQ_EN_POS           5
#define PMU_WK_IRQ_EN_BIT           (1<<5)
#define PMU_WK_TICK_EN_POS          4
#define PMU_WK_TICK_EN_BIT          (1<<4)
#define PMU_SLP_CPU_EN_POS          1
#define PMU_SLP_CPU_EN_BIT          (1<<1)
#define PMU_SLP_TICK_EN_POS         0
#define PMU_SLP_TICK_EN_BIT         (1<<0)

/// control PMU wakeup or enter sleep by software
#define PMU_REG_SW_OP               0x07
#define PMU_SW_WK_TICK_POS          1
#define PMU_SW_WK_TICK_BIT          (1<<1)
#define PMU_SW_EN_SLP_POS           0
#define PMU_SW_EN_SLP_BIT           (1<<0)

/// default value is 0xAD
#define PMU_REG_STATUS              0x08
#define PMU_STATUS_DEEP_SLEEP       0xC3
#define PMU_STATUS_NORAML           0xAD

/// indicate which module could wake up TICK
#define PMU_REG_TICK_CTRL           0x09
#define PMU_IRQ_WK_TICK_EN_POS      3
#define PMU_IRQ_WK_TICK_EN_BIT      (1<<3)
/// this bit has to be set when PMU_IRQ_WK_TICK_EN_BIT is set
#define PMU_EXT_WK_TICK_EN_POS      1
#define PMU_EXT_WK_TICK_EN_BIT      (1<<1)
#define PMU_TICK_SLP_PMU_EN_POS     0
#define PMU_TICK_SLP_PMU_EN_BIT     (1<<0)

/// counter from start PMU wakeup procedure to generate BTDM sleep interrupt
#define PMU_REG_TW_WKUP_L           0x0a
#define PMU_REG_TW_WKUP_H           0x0b

/// write: expect sleep duration, read: actual sleep duration
#define PMU_REG_TICK_COUNTER_0      0x0c
#define PMU_REG_TICK_COUNTER_1      0x0d
#define PMU_REG_TICK_COUNTER_2      0x0e
#define PMU_REG_TICK_COUNTER_3      0x0f

#define PMU_REG_WDT_CTRL            0x10
#define PMU_WDT_CLR_POS             4
#define PMU_WDT_CLR_BIT             (1<<4)
#define PMU_WDT_IRQ_EN_POS          3
#define PMU_WDT_IRQ_EN_BIT          (1<<3)
#define PMU_WDT_RST_CPU_POS         2
#define PMU_WDT_RST_CPU_BIT         (1<<2)
#define PMU_WDT_RST_CHIP_POS        1
#define PMU_WDT_RST_CHIP_BIT        (1<<1)
#define PMU_WDT_EN_POS              0
#define PMU_WDT_EN_BIT              (1<<0)

/// timeout counter between wdt interrupt is triggered to reset operation is executed
#define PMU_REG_WDT_TOUT_COUNTER_0  0x11
#define PMU_REG_WDT_TOUT_COUNTER_1  0x12

/// watchdog length
#define PMU_REG_WDT_LEN_0           0x13
#define PMU_REG_WDT_LEN_1           0x14
#define PMU_REG_WDT_LEN_2           0x15
#define PMU_REG_WDT_LEN_3           0x16

#define PMU_REG_RTC_CTRL            0x17
#define PMU_RTC_ALARM_B_EN_POS      5
#define PMU_RTC_ALARM_B_EN_BIT      (1<<5)
#define PMU_RTC_ALARM_A_EN_POS      4
#define PMU_RTC_ALARM_A_EN_BIT      (1<<4)
#define PMU_RTC_ALARM_B_CLR_POS     3
#define PMU_RTC_ALARM_B_CLR_BIT     (1<<3)
#define PMU_RTC_ALARM_A_CLR_POS     2
#define PMU_RTC_ALARM_A_CLR_BIT     (1<<2)
#define PMU_RTC_SAMPLE_POS          1
#define PMU_RTC_SAMPLE_BIT          (1<<1)
/// reload RTC counter with value set in PMU_REG_RTC_COUNTER_x
#define PMU_RTC_UPD_EN_POS          0
#define PMU_RTC_UPD_EN_BIT          (1<<0)

/// write: set RTC counter, read: current RTC counter
#define PMU_REG_RTC_COUNTER_0       0x18
#define PMU_REG_RTC_COUNTER_1       0x19
#define PMU_REG_RTC_COUNTER_2       0x1a
#define PMU_REG_RTC_COUNTER_3       0x1b

/// RTC alarm A target value
#define PMU_REG_ALARM_A_COUNTER_0   0x1c
#define PMU_REG_ALARM_A_COUNTER_1   0x1d
#define PMU_REG_ALARM_A_COUNTER_2   0x1e
#define PMU_REG_ALARM_A_COUNTER_3   0x1f

/// RTC alarm B target value
#define PMU_REG_ALARM_B_COUNTER_0   0x20
#define PMU_REG_ALARM_B_COUNTER_1   0x21
#define PMU_REG_ALARM_B_COUNTER_2   0x22
#define PMU_REG_ALARM_B_COUNTER_3   0x23

#define PMU_REG_QDEC_CTRL           0x24
#define PMU_QDEC_SMP_EN_POS         6
#define PMU_QDEC_SMP_EN_BIT         (1<<6)
#define PMU_QDEC_DEB_EN_POS         4
#define PMU_QDEC_DEB_EN_MSK         (0x3<<4)
#define PMU_QDEC_RST_PROC_POS       3
#define PMU_QDEC_RST_PROC_MSK       (0x1<<3)
#define PMU_QDEC_3x_EN_POS          2
#define PMU_QDEC_3x_EN_BIT          (0x1<<2)
#define PMU_QDEC_CNT_MODE_POS       0
#define PMU_QDEC_CNT_MODE_MSK       (0x3<<0)

#define PMU_REG_QDEC_CLR            0x25
#define PMU_QDEC_INT_CLR_POS        4
#define PMU_QDEC_INT_CLR_BIT        (1<<4)
#define PMU_QDEC_INT_EN_POS         0
#define PMU_QDEC_INT_EN_MSK         (0x3<<0)

#define PMU_REG_QDEC_CNT_LEN        0x26

#define PMU_REG_QDEC_DEB_LEN        0x27

#define PMU_REG_QDEC_DINAB_MUX      0x28

#define PMU_REG_QDEC_CNTA_VAL       0x29
#define PMU_REG_QDEC_CNTB_VAL       0x2a

#define PMU_REG_INT_MASK            0x32
#define PMU_OTD_INT_MASK_POS        15
#define PMU_OTD_INT_MASK_BIT        (1<<15)
#define PMU_BATFULL_INT_MASK_POS    12
#define PMU_BATFULL_INT_MASK_BIT    (1<<12)
#define PMU_CHG_ACOK_INT_MASK_POS   11
#define PMU_CHG_ACOK_INT_MASK_BIT   (1<<11)
#define PMU_LVD_INT_MASK_POS        10
#define PMU_LVD_INT_MASK_BIT        (1<<10)
#define PMU_ADKEY1_INT_MASK_POS     9
#define PMU_ADKEY1_INT_MASK_BIT     (1<<9)
#define PMU_ADKEY0_INT_MASK_POS     8
#define PMU_ADKEY0_INT_MASK_BIT     (1<<8)
#define PMU_GPIO_PMU_INT_MSK_POS    7
#define PMU_GPIO_PMU_INT_MSK_BIT    (1<<7)
#define PMU_GPIO_GROUPB_INT_MSK_POS 6
#define PMU_GPIO_GROUPB_INT_MSK_BIT (1<<6)
#define PMU_GPIO_GROUPA_INT_MSK_POS 5
#define PMU_GPIO_GROUPA_INT_MSK_BIT (1<<5)
#define PMU_KEYSCAN_INT_MSK_POS     3
#define PMU_KEYSCAN_INT_MSK_BIT     (1<<3)
#define PMU_RTC_B_INT_MSK_POS       2
#define PMU_RTC_B_INT_MSK_BIT       (1<<2)
#define PMU_RTC_A_INT_MSK_POS       1
#define PMU_RTC_A_INT_MSK_BIT       (1<<1)
#define PMU_WDT_INT_MSK_POS         0
#define PMU_WDT_INT_MSK_BIT         (1<<0)

#define PMU_REG_INT_RAW             0x34
#define PMU_OTD_INT_RAW_POS         15
#define PMU_OTD_INT_RAW_BIT         (1<<15)
#define PMU_BATFULL_INT_RAW_POS     12
#define PMU_BATFULL_INT_RAW_BIT     (1<<12)
#define PMU_CHG_ACOK_INT_RAW_POS    11
#define PMU_CHG_ACOK_INT_RAW_BIT    (1<<11)
#define PMU_LVD_INT_RAW_POS         10
#define PMU_LVD_INT_RAW_BIT         (1<<10)
#define PMU_ADKEY1_INT_RAW_POS      9
#define PMU_ADKEY1_INT_RAW_BIT      (1<<9)
#define PMU_ADKEY0_INT_RAW_POS      8
#define PMU_ADKEY0_INT_RAW_BIT      (1<<8)
#define PMU_GPIO_PMU_INT_RAW_POS    7
#define PMU_GPIO_PMU_INT_RAW_BIT    (1<<7)
#define PMU_GPIO_GROUPB_INT_RAW_POS 6
#define PMU_GPIO_GROUPB_INT_RAW_BIT (1<<6)
#define PMU_GPIO_GROUPA_INT_RAW_POS 5
#define PMU_GPIO_GROUPA_INT_RAW_BIT (1<<5)
#define PMU_KEYSCAN_INT_RAW_POS     3
#define PMU_KEYSCAN_INT_RAW_BIT     (1<<3)
#define PMU_RTC_B_INT_RAW_POS       2
#define PMU_RTC_B_INT_RAW_BIT       (1<<2)
#define PMU_RTC_A_INT_RAW_POS       1
#define PMU_RTC_A_INT_RAW_BIT       (1<<1)
#define PMU_WDT_INT_RAW_POS         0
#define PMU_WDT_INT_RAW_BIT         (1<<0)

#define PMU_REG_INT_STATUS             0x36
#define PMU_OTD_INT_STATUS_POS         15
#define PMU_OTD_INT_STATUS_BIT         (1<<15)
#define PMU_BATFULL_INT_STATUS_POS     12
#define PMU_BATFULL_INT_STATUS_BIT     (1<<12)
#define PMU_CHG_ACOK_INT_STATUS_POS    11
#define PMU_CHG_ACOK_INT_STATUS_BIT    (1<<11)
#define PMU_LVD_INT_STATUS_POS         10
#define PMU_LVD_INT_STATUS_BIT         (1<<10)
#define PMU_ADKEY1_INT_STATUS_POS      9
#define PMU_ADKEY1_INT_STATUS_BIT      (1<<9)
#define PMU_ADKEY0_INT_STATUS_POS      8
#define PMU_ADKEY0_INT_STATUS_BIT      (1<<8)
#define PMU_GPIO_PMU_INT_STATUS_POS    7
#define PMU_GPIO_PMU_INT_STATUS_BIT    (1<<7)
#define PMU_GPIO_GROUPB_INT_STATUS_POS 6
#define PMU_GPIO_GROUPB_INT_STATUS_BIT (1<<6)
#define PMU_GPIO_GROUPA_INT_STATUS_POS 5
#define PMU_GPIO_GROUPA_INT_STATUS_BIT (1<<5)
#define PMU_KEYSCAN_INT_STATUS_POS     3
#define PMU_KEYSCAN_INT_STATUS_BIT     (1<<3)
#define PMU_RTC_B_INT_STATUS_POS       2
#define PMU_RTC_B_INT_STATUS_BIT       (1<<2)
#define PMU_RTC_A_INT_STATUS_POS       1
#define PMU_RTC_A_INT_STATUS_BIT       (1<<1)
#define PMU_WDT_INT_STATUS_POS         0
#define PMU_WDT_INT_STATUS_BIT         (1<<0)

#define PMU_REG_ANA_STATUS          0x38
#define PMU_OTD_STATUS_POS          7
#define PMU_OTD_STATUS_BIT          (1<<7)
#define PMU_BATFULL_STATUS_POS      4
#define PMU_BATFULL_STATUS_BIT      (1<<4)
#define PMU_CHGOK_STATUS_POS        3
#define PMU_CHGOK_STATUS_BIT        (1<<3)
#define PMU_LVD_STATUS_POS          2
#define PMU_LVD_STATUS_BIT          (1<<2)
#define PMU_ADKEY1_STATUS_POS       1
#define PMU_ADKEY1_STATUS_BIT       (1<<1)
#define PMU_ADKEY0_STATUS_POS       0
#define PMU_ADKEY0_STATUS_BIT       (1<<0)

#define PMU_REG_ANA_LEVEL           0x39
#define PMU_OTD_LEVEL_POS           7
#define PMU_OTD_LEVEL_BIT           (1<<7)
#define PMU_BATFULL_LEVEL_POS       4
#define PMU_BATFULL_LEVEL_BIT       (1<<4)
#define PMU_CHGOK_LEVEL_POS         3
#define PMU_CHGOK_LEVEL_BIT         (1<<3)
#define PMU_LVD_LEVEL_POS           2
#define PMU_LVD_LEVEL_BIT           (1<<2)
#define PMU_ADKEY1_LEVEL_POS        1
#define PMU_ADKEY1_LEVEL_BIT        (1<<1)
#define PMU_ADKEY0_LEVEL_POS        0
#define PMU_ADKEY0_LEVEL_BIT        (1<<0)

#define PMU_REG_ANA_INT_EN          0x40
#define PMU_OTD_INT_EN_POS          7
#define PMU_OTD_INT_EN_BIT          (1<<7)
#define PMU_BATFULL_INT_EN_POS      4
#define PMU_BATFULL_INT_EN_BIT      (1<<4)
#define PMU_CHGOK_INT_EN_POS        3
#define PMU_CHGOK_INT_EN_BIT        (1<<3)
#define PMU_LVD_INT_EN_POS          2
#define PMU_LVD_INT_EN_BIT          (1<<2)
#define PMU_ADKEY1_INT_EN_POS       1
#define PMU_ADKEY1_INT_EN_BIT       (1<<1)
#define PMU_ADKEY0_INT_EN_POS       0
#define PMU_ADKEY0_INT_EN_BIT       (1<<0)

#define PMU_REG_ANA_INT_CLR         0x41
#define PMU_OTD_INT_CLR_POS         7
#define PMU_OTD_INT_CLR_BIT         (1<<7)
#define PMU_BATFULL_INT_CLR_POS     4
#define PMU_BATFULL_INT_CLR_BIT     (1<<4)
#define PMU_CHGOK_INT_CLR_POS       3
#define PMU_CHGOK_INT_CLR_BIT       (1<<3)
#define PMU_LVD_INT_CLR_POS         2
#define PMU_LVD_INT_CLR_BIT         (1<<2)
#define PMU_ADKEY1_INT_CLR_POS      1
#define PMU_ADKEY1_INT_CLR_BIT      (1<<1)
#define PMU_ADKEY0_INT_CLR_POS      0
#define PMU_ADKEY0_INT_CLR_BIT      (1<<0)

#define PMU_REG_PIN_INPUT_EN        0x42
#define PMU_REG_PIN_PULL_EN         0x44
#define PMU_REG_PIN_PULL_SEL        0x46
#define PMU_REG_PIN_DATA            0x48
#define PMU_REG_PIN_OUTPUT_EN       0x4a
#define PMU_REG_PIN_XOR_EN          0x4c
#define PMU_REG_PIN_LAST_V          0x4e
#define PMU_REG_PIN_XOR_RESULT      0x50
#define PMU_REG_PIN_XOR_CLR         0x52
#define PMU_REG_PIN_INT_EN          0x54

#define PMU_REG_PIN_IOMUX_L         0x59
#define PMU_REG_PIN_IOMUX_M         0x5a
#define PMU_REG_PIN_IOMUX_H         0x5b

// CPU reset vector = {1'b0, PMU_REG_CPU_RESET_VECTOR, 7'b0}
#define PMU_REG_CPU_RESET_VECTOR    0x5c

#define PMU_REG_PKSRAM_MASK         0x6a
#define PMU_REG_PKSRAM_GATE         0x6e

#define PMU_REG_PMU_ONOFF_CNT       0x70
#define PMU_REG_BBG_ONOFF_CNT       0x71
#define PMU_REG_SYSBUCK_ONOFF_CNT   0x72
#define PMU_REG_IOBUCK_ONOFF_CNT    0x73
#define PMU_REG_IOLDO1_ONOFF_CNT    0x74
#define PMU_REG_IOLDO2_ONOFF_CNT    0x75
#define PMU_REG_APPDLDO_ONOFF_CNT   0x76
#define PMU_REG_DSPDLDO_ONOFF_CNT   0x77
#define PMU_REG_PKSTPD_ONOFF_CNT    0x78
#define PMU_REG_MEMPK_ONOFF_CNT     0x79
#define PMU_REG_MEMPD_ONOFF_CNT     0x7a
#define PMU_REG_OSCLDO_ONOFF_CNT    0x7b
#define PMU_REG_OSC_ONOFF_CNT       0x7c
#define PMU_REG_RC24PD_ONOFF_CNT    0x7d
#define PMU_REG_PKVDD_ONOFF_CNT     0x7e
#define PMU_REG_PMUISO_ONOFF_CNT    0x7f
#define PMU_REG_IOISO_ONOFF_CNT     0x80
#define PMU_REG_IORTON_ONOFF_CNT    0x81
#define PMU_REG_IOSNS_ONOFF_CNT     0x82
#define PMU_REG_RSTN_ONOFF_CNT      0x83

#define PMU_REG_DIAG_CTRL           0x8f
#define PMU_DIAG_EN_POS             7
#define PMU_DIAG_EN_BIT             (1<<7)
#define PMU_DIAG_SEL_LSB            0
#define PMU_DIAG_SEL_MSK            0x0f

#define PMU_REG_IOBUCK_CTRL_0       0xd2
#define PMU_REG_IOBUCK_CTRL_1       0xd3
#define PMU_REG_IOBUCK_CTRL_2       0xd4
#define PMU_REG_IOBUCK_CTRL_3       0xd5
#define PMU_REG_IOBUCK_CTRL_4       0xd6
#define PMU_REG_IOBUCK_CTRL_5       0xd7
#define PMU_REG_IOBUCK_CTRL_6       0xd8
#define PMU_REG_IOBUCK_CTRL_7       0xd9
#define PMU_REG_IOBUCK_CTRL_8       0xda

#define PMU_REG_SYSBUCK_CTRL_0      0xdb
#define PMU_REG_SYSBUCK_CTRL_1      0xdc
#define PMU_REG_SYSBUCK_CTRL_2      0xdd
#define PMU_REG_SYSBUCK_CTRL_3      0xde
#define PMU_REG_SYSBUCK_CTRL_4      0xdf
#define PMU_REG_SYSBUCK_CTRL_5      0xe0
#define PMU_REG_SYSBUCK_CTRL_6      0xe1
#define PMU_REG_SYSBUCK_CTRL_7      0xe2
#define PMU_REG_SYSBUCK_CTRL_8      0xe3

#define PMU_REG_OSC_CTRL_0          0xe9
#define PMU_REG_OSC_CTRL_1          0xea
#define PMU_REG_OSC_CTRL_2          0xeb
#define PMU_REG_OSC_CTRL_3          0xec
#define PMU_REG_OSC_CTRL_4          0xed
#define PMU_REG_OSC_CTRL_5          0xee

#define PMU_REG_PKVDD_CTRL          0xef

#define PMU_REG_PKVDDH_CTRL_0       0xf0
#define PMU_REG_PKVDDH_CTRL_1       0xf1

/** @addtogroup PMU_Initialization_Config_Section
  * @{
  */
/* ################################ Initialization Config Section Start ################################ */

/* PMU PIN index */
typedef enum
{
    PMU_PIN_0 = 0x0001,
    PMU_PIN_1 = 0x0002,
    PMU_PIN_2 = 0x0004,
    PMU_PIN_3 = 0x0008,
    PMU_PIN_4 = 0x0010,
    PMU_PIN_5 = 0x0020,
    PMU_PIN_6 = 0x0040,
    PMU_PIN_7 = 0x0080,
    PMU_PIN_8 = 0x0100,
    PMU_PIN_9 = 0x0200,
}enum_PMU_PINx_t;

typedef enum
{
    PMU_GPIO_NO_PULL,
    PMU_GPIO_PULL_UP,
    PMU_GPIO_PULL_DOWN,
}enum_PMU_GPIO_PULL_t;

typedef enum
{
    PMU_GPIO_MODE_INPUT,
    PMU_GPIO_MODE_OUTPUT,
}enum_PMU_GPIO_MODE_t;

typedef enum
{
    PMU_LVD_THD_1_9,
    PMU_LVD_THD_2_0,
    PMU_LVD_THD_2_1,
    PMU_LVD_THD_2_2,
    PMU_LVD_THD_2_8,
    PMU_LVD_THD_3_0,
    PMU_LVD_THD_3_2,
    PMU_LVD_THD_3_4,
}enum_PMU_LVD_THD_t;

typedef enum
{
    PMU_WDT_IRQ,
    PMU_WDT_RST_CHIP,    
}enum_PMU_WDT_MODE_t;

/* ################################ Initialization Config Section END ################################## */
/**
  * @}
  */

void pmu_init(void);

void pmu_set_pin_pull(enum_PMU_PINx_t bits, enum_PMU_GPIO_PULL_t type);
void pmu_set_pin_dir(enum_PMU_PINx_t bits, enum_PMU_GPIO_MODE_t dir);
void pmu_set_pin_value(enum_PMU_PINx_t bits, uint8_t value);
uint8_t pmu_get_pin_value(enum_PMU_PINx_t bit);
void pmu_port_wakeup_func_set(enum_PMU_PINx_t bits);
void pmu_port_wakeup_func_clear(enum_PMU_PINx_t bits);
void pmu_gpio_int_init(enum_PMU_PINx_t bits, enum_PMU_GPIO_PULL_t pull, uint8_t init_value);

void pmu_enable_isr(uint16_t isr_map);
void pmu_disable_isr(uint16_t isr_map);
uint16_t pmu_get_isr_state(void);
void pmu_clear_isr_state(uint16_t state_map);

void pmu_lp_rc_calib(uint32_t lp_rc_counter, uint32_t hp_osc_counter);
//uint32_t pmu_lp_rc_get(void);

void pmu_rtc_alarmA_start(uint32_t dur);
void pmu_rtc_alarmB_start(uint32_t dur);
void pmu_rtc_alarmA_stop(void);
void pmu_rtc_alarmB_stop(void);

void pmu_lvd_enable(enum_PMU_LVD_THD_t thd);
void pmu_lvd_disable(void);

void pmu_wdt_init(enum_PMU_WDT_MODE_t WDT_MODE, uint32_t wdt_len);
void pmu_wdt_set_timeout(uint16_t wdt_timeout);
void pmu_wdt_enable(void);

#endif  // _DRIVER_PMU_H
