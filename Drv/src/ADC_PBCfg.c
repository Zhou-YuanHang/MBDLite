
#include "main.h"

/**
 * @addtogroup HC32F448_DDL_Examples
 * @{
 */

/**
 * @addtogroup ADC_Hard_Trigger
 * @{
 */

/*******************************************************************************
 * Local type definitions ('typedef')
 ******************************************************************************/

/*******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/
/* ADC unit instance for this example. */


//#define ADC_UNITB                        (CM_ADC2)
//#define ADC_PERIPH_CLKB                  (FCG3_PERIPH_ADC2)
//#define ADC_EOC_FLAGB                    (ADC_FLAG_EOCB)
/* Selects ADC channels that needed. */

/* Hard trigger */

#define ADC_SEQA_HARDTRIG               (ADC_HARDTRIG_EVT0)
#define ADC_SEQA_AOS_TRIG_SEL1           (AOS_ADC1_0)
#define ADC_SEQA_AOS_TRIG_SEL2           (AOS_ADC2_0)
#define ADC_SEQA_AOS_TRIG_SEL3           (AOS_ADC3_0)
#define ADC_SEQA_TRIG_EVT               (EVT_SRC_TMR4_1_UDF)

//#define ADC_SEQB_HARDTRIG               (ADC_HARDTRIG_EVT1)
//#define ADC_SEQB_AOS_TRIG_SEL           (AOS_ADC2_0)
//#define ADC_SEQB_TRIG_EVT               (EVT_SRC_TMR4_1_UDF)

/* Interrupt */
//#define ADC_SEQA_INT_PRIO               (DDL_IRQ_PRIO_03)
//#define ADC_SEQA_INT_SRC                (INT_SRC_ADC1_EOCA)
//#define ADC_SEQA_INT_IRQn               (INT014_IRQn)

//#define ADC_SEQB_INT_PRIO               (DDL_IRQ_PRIO_03)
//#define ADC_SEQB_INT_SRC                (INT_SRC_ADC1_EOCB)
//#define ADC_SEQB_INT_IRQn               (INT015_IRQn)

/*******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/

/*******************************************************************************
 * Local function prototypes ('static')
 ******************************************************************************/
static void AdcConfig(void);
static void Adc1InitConfig(void);
//static void Adc2InitConfig(void);
//static void Adc3InitConfig(void);
static void AdcSetPinAnalogMode(void);
static void AdcHardTriggerConfig(void);

/**
 * @brief  ADC configuration.
 * @param  None
 * @retval None
 */
static void AdcConfig(void)
{
    AdcSetPinAnalogMode();
    Adc1InitConfig();
//    Adc2InitConfig();
//    Adc3InitConfig();
    AdcHardTriggerConfig();
//    AdcIrqConfig();
}

/**
 * @brief  Initializes ADC.
 * @param  None
 * @retval None
 */
static void Adc1InitConfig(void)
{
    stc_adc_init_t stcAdcInit;
    /* 1. Enable ADC peripheral clock. */
    FCG_Fcg3PeriphClockCmd(ADC_PERIPH_CLK, ENABLE);
    /* 2. Modify the default value depends on the application. */
    (void)ADC_StructInit(&stcAdcInit);
    stcAdcInit.u16ScanMode = ADC_MD_SEQA_SINGLESHOT;
    /* 3. Initializes ADC. */
    (void)ADC_Init(ADC_UNIT, &stcAdcInit);

    /* 4.2 Enable ADC channels. */

		ADC_ConvDataAverageConfig(ADC_UNIT,ADC_AVG_CNT8);
	//	ADC_ConvDataAverageChCmd(ADC_UNIT,ADC_SEQ_A,ENABLE);

    ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_SPEED, ENABLE);
	
    ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_IGBTTEMP, ENABLE);
	
		ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_VBUS, ENABLE);
	
    ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_IW, ENABLE);
		ADC_ConvDataAverageChCmd(ADC_UNIT,ADC_IW,ENABLE);
		ADC_SetSampleTime(ADC_UNIT,ADC_IW,10);
		
		ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_IV, ENABLE);
		ADC_ConvDataAverageChCmd(ADC_UNIT,ADC_IV,ENABLE);
		ADC_SetSampleTime(ADC_UNIT,ADC_IV,10);
		
//    ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_KEY, ENABLE);


		ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_SIN, ENABLE);
		ADC_ConvDataAverageChCmd(ADC_UNIT,ADC_SIN,ENABLE);
		ADC_SetSampleTime(ADC_UNIT,ADC_SIN,10);
		
    ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_COS, ENABLE);
		ADC_ConvDataAverageChCmd(ADC_UNIT,ADC_COS,ENABLE);
		ADC_SetSampleTime(ADC_UNIT,ADC_COS,10);
		
	  ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_VBIAS, ENABLE);
		
    ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_IU, ENABLE);
		ADC_ConvDataAverageChCmd(ADC_UNIT,ADC_IU,ENABLE);
		ADC_SetSampleTime(ADC_UNIT,ADC_IU,10);
		
