#ifndef PWM_PBCFG
#define PWM_PBCFG

#ifdef __cplusplus
extern "C" {
#endif
/*===== 宏定义 =======================*/

/* TMR4 interrupt definition */
#define TMR4_COUNT_PEAK_IRQn                (INT000_IRQn)
#define TMR4_COUNT_PEAK_INT_SRC             (INT_SRC_TMR4_1_UDF)

#ifdef  PWM_PBCFG_DEFINE
    #define PWM_PBCFG_EXTERN
#else
    #define PWM_PBCFG_EXTERN  extern
#endif

/*===== 变量定义 =======================*/

/*===== 函数定义 =======================*/

PWM_PBCFG_EXTERN  void TMR4_PwmConfig(void);

PWM_PBCFG_EXTERN void TMR4_PwmCntConfig(void);

PWM_PBCFG_EXTERN void EMBCfg(void);

PWM_PBCFG_EXTERN void EnablePWM(void);

PWM_PBCFG_EXTERN void DisablePWM(void);

PWM_PBCFG_EXTERN uint16_t ReadPWMTz(void);

PWM_PBCFG_EXTERN void PWM_Init(void);

PWM_PBCFG_EXTERN void Tmr4_1_PWMOutputPhaseUVW(uint16_t CompAPhase,uint16_t CompBPhase,uint16_t CompCPhase);

PWM_PBCFG_EXTERN void PWMOutputPhasePrd(uint16_t Prd);


//PWM_PBCFG_EXTERN void Tmr4_3_PWMOutputPhasePrd(uint16_t Prd);

//PWM_PBCFG_EXTERN void Tmr4_3_PWMOutputPhaseUVW(uint16_t CompAPhase,uint16_t CompBPhase,uint16_t CompCPhase);


#ifdef __cplusplus
}
#endif /* extern "C" */


#endif