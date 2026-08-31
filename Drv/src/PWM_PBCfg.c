
#include "main.h"


//#define EMB_GROUP                       (CM_EMB1)
#define TMR4_UNIT                       (CM_TMR4_1)

/* TMR4 PWM pin definition */
#define TIM4_OH_PORT_U                    (GPIO_PORT_A)
#define TIM4_OH_PIN_U                     (GPIO_PIN_10)
#define TIM4_OH_GPIO_FUNC               	(GPIO_FUNC_2)

#define TIM4_OL_PORT_U                    (GPIO_PORT_B)
#define TIM4_OL_PIN_U                     (GPIO_PIN_15)
#define TIM4_OL_GPIO_FUNC               	(GPIO_FUNC_2)

#define TIM4_OH_PORT_V                    (GPIO_PORT_A)
#define TIM4_OH_PIN_V                     (GPIO_PIN_09)
#define TIM4_OH_GPIO_FUNC               	(GPIO_FUNC_2)

#define TIM4_OL_PORT_V                    (GPIO_PORT_B)
#define TIM4_OL_PIN_V                     (GPIO_PIN_14)
#define TIM4_OL_GPIO_FUNC               	(GPIO_FUNC_2)

#define TIM4_OH_PORT_W                    (GPIO_PORT_A)
#define TIM4_OH_PIN_W                     (GPIO_PIN_08)
#define TIM4_OH_GPIO_FUNC               	(GPIO_FUNC_2)

#define TIM4_OL_PORT_W                    (GPIO_PORT_B)
#define TIM4_OL_PIN_W                     (GPIO_PIN_13)
#define TIM4_OL_GPIO_FUNC               	(GPIO_FUNC_2)


#define OUTPUTNORMAL													(0x01)
#define OUTPUTABNORMAL												(0x00)
/* TMR4 unit definition */

#define TMR4_FCG_ENABLE()               (FCG_Fcg2PeriphClockCmd(FCG2_PERIPH_TMR4_1, ENABLE))
#define EMB_FCG_ENABLE()                (FCG_Fcg2PeriphClockCmd(FCG2_PERIPH_EMB, ENABLE))

#define DEADTIME					700

/* TMR4 count period value(250ms) */
//#define TMR4_CNT_PERIOD_VALUE(div)      ((uint16_t)(TMR4_ClockFreq() / (1UL << (uint32_t)(div)) / 20000UL) )

#define TMR4_OC_UH                      (TMR4_OC_CH_UH)
#define TMR4_OC_UL                      (TMR4_OC_CH_UL)
#define TMR4_OC_VH                      (TMR4_OC_CH_VH)
#define TMR4_OC_VL                      (TMR4_OC_CH_VL)
#define TMR4_OC_WH                      (TMR4_OC_CH_WH)
#define TMR4_OC_WL                      (TMR4_OC_CH_WL)


/* Get TMR4 PWM channel by OC channel */
#define TMR4_PWM_CH(x)                  (((x) <= TMR4_OC_CH_UL) ? TMR4_PWM_CH_U : \
                                        (((x) <= TMR4_OC_CH_VL) ? TMR4_PWM_CH_V : \
                                        (((x) <= TMR4_OC_CH_WL) ? TMR4_PWM_CH_W : TMR4_PWM_CH_X)))

/* Get TMR4 PWM port by PWM channel */
#define TMR4_PWM_PIN_H(x)               (((x) == TMR4_PWM_CH_U) ? TMR4_PWM_PIN_OUH : \
                                        (((x) == TMR4_PWM_CH_V) ? TMR4_PWM_PIN_OVH : \
                                        (((x) == TMR4_PWM_CH_W) ? TMR4_PWM_PIN_OWH : TMR4_PWM_PIN_OXH)))
#define TMR4_PWM_PIN_L(x)               (((x) == TMR4_PWM_CH_U) ? TMR4_PWM_PIN_OUL : \
                                        (((x) == TMR4_PWM_CH_V) ? TMR4_PWM_PIN_OVL : \
                                        (((x) == TMR4_PWM_CH_W) ? TMR4_PWM_PIN_OWL : TMR4_PWM_PIN_OXL)))