//		ADC_ChCmd(ADC_UNIT, ADC_SEQ_A, ADC_VON, ENABLE);
}

/**
 * @brief  Initializes ADC.
 * @param  None
 * @retval None
 */
//static void Adc2InitConfig(void)
//{
//    stc_adc_init_t stcAdcInit;
//    /* 1. Enable ADC peripheral clock. */
//    FCG_Fcg3PeriphClockCmd(ADC_PERIPH_CLK2, ENABLE);
//    /* 2. Modify the default value depends on the application. */
//    (void)ADC_StructInit(&stcAdcInit);
//    stcAdcInit.u16ScanMode = ADC_MD_SEQA_SINGLESHOT;
//    /* 3. Initializes ADC. */
//    (void)ADC_Init(ADC_UNIT2, &stcAdcInit);
//    /* 4. ADC channel configuration. */
//    /* 4.1 Set the ADC pin to analog input mode. */
//    // AdcSetPinAnalogMode();
//    /* 4.2 Enable ADC channels. */

//		ADC_ConvDataAverageConfig(ADC_UNIT2,ADC_AVG_CNT16);
//		ADC_ConvDataAverageChCmd(ADC_UNIT2,ADC_SEQ_A,ENABLE);

//		ADC_ChCmd(ADC_UNIT2, ADC_SEQ_A, ADC_IV, ENABLE);
//		//ADC_SetSampleTime(ADC_UNIT2,ADC_IV,50);
//    ADC_ChCmd(ADC_UNIT2, ADC_SEQ_A, ADC_MOTTEMP, ENABLE);
//	
//	

//}

/**
 * @brief  Initializes ADC.
 * @param  None
 * @retval None
 */
//static void Adc3InitConfig(void)
//{
//    stc_adc_init_t stcAdcInit;
//    /* 1. Enable ADC peripheral clock. */
//    FCG_Fcg3PeriphClockCmd(ADC_PERIPH_CLK3, ENABLE);
//    /* 2. Modify the default value depends on the application. */
//    (void)ADC_StructInit(&stcAdcInit);
//    stcAdcInit.u16ScanMode = ADC_MD_SEQA_SINGLESHOT;
//    /* 3. Initializes ADC. */
//    (void)ADC_Init(ADC_UNIT3, &stcAdcInit);
//    /* 4. ADC channel configuration. */
//    /* 4.1 Set the ADC pin to analog input mode. */
//    // AdcSetPinAnalogMode();
//    /* 4.2 Enable ADC channels. */

//		ADC_ConvDataAverageConfig(ADC_UNIT3,ADC_AVG_CNT16);
//		ADC_ConvDataAverageChCmd(ADC_UNIT3,ADC_SEQ_A,ENABLE);

//		ADC_ChCmd(ADC_UNIT3, ADC_SEQ_A, ADC_SIN, ENABLE);
//		ADC_SetSampleTime(ADC_UNIT3,ADC_SIN,50);
//    ADC_ChCmd(ADC_UNIT3, ADC_SEQ_A, ADC_COS, ENABLE);
//		ADC_SetSampleTime(ADC_UNIT3,ADC_COS,50);
//	  ADC_ChCmd(ADC_UNIT3, ADC_SEQ_A, ADC_VBIAS, ENABLE);
//    ADC_ChCmd(ADC_UNIT3, ADC_SEQ_A, ADC_IU, ENABLE);

//}

/**
 * @brief  Set specified ADC pin to analog mode.
 * @param  None
 * @retval None
 */
