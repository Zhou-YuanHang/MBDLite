#ifndef APP_RESET_H
#define APP_RESET_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/

#ifdef  APP_RESET_C
#define APP_RESET_EXTERN
#else
#define APP_RESET_EXTERN  extern
#endif

/*===== 函数定义 =======================*/
APP_RESET_EXTERN void Vsd_Vsq_Map(void);
APP_RESET_EXTERN void Clear_Pid_Single(PIDREG_T *ptr);
APP_RESET_EXTERN void Core_Reset(void);
APP_RESET_EXTERN void Ctrl_Reset(void);
APP_RESET_EXTERN void Force_Pwm(void);
APP_RESET_EXTERN void Work_Close(void);
APP_RESET_EXTERN void Work_Enable(void);

/*===== 表格调用 =======================*/


#ifdef __cplusplus
}
#endif /* extern "C" */

#endif