/*******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/

/*******************************************************************************
 * Local function prototypes ('static')
 ******************************************************************************/

/*******************************************************************************
 * Local variable definitions ('static')
 ******************************************************************************/

/*******************************************************************************
 * Function implementation - global ('extern') and local ('static')
 ******************************************************************************/


static void TMR4_CountPeak_IrqCallback(void)
{
		PWM_ISR();
		WDT_FeedDog();
    TMR4_ClearStatus(TMR4_UNIT, TMR4_FLAG_CNT_VALLEY);
}

/**
 * @brief  Config
 * @brief  Configure TMR4 PWM
 * @param  None
 * @retval None
 */
void TMR4_PwmPortConfig(void)
{

    /* Initialize PWM I/O */
    GPIO_SetFunc(TIM4_OH_PORT_U, TIM4_OH_PIN_U, TIM4_OH_GPIO_FUNC);
    GPIO_SetFunc(TIM4_OL_PORT_U, TIM4_OL_PIN_U, TIM4_OL_GPIO_FUNC);
	
    GPIO_SetFunc(TIM4_OH_PORT_V, TIM4_OH_PIN_V, TIM4_OH_GPIO_FUNC);
    GPIO_SetFunc(TIM4_OL_PORT_V, TIM4_OL_PIN_V, TIM4_OL_GPIO_FUNC);
	
    GPIO_SetFunc(TIM4_OH_PORT_W, TIM4_OH_PIN_W, TIM4_OH_GPIO_FUNC);
    GPIO_SetFunc(TIM4_OL_PORT_W, TIM4_OL_PIN_W, TIM4_OL_GPIO_FUNC);

    /* Enable TMR4 peripheral clock */
    TMR4_FCG_ENABLE();
}



