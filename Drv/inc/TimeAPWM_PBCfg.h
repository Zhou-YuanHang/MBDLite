#ifndef TIMEAPWM_PBCFG
#define TIMEAPWM_PBCFG


#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

#ifdef  TIMEAPWM_PBCFG_DEFINE
    #define TIMEAPWM_PBCFG_EXTERN
#else
    #define TIMEAPWM_PBCFG_EXTERN  extern
#endif

/*===== 变量定义 =======================*/

/*===== 函数定义 =======================*/
TIMEAPWM_PBCFG_EXTERN void TmrAConfig(void);
TIMEAPWM_PBCFG_EXTERN void SetPWMDutyCycle(float Value);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif
		
