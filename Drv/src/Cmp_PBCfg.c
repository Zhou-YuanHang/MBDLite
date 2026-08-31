/**
 *******************************************************************************
 * @file  cmp/cmp_normal_int/source/main.c
 * @brief Main program of CMP for the Device Driver Library.
 @verbatim
   Change Logs:
   Date             Author          Notes
   2023-05-31       CDT             First version
 @endverbatim
 *******************************************************************************
 * Copyright (C) 2022-2023, Xiaohua Semiconductor Co., Ltd. All rights reserved.
 *
 * This software component is licensed by XHSC under BSD 3-Clause license
 * (the "License"); You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                    opensource.org/licenses/BSD-3-Clause
 *
 *******************************************************************************
 */

/*******************************************************************************
 * Include files
 ******************************************************************************/
#include "main.h"

/**
 * @addtogroup HC32F448_DDL_Examples
 * @{
 */

/**
 * @addtogroup CMP_Normal_Int
 * @{
 */

/*******************************************************************************
 * Local type definitions ('typedef')
 ******************************************************************************/

/*******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/
/* unlock/lock peripheral */
//#define EXAMPLE_PERIPH_WE               (LL_PERIPH_GPIO | LL_PERIPH_EFM | LL_PERIPH_FCG | \
//                                         LL_PERIPH_PWC_CLK_RMU)
//#define EXAMPLE_PERIPH_WP               (LL_PERIPH_EFM | LL_PERIPH_FCG)

#define CMP_TEST_UNIT                   (CM_CMP1)
#define CMP_PERIP_CLK                   (FCG3_PERIPH_CMP3_4)
/* Define port and pin for CMP */
/* CMP compare voltage CMP1_INP4(PA3) */
//#define CMP1_INP4_PORT                  (GPIO_PORT_A)
//#define CMP1_INP4_PIN                   (GPIO_PIN_02)
///* CMP1_OUT */
//#define CMP1_OUT_PORT                   (GPIO_PORT_B)
//#define CMP1_OUT_PIN                    (GPIO_PIN_12)
//#define CMP1_OUT_FUNC                   (GPIO_FUNC_1)
/* DAC */
#define DAC_PERIP_CLK                   (PWC_FCG3_DAC)
#define DAC_TEST_UNIT                   (CM_DAC)
#define DAC_CH                          (DAC_CH2)
#define DAC_LOW_VOL                    (0x1000U/33U*7U)//初始设定为0.7V对应实际电压为40V,后面在函数中根据欠压值重新设置。
#define DAC_DATA_ALIGN                  (DAC_DATA_ALIGN_RIGHT)

/*******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/

/*******************************************************************************
 * Local function prototypes ('static')
 ******************************************************************************/
static void CmpConfig(void);
static void DAO2Config(void);

/*******************************************************************************
 * Local variable definitions ('static')
 ******************************************************************************/

/*******************************************************************************
 * Function implementation - global ('extern') and local ('static')
 ******************************************************************************/


/**
 * @brief  CMP interrupt call back
 * @param  None
 * @retval None
 */
 uint16_t Voltage = 0;
uint16_t flg = 0;
void CMP1_Handler(void)
{
		if(flg==1)
			{
				Config_Write_Buf(6, &Voltage, sizeof(Voltage));
				flg=0;
			}
	//设置中断记录。距离差小于1m不予记录。
    __DSB();  /* Arm Errata 838869 */
}

/**
 * @brief  Configure CMP.
 * @param  None
 * @retval None
 */
static void CmpConfig(void)
{
    stc_cmp_init_t stcCmpInit;

    /* Enable peripheral Clock */
    FCG_Fcg3PeriphClockCmd(CMP_PERIP_CLK, ENABLE);


    /* Clear structure */
    (void)CMP_StructInit(&stcCmpInit);
    stcCmpInit.u16PositiveInput = CMP_POSITIVE_INP3;
    stcCmpInit.u16NegativeInput = CMP_NEGATIVE_INM4;  /* DAO2 */
    stcCmpInit.u16OutPolarity = CMP_OUT_INVT_OFF;
    stcCmpInit.u16OutDetectEdge = CMP_DETECT_EDGS_FALLING;
    stcCmpInit.u16OutFilter = CMP_OUT_FILTER_CLK_DIV32;
    (void)CMP_NormalModeInit(CMP_TEST_UNIT, &stcCmpInit);

    /* Enable interrupt if need */
    CMP_IntCmd(CMP_TEST_UNIT, ENABLE);
    /* Enable CMP output */
    CMP_CompareOutCmd(CMP_TEST_UNIT, ENABLE);
    /* Enable VCOUT */
    CMP_PinVcoutCmd(CMP_TEST_UNIT, DISABLE);
}

/**
 * @brief  Configure DAO2 enable.
 * @param  None
 * @retval None
 */
static void DAO2Config(void)
{
    stc_dac_init_t stInit;

    /* Enable DAC peripheral clock. */
    FCG_Fcg3PeriphClockCmd(DAC_PERIP_CLK, ENABLE);

    /* Init DAC by default value: source from data register and output enabled*/
    DAC_DeInit(DAC_TEST_UNIT);
    (void)DAC_StructInit(&stInit);
    (void)DAC_Init(DAC_TEST_UNIT, DAC_CH, &stInit);

    DAC_DataRegAlignConfig(DAC_TEST_UNIT, DAC_DATA_ALIGN);
    DAC_SetChData(DAC_TEST_UNIT, DAC_CH, DAC_LOW_VOL);
    (void)DAC_Start(DAC_TEST_UNIT, DAC_CH);
}



void CMP_config(void)
{
	DAO2Config();
	CmpConfig();
}
/**
 * @}
 */

/**
 * @}
 */

/*******************************************************************************
 * EOF (not truncated)
 ******************************************************************************/