void TMR4_PwmCntConfig(void)
{

	  stc_tmr4_oc_init_t stcTmr4OcInit;
    stc_tmr4_pwm_init_t stcTmr4PwmInit;
    stc_tmr4_init_t stcTmr4Init;
    stc_irq_signin_config_t stcIrqConfig;
    un_tmr4_oc_ocmrl_t unTmr4OcOcmrl;
	 /************************* Configure TMR4 counter *************************/
    /* TMR4 counter: initialize */
    (void)TMR4_StructInit(&stcTmr4Init);
    stcTmr4Init.u16ClockSrc = TMR4_CLK_SRC_INTERNCLK; //111
    stcTmr4Init.u16ClockDiv = TMR4_CLK_DIV1;
		stcTmr4Init.u16CountMode = TMR4_MD_TRIANGLE;
    //stcTmr4Init.u16PeriodValue = TMR4_CNT_PERIOD_VALUE(stcTmr4Init.u16ClockDiv);
	  stcTmr4Init.u16PeriodValue = 	(Uint16)Pwm_Period_reg;

    (void)TMR4_Init(TMR4_UNIT, &stcTmr4Init);
    TMR4_SetCountValue(TMR4_UNIT, 0);//111
  //  TMR4_SetCountIntMaskTime(TMR4_UNIT,TMR4_INT_CNT_PEAK,u8PeakIsrMaskCnt);
   TMR4_PeriodBufCmd(TMR4_UNIT, ENABLE); 
    /************************* Configure TMR4 output-compare ******************/
    /* TMR4 OC channel: initialize TMR4 structure */
    (void)TMR4_OC_StructInit(&stcTmr4OcInit);
    stcTmr4OcInit.u16CompareValue = (stcTmr4Init.u16PeriodValue / 4U);
		stcTmr4OcInit.u16BufLinkTransObject = TMR4_OC_BUF_CMP_VALUE | TMR4_OC_BUF_CMP_MD; 
    stcTmr4OcInit.u16OcInvalidPolarity = TMR4_OC_INVD_LOW; 
    stcTmr4OcInit.u16CompareModeBufCond = TMR4_OC_BUF_COND_VALLEY; 
    stcTmr4OcInit.u16CompareValueBufCond = TMR4_OC_BUF_COND_VALLEY;

    /* TMR4 OC channel: initialize channel */
    (void)TMR4_OC_Init(TMR4_UNIT, TMR4_OC_CH_UL, &stcTmr4OcInit);
    (void)TMR4_OC_Init(TMR4_UNIT, TMR4_OC_CH_VL, &stcTmr4OcInit);
    (void)TMR4_OC_Init(TMR4_UNIT, TMR4_OC_CH_WL, &stcTmr4OcInit);


    (void)TMR4_OC_StructInit(&stcTmr4OcInit);
    stcTmr4OcInit.u16CompareValue = (stcTmr4Init.u16PeriodValue / 4U);
    stcTmr4OcInit.u16BufLinkTransObject = TMR4_OC_BUF_CMP_VALUE|TMR4_OC_BUF_CMP_MD;
    stcTmr4OcInit.u16OcInvalidPolarity = TMR4_OC_INVD_LOW; 
    stcTmr4OcInit.u16CompareModeBufCond = TMR4_OC_BUF_COND_VALLEY; 
    stcTmr4OcInit.u16CompareValueBufCond = TMR4_OC_BUF_COND_VALLEY;
    (void)TMR4_OC_Init(TMR4_UNIT, TMR4_OC_CH_UH, &stcTmr4OcInit); 
    (void)TMR4_OC_Init(TMR4_UNIT, TMR4_OC_CH_VH, &stcTmr4OcInit);
    (void)TMR4_OC_Init(TMR4_UNIT, TMR4_OC_CH_WH, &stcTmr4OcInit);


   /* TMR4 OC high channel: compare mode OCMR[15:0] = 0x0FFF = b 0000 1111 1111 1111 */
    unTmr4OcOcmrl.OCMRx_f.OCFDCL  = TMR4_OC_OCF_SET; /* bit[0]     1  */
    unTmr4OcOcmrl.OCMRx_f.OCFPKL  = TMR4_OC_OCF_SET; /* bit[1]     1  */
    unTmr4OcOcmrl.OCMRx_f.OCFUCL  = TMR4_OC_OCF_SET; /* bit[2]     1  */
    unTmr4OcOcmrl.OCMRx_f.OCFZRL  = TMR4_OC_OCF_SET; /* bit[3]     1  */
    unTmr4OcOcmrl.OCMRx_f.OPDCL   = TMR4_OC_INVT;    /* bit[5:4]   11 */
    unTmr4OcOcmrl.OCMRx_f.OPPKL   = TMR4_OC_HOLD;    /* bit[7:6]   11 */
    unTmr4OcOcmrl.OCMRx_f.OPUCL   = TMR4_OC_INVT;    /* bit[9:8]   11 */
    unTmr4OcOcmrl.OCMRx_f.OPZRL   = TMR4_OC_HOLD;    /* bit[11:10] 11 */
    unTmr4OcOcmrl.OCMRx_f.OPNPKL  = TMR4_OC_HOLD;    /* bit[13:12] 00 */
    unTmr4OcOcmrl.OCMRx_f.OPNZRL  = TMR4_OC_HOLD;    /* bit[15:14] 00 */
    unTmr4OcOcmrl.OCMRx_f.EOPNDCL = TMR4_OC_HOLD;    /* bit[17:16] 00 */
    unTmr4OcOcmrl.OCMRx_f.EOPNUCL = TMR4_OC_HOLD;    /* bit[19:18] 00 */
    unTmr4OcOcmrl.OCMRx_f.EOPDCL  = TMR4_OC_INVT;    /* bit[21:20] 11 */
    unTmr4OcOcmrl.OCMRx_f.EOPPKL  = TMR4_OC_INVT;    /* bit[23:22] 11 */
    unTmr4OcOcmrl.OCMRx_f.EOPUCL  = TMR4_OC_INVT;    /* bit[25:24] 11 */
    unTmr4OcOcmrl.OCMRx_f.EOPZRL  = TMR4_OC_INVT;    /* bit[27:26] 11 */
    unTmr4OcOcmrl.OCMRx_f.EOPNPKL = TMR4_OC_HOLD;    /* bit[29:28] 00 */
    unTmr4OcOcmrl.OCMRx_f.EOPNZRL = TMR4_OC_HOLD;    /* bit[31:30] 00 */
    TMR4_OC_SetLowChCompareMode(TMR4_UNIT, TMR4_OC_CH_UL, unTmr4OcOcmrl);
    TMR4_OC_SetLowChCompareMode(TMR4_UNIT, TMR4_OC_CH_VL, unTmr4OcOcmrl);
		TMR4_OC_SetLowChCompareMode(TMR4_UNIT, TMR4_OC_CH_WL, unTmr4OcOcmrl);
    /* TMR4 OC low channel: enable */
		TMR4_OC_Cmd(TMR4_UNIT, TMR4_OC_CH_UL, ENABLE);
    TMR4_OC_Cmd(TMR4_UNIT, TMR4_OC_CH_VL, ENABLE);
    TMR4_OC_Cmd(TMR4_UNIT, TMR4_OC_CH_WL, ENABLE);

    (void)TMR4_OC_Cmd(TMR4_UNIT, TMR4_OC_CH_UH, DISABLE);
    (void)TMR4_OC_Cmd(TMR4_UNIT, TMR4_OC_CH_VH, DISABLE);
    (void)TMR4_OC_Cmd(TMR4_UNIT, TMR4_OC_CH_WH, DISABLE); 
    /************************* Configure TMR4 PWM *****************************/
    /* TMR4 PWM: initialize */
    (void)TMR4_PWM_StructInit(&stcTmr4PwmInit);
//    stcTmr4PwmInit.u16Polarity = TMR4_PWM_OXH_HOLD_OXL_HOLD;
		stcTmr4PwmInit.u16ClockDiv = TMR4_PWM_CLK_DIV1;
		stcTmr4PwmInit.u16Mode = TMR4_PWM_MD_DEAD_TMR;
    (void)TMR4_PWM_Init(TMR4_UNIT, TMR4_PWM_CH_U, &stcTmr4PwmInit);
		(void)TMR4_PWM_Init(TMR4_UNIT, TMR4_PWM_CH_V, &stcTmr4PwmInit);
		(void)TMR4_PWM_Init(TMR4_UNIT, TMR4_PWM_CH_W, &stcTmr4PwmInit);
		
		 TMR4_PWM_SetDeadTimeValue(TMR4_UNIT, TMR4_PWM_CH_U, TMR4_PWM_PDAR_IDX, DEADTIME);
		 TMR4_PWM_SetDeadTimeValue(TMR4_UNIT, TMR4_PWM_CH_U, TMR4_PWM_PDBR_IDX, DEADTIME);
		 
		 TMR4_PWM_SetDeadTimeValue(TMR4_UNIT, TMR4_PWM_CH_V, TMR4_PWM_PDAR_IDX, DEADTIME);
		 TMR4_PWM_SetDeadTimeValue(TMR4_UNIT, TMR4_PWM_CH_V, TMR4_PWM_PDBR_IDX, DEADTIME);
		 
		 TMR4_PWM_SetDeadTimeValue(TMR4_UNIT, TMR4_PWM_CH_W, TMR4_PWM_PDAR_IDX, DEADTIME);
		 TMR4_PWM_SetDeadTimeValue(TMR4_UNIT, TMR4_PWM_CH_W, TMR4_PWM_PDBR_IDX, DEADTIME);
		 

    /* TMR4 PWM: set port output normal */
    TMR4_PWM_SetPortOutputMode(TMR4_UNIT, (TMR4_PWM_PIN_OUH), OUTPUTNORMAL);
    TMR4_PWM_SetPortOutputMode(TMR4_UNIT, (TMR4_PWM_PIN_OUL), OUTPUTNORMAL);
    /* TMR4 PWM: set port output normal */
    TMR4_PWM_SetPortOutputMode(TMR4_UNIT,(TMR4_PWM_PIN_OVH), OUTPUTNORMAL);
    TMR4_PWM_SetPortOutputMode(TMR4_UNIT, (TMR4_PWM_PIN_OVL), OUTPUTNORMAL);
    /* TMR4 PWM: set port output normal */
    TMR4_PWM_SetPortOutputMode(TMR4_UNIT, (TMR4_PWM_PIN_OWH), OUTPUTNORMAL);
    TMR4_PWM_SetPortOutputMode(TMR4_UNIT, (TMR4_PWM_PIN_OWL), OUTPUTNORMAL);


    /* TMR4 PWM: set PWM pin output when EMB event occur. */
    TMR4_PWM_SetAbnormalPinStatus(TMR4_UNIT, TMR4_PWM_PIN_OUH, TMR4_PWM_ABNORMAL_PIN_LOW);
    TMR4_PWM_SetAbnormalPinStatus(TMR4_UNIT, TMR4_PWM_PIN_OUL, TMR4_PWM_ABNORMAL_PIN_LOW);
    /* TMR4 PWM: set PWM pin output when EMB event occur. */
    TMR4_PWM_SetAbnormalPinStatus(TMR4_UNIT, TMR4_PWM_PIN_OVH, TMR4_PWM_ABNORMAL_PIN_LOW);
    TMR4_PWM_SetAbnormalPinStatus(TMR4_UNIT, TMR4_PWM_PIN_OVL, TMR4_PWM_ABNORMAL_PIN_LOW);
    /* TMR4 PWM: set PWM pin output when EMB event occur. */
    TMR4_PWM_SetAbnormalPinStatus(TMR4_UNIT, TMR4_PWM_PIN_OWH, TMR4_PWM_ABNORMAL_PIN_LOW);
    TMR4_PWM_SetAbnormalPinStatus(TMR4_UNIT, TMR4_PWM_PIN_OWL, TMR4_PWM_ABNORMAL_PIN_LOW);

    TMR4_OC_SetCompareBufCond(TMR4_UNIT,TMR4_OC_CH_UH,TMR4_OC_BUF_CMP_VALUE,TMR4_OC_BUF_COND_VALLEY);
    TMR4_OC_SetCompareBufCond(TMR4_UNIT,TMR4_OC_CH_UL,TMR4_OC_BUF_CMP_VALUE,TMR4_OC_BUF_COND_VALLEY);
    TMR4_OC_SetCompareBufCond(TMR4_UNIT,TMR4_OC_CH_VH,TMR4_OC_BUF_CMP_VALUE,TMR4_OC_BUF_COND_VALLEY); 
    TMR4_OC_SetCompareBufCond(TMR4_UNIT,TMR4_OC_CH_VL,TMR4_OC_BUF_CMP_VALUE,TMR4_OC_BUF_COND_VALLEY);
    TMR4_OC_SetCompareBufCond(TMR4_UNIT,TMR4_OC_CH_WH,TMR4_OC_BUF_CMP_VALUE,TMR4_OC_BUF_COND_VALLEY);
    TMR4_OC_SetCompareBufCond(TMR4_UNIT,TMR4_OC_CH_WL,TMR4_OC_BUF_CMP_VALUE,TMR4_OC_BUF_COND_VALLEY); 

    /* TMR4 PWM: enable the TMR4 PWM main output by hardware after clear EMB event. */
    TMR4_PWM_EmbHWMainOutputCmd(TMR4_UNIT, ENABLE);

    /* Register IRQ handler && configure NVIC. */
    stcIrqConfig.enIRQn = TMR4_COUNT_PEAK_IRQn;
    stcIrqConfig.enIntSrc = TMR4_COUNT_PEAK_INT_SRC;
    stcIrqConfig.pfnCallback = &TMR4_CountPeak_IrqCallback;
    (void)INTC_IrqSignIn(&stcIrqConfig);
    NVIC_ClearPendingIRQ(stcIrqConfig.enIRQn);
    NVIC_SetPriority(stcIrqConfig.enIRQn, DDL_IRQ_PRIO_DEFAULT_PWM);
    NVIC_EnableIRQ(stcIrqConfig.enIRQn);
		EMB_FCG_ENABLE();
		DisablePWM();

}


