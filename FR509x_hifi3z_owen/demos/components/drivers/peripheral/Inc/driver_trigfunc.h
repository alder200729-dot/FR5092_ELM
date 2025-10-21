/*
  ******************************************************************************
  * @file    driver_trigfunc.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2021
  * @brief   Header file of trigfunc module.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __DRIVER_TRIGFUNC_H__
#define __DRIVER_TRIGFUNC_H__

#include "fr509x.h"

/** @addtogroup TRIGFUNC_Registers_Section
  * @{
  */
/* ################################ Register Section Start ################################ */
/*TRIGFUNC CTRL REG  0x00*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t FUNC_SEL           : 2;//function select
        uint32_t RSV1               : 6;
        uint32_t NBYTE_SEL          : 2;//calculate bytes select
        uint32_t RSV2               : 22;
    } Bits;
} REG_TRIG_CTRL_t;

/*TRIGFUNC INTR REG  0x04*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t INT_EN             : 1;//interrupt enable 1->enable;0->disable
        uint32_t RSV1               : 7;
        uint32_t INTRFLAG           : 1;//interrupt flag
        uint32_t RSV2               : 23;
    } Bits;
} REG_TRIG_INTR_t;

/*ARG1_IN CTRL REG  0x08*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t ARG1              : 24;//the input of the calculate module : Phase or amplitude
        uint32_t RSV               : 8;
    } Bits;
} REG_TRIG_ARG1_IN_t;

/*TRIGFUNC ARG2_IN REG  0x0c*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t ARG2              : 24;//the input 2 of the calculate module : amplitude(when func_sel = 2'b10)
        uint32_t RSV               : 8;
    } Bits;
} REG_TRIG_ARG2_IN_t;

/*TRIGFUNC RESULT1_OUT REG  0x10*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t RESULT1_OUT       : 24;//cos\tan\arctan result
        uint32_t RSV               : 8;
    } Bits;
} REG_TRIG_RESULT1_OUT_t;

/*TRIGFUNC RESULT2_OUT REG  0x14*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    { 
        uint32_t RESULT2_OUT       : 24;//sin result
        uint32_t RSV               : 8;
    } Bits;
} REG_TRIG_RESULT2_OUT_t;

/*TRIGFUNC STATUS REG  0x18*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t CAL_DONE          : 1;//calculate done
        uint32_t RSV               : 31;
    } Bits;
} REG_TRIG_STATUS_t;

typedef struct 
{
    volatile REG_TRIG_CTRL_t         TRIGFUNC_CTRL;                 /* Offset 0x00 */
    volatile REG_TRIG_INTR_t         TRIGFUNC_INTR;                    /* Offset 0x04 */
    volatile REG_TRIG_ARG1_IN_t      TRIGFUNC_ARG1_IN;              /* Offset 0x08 */
    volatile REG_TRIG_ARG2_IN_t      TRIGFUNC_ARG2_IN;              /* Offset 0x0c */
    volatile REG_TRIG_RESULT1_OUT_t  TRIGFUNC_RESULT1_OUT;          /* Offset 0x10 */
    volatile REG_TRIG_RESULT2_OUT_t  TRIGFUNC_RESULT2_OUT;          /* Offset 0x14*/
    volatile REG_TRIG_STATUS_t       TRIGFUNC_STATUS;               /* Offset 0x18 */
}struct_TRIGFUNC_t;

#define TRIGFUNC              ((struct_TRIGFUNC_t *)TRI_FUNC_BASE)

typedef enum 
{
    TRIG_CAL_SIN_AND_COS     = 0,
    TRIG_CAL_TAN             = 1,
    TRIG_CAL_ARCTAN_X_Y      = 2,
    TRIG_CAL_ARCTAN_X        = 3,
}enum_trig_func_sel_t ;

typedef enum 
{
    BYTE_1      = 0,
    BYTE_2      = 1,
    BYTE_3      = 2,
    BYTE_ALL    = 3,
}enum_trig_nbyte_sel_t ;

typedef struct{
    uint32_t func_sel;
    uint32_t nbytes_sel;
}struct_trigfunc_init_t;

typedef struct{
    uint32_t *arg1_in;
    uint32_t *arg2_in;
    uint32_t *result1_out;
    uint32_t *result2_out;
    uint32_t data_size;
}struct_trigfunc_data_param_t;

#define DRIVER_TRIGFUNC_CAL_IS_DONE     (TRIGFUNC->TRIGFUNC_STATUS.Bits.CAL_DONE & 0x01)

/* function */
void trigfunc_init(struct_trigfunc_init_t trig_func_init);
void trigfunc_cal(struct_trigfunc_data_param_t trigfunc_data);
void trigfunc_cal_IT(struct_trigfunc_data_param_t trigfunc_data);

#endif