static void AdcSetPinAnalogMode(void)
{
    stc_gpio_init_t stcGpioInit;

    (void)GPIO_StructInit(&stcGpioInit);
    stcGpioInit.u16PinAttr = PIN_ATTR_ANALOG;
    (void)GPIO_Init(ADC_SEQA_CH_PORT, ADC_SPEED_PIN00, &stcGpioInit);
    (void)GPIO_Init(ADC_SEQA_CH_PORT, ADC_IGBTTEMP_PIN01, &stcGpioInit);
    (void)GPIO_Init(ADC_SEQA_CH_PORT, ADC_VBUS_PIN02, &stcGpioInit);
    (void)GPIO_Init(ADC_SEQA_CH_PORT, ADC_IW_PIN03, &stcGpioInit);

    (void)GPIO_Init(ADC_SEQA_CH_PORT, ADC_IV_PIN04, &stcGpioInit);
//    (void)GPIO_Init(ADC_SEQA_CH_PORT, ADC_KEY_PIN05, &stcGpioInit);

    (void)GPIO_Init(ADC_SEQA_CH_PORT, ADC_SIN_PIN06, &stcGpioInit);
    (void)GPIO_Init(ADC_SEQA_CH_PORT, ADC_COS_PIN07, &stcGpioInit);
    (void)GPIO_Init(ADC_SEQB_CH_PORT, ADC_VBIAS_PIN00, &stcGpioInit);
    (void)GPIO_Init(ADC_SEQB_CH_PORT, ADC_IU_PIN01, &stcGpioInit);
//	  (void)GPIO_Init(ADC_SEQC_CH_PORT, ADC_VON_PIN08, &stcGpioInit);
}

/**
 * @brief  ADC hard trigger configuration.
 * @param  None
 * @retval None
 */
static void AdcHardTriggerConfig(void)
{
    /* Specifies the event defined by 'ADC_SEQB_TRIG_EVT' as the hard trigger of sequence B. */
    FCG_Fcg0PeriphClockCmd(FCG0_PERIPH_AOS, ENABLE);
    ADC_TriggerConfig(ADC_UNIT, ADC_SEQ_A, ADC_SEQA_HARDTRIG);
    AOS_SetTriggerEventSrc(ADC_SEQA_AOS_TRIG_SEL1, ADC_SEQA_TRIG_EVT);
    ADC_TriggerCmd(ADC_UNIT, ADC_SEQ_A, ENABLE);

//    ADC_TriggerConfig(ADC_UNIT2, ADC_SEQ_A, ADC_SEQA_HARDTRIG);
//    AOS_SetTriggerEventSrc(ADC_SEQA_AOS_TRIG_SEL2, ADC_SEQA_TRIG_EVT);
//    ADC_TriggerCmd(ADC_UNIT2, ADC_SEQ_A, ENABLE);

//    ADC_TriggerConfig(ADC_UNIT3, ADC_SEQ_A, ADC_SEQA_HARDTRIG);
//    AOS_SetTriggerEventSrc(ADC_SEQA_AOS_TRIG_SEL3, ADC_SEQA_TRIG_EVT);
//    ADC_TriggerCmd(ADC_UNIT3, ADC_SEQ_A, ENABLE);
}



uint16_t ADC_SPEED_u16=0;
uint16_t ADC_COS_u16=0;
uint16_t ADC_IU_u16 =0;
uint16_t ADC_IV_u16=0;
uint16_t ADC_IW_u16=0;
uint16_t ADC_IGBTTEMP_u16=0;
uint16_t ADC_MOTTEMP_u16 =0;
uint16_t ADC_VBIAS_u16 = 0;
uint16_t ADC_SIN_u16=0;
uint16_t ADC_VBUS_u16=0;

void ReadADC(void)
{
	if(SET == ADC_GetStatus(ADC_UNIT,ADC_EOC_FLAG))
	{
				ADC_ClearStatus(ADC_UNIT,ADC_EOC_FLAG);
				ADC_SPEED_u16 = 	ADC_GetValue(ADC_UNIT,ADC_SPEED_PIN00);
				ADC_IGBTTEMP_u16 = 	ADC_GetValue(ADC_UNIT,ADC_IGBTTEMP_PIN01);
				ADC_VBUS_u16 = 	ADC_GetValue(ADC_UNIT,ADC_VBUS_PIN02);
				ADC_IW_u16 = 	ADC_GetValue(ADC_UNIT,ADC_IW_PIN03);

//				ADC_IV_u16 = 	ADC_GetValue(ADC_UNIT2,ADC_IV_PIN04);
//				ADC_MOTTEMP_u16 = 	ADC_GetValue(ADC_UNIT2,ADC_MOTTEMP_PIN05);

//				ADC_SIN_u16 = 	ADC_GetValue(ADC_UNIT3,ADC_SIN_PIN06);
//				ADC_COS_u16 = 	ADC_GetValue(ADC_UNIT3,ADC_COS_PIN07);
//        ADC_VBIAS_u16 = 	ADC_GetValue(ADC_UNIT3,ADC_VBIAS_PIN00);
//        ADC_IU_u16 = 	ADC_GetValue(ADC_UNIT3,ADC_IU_PIN01);
	}
}
/**
 * @}
 */


void  ADC_PBCfg(void)
{
	AdcConfig();
}

/**
 * @}
 */

/*******************************************************************************
 * EOF (not truncated)
 ******************************************************************************/