void Tmr4_1_Init(void)
{
	    TMR4_PwmPortConfig();
	    TMR4_PwmCntConfig();
	    /* Enable TMR4 peak interrupt */
	    TMR4_IntCmd(TMR4_UNIT, TMR4_INT_CNT_VALLEY, ENABLE);
			/* TMR4 PWM: enable main output  */
	    TMR4_PWM_MainOutputCmd(TMR4_UNIT, ENABLE);
}


void PWM_Init(void)
{
	Tmr4_1_Init();

		/* Start TMR4 count. */
	TMR4_Start(TMR4_UNIT);

}

void Tmr4_1_PWMOutputPhasePrd(uint16_t Prd)
{
				TMR4_SetPeriodValue(TMR4_UNIT,Prd);
}
void Tmr4_1_PWMOutputPhaseUVW(uint16_t CompAPhase,uint16_t CompBPhase,uint16_t CompCPhase)
{
			TMR4_OC_SetCompareValue(TMR4_UNIT,TMR4_OC_CH_UL,CompAPhase);
			TMR4_OC_SetCompareValue(TMR4_UNIT,TMR4_OC_CH_VL,CompBPhase);
			TMR4_OC_SetCompareValue(TMR4_UNIT,TMR4_OC_CH_WL,CompCPhase);	
}



