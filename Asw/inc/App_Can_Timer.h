#ifndef APP_CAN_TIMER_H
#define APP_CAN_TIMER_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct
{
	Uint16 Flag		:1;
	Uint16 Cnt		:15;

}CAN_TIMER_CHANNEL;

typedef struct
{
	CAN_TIMER_CHANNEL	Can_Send_10Ms[5];
	CAN_TIMER_CHANNEL	Can_Send_100Ms;
	CAN_TIMER_CHANNEL	Can_Send_200Ms;
	CAN_TIMER_CHANNEL	Can_Send_500Ms;
	CAN_TIMER_CHANNEL	Main_100Ms;
}CAN_TIMER_STRUCT;

#ifdef  APP_CAN_TIMER_C
#define APP_CAN_TIMER_EXTERN
#else
#define APP_CAN_TIMER_EXTERN  extern
#endif

APP_CAN_TIMER_EXTERN CAN_TIMER_STRUCT     can_timer;

/*===== 函数定义 =======================*/
APP_CAN_TIMER_EXTERN void Can_Timer_Init(CAN_TIMER_STRUCT * timer_handle);
APP_CAN_TIMER_EXTERN void Can_Timer_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif


