#include "TimeAPWM_PBCfg.h"
#include "hc32_ll_def.h"
#include "hc32_ll.h"
#include "main.h"
#if 0
/*******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/
/* Function of this example. */
#define APP_FUNC_NORMAL_SINGLE_PWM          (0U)
#define APP_FUNC_SINGLE_EDGE_ALIGNED_PWM    (1U)
#define APP_FUNC_TOW_EDGE_SYMMETRIC_PWM     (2U)

/* Specify the function of the example. */
#define APP_FUNC                            (APP_FUNC_NORMAL_SINGLE_PWM)

/**
 * Define the configurations of PWM according to the function that selected.
 * In this example:
 *   1. System clock is 8MHz.
 *   2. Clock source of TimerA is PCLK(8MHz by default) and divided by 1.
 *   3. About PWM:
 *      APP_FUNC_NORMAL_SINGLE_PWM: frequency 200KHz, high duty 30%
 *      APP_FUNC_SINGLE_EDGE_ALIGNED_PWM: frequency 100KH, high duty 30%, 55%
 *      APP_FUNC_TOW_EDGE_SYMMETRIC_PWM: frequency 50KHz, high duty 50%, 40%
 *
 * Sawtooth mode:
 *   Calculate the period value according to the frequency:
 *     PeriodVal = (TimerAClockFrequency(Hz) / PWMFreq) - 1
 *   Calculate the compare value according to the duty ratio:
 *     CmpVal = ((PeriodVal + 1) * Duty) - 1
 *
 * Triangle mode:
 *   Calculate the period value according to the frequency:
 *     PeriodVal = (TimerAClockFrequency(Hz) / (PWMFreq * 2))
 *   Calculate the compare value according to the duty ratio:
 *     CmpVal = (PeriodVal * Duty)
 */

#if (APP_FUNC == APP_FUNC_NORMAL_SINGLE_PWM)
#define TMRA_UNIT                       (CM_TMRA_4)
#define TMRA_PERIPH_CLK                 (FCG2_PERIPH_TMRA_4)
#define TMRA_PWM_CH                     (TMRA_CH5)

#define TMRA_PWM_PORT                   (GPIO_PORT_C)
#define TMRA_PWM_PIN                    (GPIO_PIN_14)
#define TMRA_PWM_PIN_FUNC               (GPIO_FUNC_4)

#define TMRA_MD                         (TMRA_MD_SAWTOOTH)
#define TMRA_DIR                        (TMRA_DIR_UP)
#define TMRA_PERIOD_VAL                 (3125U - 1U)
#define TMRA_PWM_CMP_VAL                (1500U - 1U)

#elif (APP_FUNC == APP_FUNC_SINGLE_EDGE_ALIGNED_PWM)
#define TMRA_UNIT                       (CM_TMRA_1)
#define TMRA_PERIPH_CLK                 (FCG2_PERIPH_TMRA_1)
#define TMRA_PWMX_CH                    (TMRA_CH1)
#define TMRA_PWMY_CH                    (TMRA_CH2)

#define TMRA_PWMX_PORT                  (GPIO_PORT_A)
#define TMRA_PWMX_PIN                   (GPIO_PIN_08)
#define TMRA_PWMX_PIN_FUNC              (GPIO_FUNC_4)
#define TMRA_PWMY_PORT                  (GPIO_PORT_A)
#define TMRA_PWMY_PIN                   (GPIO_PIN_09)
#define TMRA_PWMY_PIN_FUNC              (GPIO_FUNC_4)

#define TMRA_MD                         (TMRA_MD_SAWTOOTH)
#define TMRA_DIR                        (TMRA_DIR_UP)
#define TMRA_PERIOD_VAL                 (80U - 1U)
#define TMRA_PWMX_CMP_VAL               (24U - 1U)
#define TMRA_PWMY_CMP_VAL               (44U - 1U)

#elif (APP_FUNC == APP_FUNC_TOW_EDGE_SYMMETRIC_PWM)
#define TMRA_UNIT                       (CM_TMRA_1)
#define TMRA_PERIPH_CLK                 (FCG2_PERIPH_TMRA_1)
#define TMRA_PWMX_CH                    (TMRA_CH1)
#define TMRA_PWMY_CH                    (TMRA_CH2)

#define TMRA_PWMX_PORT                  (GPIO_PORT_A)
#define TMRA_PWMX_PIN                   (GPIO_PIN_08)
#define TMRA_PWMX_PIN_FUNC              (GPIO_FUNC_4)
#define TMRA_PWMY_PORT                  (GPIO_PORT_A)
#define TMRA_PWMY_PIN                   (GPIO_PIN_09)
#define TMRA_PWMY_PIN_FUNC              (GPIO_FUNC_4)

#define TMRA_MD                         (TMRA_MD_TRIANGLE)
#define TMRA_DIR                        (TMRA_DIR_UP)
#define TMRA_PERIOD_VAL                 (80U)
#define TMRA_PWMX_CMP_VAL               (40U)
#define TMRA_PWMY_CMP_VAL               (48U)

#else
#error "The function is NOT supported."
#endif


void SetPWMDutyCycle(float Value);
/**
 * @brief  TimerA configuration.
 * @param  None
 * @retval None
 */