void PWMOutputPhasePrd(uint16_t Prd)
{
	Tmr4_1_PWMOutputPhasePrd(Prd);
}
/* EMB pin definition */
#define EMB_PORT                        (GPIO_PORT_B)    /* PB12: EMB_IN2 */
#define EMB_PIN                         (GPIO_PIN_12)
#define EMB_GPIO_FUNC                   (GPIO_FUNC_6)

void EMB1Cfg(void)
{
		//stc_irq_signin_config_t stcIrqConfig;
		stc_emb_tmr4_init_t stcEmbInitU;
	    /* Enable EMB peripheral clock */
    EMB_FCG_ENABLE();
				/* EMB: initialize EMB pin */
		GPIO_SetFunc(EMB_PORT, EMB_PIN, EMB_GPIO_FUNC);

		/* EMB: initialize */
		(void)EMB_TMR4_StructInit(&stcEmbInitU);
		stcEmbInitU.stcPort.stcPort2.u32PortLevel= EMB_PORT2_DETECT_LVL_LOW;
		stcEmbInitU.stcPort.stcPort2.u32PortState= EMB_PORT2_ENABLE;
	
		stcEmbInitU.stcTmr4.stcTmr4PwmU.u32PwmState= EMB_TMR4_PWM_U_DISABLE;
		stcEmbInitU.stcTmr4.stcTmr4PwmU.u32PwmLevel= EMB_DETECT_TMR4_PWM_U_BOTH_LOW;
		stcEmbInitU.stcTmr4.stcTmr4PwmV.u32PwmState= EMB_TMR4_PWM_U_DISABLE;
		stcEmbInitU.stcTmr4.stcTmr4PwmV.u32PwmLevel= EMB_DETECT_TMR4_PWM_V_BOTH_LOW;
		stcEmbInitU.stcTmr4.stcTmr4PwmW.u32PwmState= EMB_TMR4_PWM_U_DISABLE;
		stcEmbInitU.stcTmr4.stcTmr4PwmW.u32PwmLevel= EMB_DETECT_TMR4_PWM_W_BOTH_LOW;
	
		(void)EMB_TMR4_Init(CM_EMB1, &stcEmbInitU);
}



void EMBCfg(void)
{
	EMB1Cfg();
}
void DisablePWM(void)
{
		EMB_SWBrake(CM_EMB1,ENABLE);
}

void EnablePWM(void)
{
		EMB_SWBrake(CM_EMB1,DISABLE);
}

void ClearEMBFlt(void)
{
	EMB_ClearStatus(CM_EMB1, EMB_FLAG_PORT2);
}
uint16_t ReadPWMTz(void)
{
	uint16_t TzStates=RESET;
	TzStates = EMB_GetStatus(CM_EMB1, EMB_FLAG_PORT2);
	return TzStates;
}
