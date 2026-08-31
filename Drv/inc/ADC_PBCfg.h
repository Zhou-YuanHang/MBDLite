
#ifndef ADC_PBCFG_H
#define ADC_PBCFG_H
#include "main.h"


#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/


#define ADC_SEQA_CH_PORT           (GPIO_PORT_A)
#define ADC_SPEED                  (ADC_CH0)
#define ADC_SPEED_PIN00            (GPIO_PIN_00)

#define ADC_IGBTTEMP                (ADC_CH1)
#define ADC_IGBTTEMP_PIN01          (GPIO_PIN_01)

#define ADC_VBUS                   (ADC_CH2)
#define ADC_VBUS_PIN02             (GPIO_PIN_02)

//#define ADC_KEY                 (ADC_CH2)
//#define ADC_KEY_PIN05           (GPIO_PIN_02)


#define ADC_IW                     (ADC_CH3)
#define ADC_IW_PIN03               (GPIO_PIN_03)

#define ADC_IV                     (ADC_CH4)
#define ADC_IV_PIN04               (GPIO_PIN_04)

//#define ADC_KEY                 (ADC_CH5)
//#define ADC_KEY_PIN05           (GPIO_PIN_05)

#define ADC_SIN                    (ADC_CH6)
#define ADC_SIN_PIN06              (GPIO_PIN_06)

#define ADC_COS                    (ADC_CH7)
#define ADC_COS_PIN07              (GPIO_PIN_07)

#define ADC_SEQB_CH_PORT            (GPIO_PORT_B)
#define ADC_VBIAS                  (ADC_CH8)
#define ADC_VBIAS_PIN00            (GPIO_PIN_00)

#define ADC_IU                     	(ADC_CH9)
#define ADC_IU_PIN01              	(GPIO_PIN_01)


//#define ADC_SEQC_CH_PORT            (GPIO_PORT_C)
//#define ADC_VON                  		(ADC_CH10)
//#define ADC_VON_PIN08            		(GPIO_PIN_00)

#define ADC_UNIT                    (CM_ADC1)
#define ADC_PERIPH_CLK              (FCG3_PERIPH_ADC1)
#define ADC_EOC_FLAG                (ADC_FLAG_EOCA)


#define ADC_DEFAULT_VALUE0						0
#define ADC_DEFAULT_VALUE1024					1024
#define ADC_DEFAULT_VALUE2048					2048
#define ADC_DEFAULT_VALUE4096					4096


//#define ADC_UNIT2                    (CM_ADC2)
//#define ADC_PERIPH_CLK2              (FCG3_PERIPH_ADC2)
//#define ADC_EOC_FLAG                (ADC_FLAG_EOCA)

//#define ADC_UNIT3                    (CM_ADC3)
//#define ADC_PERIPH_CLK3              (FCG3_PERIPH_ADC3)
//#define ADC_EOC_FLAG                (ADC_FLAG_EOCA)

#ifdef  ADC_PBCFG_DEFINE
    #define ADC_PBCFG_EXTERN
#else
    #define ADC_PBCFG_EXTERN  extern
#endif



ADC_PBCFG_EXTERN void ADC_PBCfg(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif
