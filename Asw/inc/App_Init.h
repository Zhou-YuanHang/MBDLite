#ifndef APP_INIT_H
#define APP_INIT_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/

#ifdef  APP_INIT_C
#define APP_INIT_EXTERN
#else
#define APP_INIT_EXTERN  extern
#endif

/*===== 函数定义 =======================*/
APP_INIT_EXTERN  void PWM_ISR(void);
APP_INIT_EXTERN  void TIMER2_ISR(void);
APP_INIT_EXTERN void Dsp_Init(void);
APP_INIT_EXTERN void Application_Init(void);


#ifdef __cplusplus
}
#endif /* extern "C" */


#endif
