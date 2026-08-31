#include "main.h"


/* TMR0 unit and channel definition */
#define TMR0_UNIT                       (CM_TMR0_2)
#define TMR0_CLK                        (FCG2_PERIPH_TMR0_2)
#define TMR0_CH                         (TMR0_CH_A)
#define TMR0_CH_INT                     (TMR0_INT_CMP_A)
#define TMR0_CH_FLAG                    (TMR0_FLAG_CMP_A)
//#define TMR0_INT_SRC                    (INT_SRC_TMR0_2_CMP_A)

/* Period = 1 / (Clock freq / div) * (Compare value + 1) = 500ms */
//#define TMR0_CMP_VALUE                  (XTAL_VALUE / 16U / 2U - 1U)

#define TMR0_CMP_VALUE      48//48828

/**
 * @brief  TMR0 capture interrupt callback function.
 * @param  None
 * @retval None
 */
static void TMR0_CompareIrqCallback(void)
{
		SIF_Data_Send_interhandle();
	  Sys_Timer_Calc();
    TMR0_ClearStatus(TMR0_UNIT, TMR0_CH_FLAG);
}


/**
 * @brief  Configure TMR0.
 * @note   In asynchronous clock, If you want to write a TMR0 register, you need to wait for
 *         at least 3 asynchronous clock cycles after the last write operation!
 * @param  None
 * @retval None
 */
void TMR0_Config(void)
{
    stc_tmr0_init_t stcTmr0Init;
    stc_irq_signin_config_t stcIrqSignConfig;

    /* Enable timer0 clock */
    FCG_Fcg2PeriphClockCmd(TMR0_CLK, ENABLE);

    /* TIMER0 configuration */
    (void)TMR0_StructInit(&stcTmr0Init);
    stcTmr0Init.u32ClockSrc     = TMR0_CLK_SRC_INTERN_CLK;
    stcTmr0Init.u32ClockDiv     = TMR0_CLK_DIV1024;
    stcTmr0Init.u32Func         = TMR0_FUNC_CMP;
    stcTmr0Init.u16CompareValue = (uint16_t)TMR0_CMP_VALUE;
    (void)TMR0_Init(TMR0_UNIT, TMR0_CH, &stcTmr0Init);
    /* Asynchronous clock source, writing to TMR0 register requires waiting for three asynchronous clocks. */
    DDL_DelayMS(1U);
    TMR0_HWStopCondCmd(TMR0_UNIT, TMR0_CH, ENABLE);
    /* Asynchronous clock source, writing to TMR0 register requires waiting for three asynchronous clocks. */
    DDL_DelayMS(1U);
    TMR0_IntCmd(TMR0_UNIT, TMR0_CH_INT, ENABLE);

    /* Interrupt configuration */
    stcIrqSignConfig.enIntSrc    = TMR0_INT_SRC;
    stcIrqSignConfig.enIRQn      = TMR0_IRQn;
    stcIrqSignConfig.pfnCallback = &TMR0_CompareIrqCallback;
    (void)INTC_IrqSignIn(&stcIrqSignConfig);
    NVIC_ClearPendingIRQ(stcIrqSignConfig.enIRQn);
    NVIC_SetPriority(stcIrqSignConfig.enIRQn, DDL_IRQ_PRIO_DEFAULT_TIM);
    NVIC_EnableIRQ(stcIrqSignConfig.enIRQn);

}
void GPT_PBCfg(void)
{
		/*Configure TMR0.*/
		TMR0_Config()	;
    /* TMR0 start counting */
    TMR0_Start(TMR0_UNIT, TMR0_CH);
    /* Asynchronous clock source, writing to TMR0 register requires waiting for three asynchronous clocks. */
    DDL_DelayMS(1U);

}