void TmrAConfig(void)
{
    stc_tmra_init_t stcTmraInit;
    stc_tmra_pwm_init_t stcPwmInit;

    /* 1. Enable TimerA peripheral clock. */
    FCG_Fcg2PeriphClockCmd(TMRA_PERIPH_CLK, ENABLE);

    /* 2. Set a default initialization value for stcTmraInit. */
    (void)TMRA_StructInit(&stcTmraInit);

    /* 3. Modifies the initialization values depends on the application. */
    stcTmraInit.sw_count.u8CountMode = TMRA_MD;
    stcTmraInit.sw_count.u8CountDir  = TMRA_DIR;
	  stcTmraInit.sw_count.u8ClockDiv  = TMRA_CLK_DIV32;
    stcTmraInit.u32PeriodValue = TMRA_PERIOD_VAL;
    (void)TMRA_Init(TMRA_UNIT, &stcTmraInit);
		GPIO_AnalogCmd(TMRA_PWM_PORT,TMRA_PWM_PIN,DISABLE);
    /* 4. Set the comparison reference value. */
#if (APP_FUNC == APP_FUNC_NORMAL_SINGLE_PWM)
    (void)TMRA_PWM_StructInit(&stcPwmInit);
    stcPwmInit.u32CompareValue = TMRA_PWM_CMP_VAL;
		stcPwmInit.u16StartPolarity = TMRA_PWM_HIGH;
		stcPwmInit.u16StopPolarity = TMRA_PWM_LOW;
		stcPwmInit.u16CompareMatchPolarity = TMRA_PWM_LOW;
		stcPwmInit.u16PeriodMatchPolarity = TMRA_PWM_HIGH;
    GPIO_SetFunc(TMRA_PWM_PORT, TMRA_PWM_PIN, TMRA_PWM_PIN_FUNC);
    (void)TMRA_PWM_Init(TMRA_UNIT, TMRA_PWM_CH, &stcPwmInit);
    TMRA_PWM_OutputCmd(TMRA_UNIT, TMRA_PWM_CH, ENABLE);

#elif (APP_FUNC == APP_FUNC_SINGLE_EDGE_ALIGNED_PWM)
    (void)TMRA_PWM_StructInit(&stcPwmInit);
    stcPwmInit.u32CompareValue = TMRA_PWMX_CMP_VAL;
    GPIO_SetFunc(TMRA_PWMX_PORT, TMRA_PWMX_PIN, TMRA_PWMX_PIN_FUNC);
    (void)TMRA_PWM_Init(TMRA_UNIT, TMRA_PWMX_CH, &stcPwmInit);
    TMRA_PWM_OutputCmd(TMRA_UNIT, TMRA_PWMX_CH, ENABLE);

    (void)TMRA_PWM_StructInit(&stcPwmInit);
    stcPwmInit.u32CompareValue = TMRA_PWMY_CMP_VAL;
    GPIO_SetFunc(TMRA_PWMY_PORT, TMRA_PWMY_PIN, TMRA_PWMY_PIN_FUNC);
    (void)TMRA_PWM_Init(TMRA_UNIT, TMRA_PWMY_CH, &stcPwmInit);
    TMRA_PWM_OutputCmd(TMRA_UNIT, TMRA_PWMY_CH, ENABLE);

#elif (APP_FUNC == APP_FUNC_TOW_EDGE_SYMMETRIC_PWM)
    (void)TMRA_PWM_StructInit(&stcPwmInit);
    stcPwmInit.u32CompareValue        = TMRA_PWMX_CMP_VAL;
    stcPwmInit.u16StartPolarity       = TMRA_PWM_HIGH;
    stcPwmInit.u16StopPolarity        = TMRA_PWM_HIGH;
    stcPwmInit.u16PeriodMatchPolarity = TMRA_PWM_HOLD;
    GPIO_SetFunc(TMRA_PWMX_PORT, TMRA_PWMX_PIN, TMRA_PWMX_PIN_FUNC);
    (void)TMRA_PWM_Init(TMRA_UNIT, TMRA_PWMX_CH, &stcPwmInit);
    TMRA_PWM_OutputCmd(TMRA_UNIT, TMRA_PWMX_CH, ENABLE);

    stcPwmInit.u32CompareValue  = TMRA_PWMY_CMP_VAL;
    stcPwmInit.u16StartPolarity = TMRA_PWM_LOW;
    stcPwmInit.u16StopPolarity  = TMRA_PWM_LOW;
    GPIO_SetFunc(TMRA_PWMY_PORT, TMRA_PWMY_PIN, TMRA_PWMY_PIN_FUNC);
    (void)TMRA_PWM_Init(TMRA_UNIT, TMRA_PWMY_CH, &stcPwmInit);
    TMRA_PWM_OutputCmd(TMRA_UNIT, TMRA_PWMY_CH, ENABLE);
#endif

    TMRA_Start(TMRA_UNIT);
}


void SetPWMDutyCycle(float Value)
{
    uint16_t CompValue=0;
	
    if(Value > 100)
    {
        Value = 100.0f;
    }else if(Value < 0)
    {
        Value = 0.0f;
    }else{}

    if(Value == 0)
    {
        TMRA_PWM_SetForcePolarity(TMRA_UNIT, TMRA_PWM_CH, TMRA_PWM_FORCE_LOW);
    }
    else if(Value == 100)
    {
        TMRA_PWM_SetForcePolarity(TMRA_UNIT, TMRA_PWM_CH, TMRA_PWM_FORCE_HIGH);
    }
    else
    {
        TMRA_PWM_SetForcePolarity(TMRA_UNIT, TMRA_PWM_CH, TMRA_PWM_FORCE_INVD);
    }
		
    CompValue =(uint16_t) (TMRA_PERIOD_VAL * Value * 0.01f);
    TMRA_SetCompareValue(TMRA_UNIT,TMRA_PWM_CH,CompValue);
}

#endif
