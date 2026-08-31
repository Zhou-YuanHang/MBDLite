#ifndef APP_SYS_TIMER_H
#define APP_SYS_TIMER_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct
{
	Uint16 Flag		:1;
	Uint16 Cnt		:15;

}SYS_TIMER_CHANNEL;

typedef struct
{
	SYS_TIMER_CHANNEL	Task_1ms;
	SYS_TIMER_CHANNEL	Task_2ms;
	SYS_TIMER_CHANNEL	Task_10ms;
	SYS_TIMER_CHANNEL	Task_50ms;
	SYS_TIMER_CHANNEL	Task_100ms;
	SYS_TIMER_CHANNEL	Main_Can_10ms;

}SYS_TIMER_STRUCT;

#ifdef  APP_SYS_TIMER_C
#define APP_SYS_TIMER_EXTERN
#else
#define APP_SYS_TIMER_EXTERN  extern
#endif

APP_SYS_TIMER_EXTERN SYS_TIMER_STRUCT     sys_timer;

/*===== 函数定义 =======================*/
APP_SYS_TIMER_EXTERN void Sys_Timer_Init(SYS_TIMER_STRUCT * timer_handle);
APP_SYS_TIMER_EXTERN void Sys_Timer_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */


#endif
