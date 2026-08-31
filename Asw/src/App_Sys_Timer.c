#ifndef APP_SYS_TIMER_C
#define APP_SYS_TIMER_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

// 全局变量定义
//============================================


/*********************************************************************
 * 功能描述：系统定时器标志初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Sys_Timer_Init(SYS_TIMER_STRUCT * timer_handle)
{
	timer_handle->Task_1ms.Flag = 0;
	timer_handle->Task_2ms.Flag = 0;
	timer_handle->Task_10ms.Flag = 0;
	timer_handle->Task_50ms.Flag = 0;
	timer_handle->Task_100ms.Flag = 0;
	timer_handle->Main_Can_10ms.Flag = 0;

	timer_handle->Task_1ms.Cnt= 0;
	timer_handle->Task_2ms.Cnt = 1;
	timer_handle->Task_10ms.Cnt = 3;
	timer_handle->Task_50ms.Cnt = 5;
	timer_handle->Task_100ms.Cnt = 7;
	timer_handle->Main_Can_10ms.Cnt = 3;
}

/*********************************************************************
 * 功能描述：系统定时器计算
 * 输入参数：None
 * 输出参数：系统定时器标志位
 ********************************************************************/
__RAM_FUNC void Sys_Timer_Calc(void)
//void Sys_Timer_Calc(void)
{
	sys_timer.Task_1ms.Cnt ++;
	if(sys_timer.Task_1ms.Cnt >= 2U)
	{
		sys_timer.Task_1ms.Cnt = 0;
		sys_timer.Task_1ms.Flag = 1;
	}

	sys_timer.Task_2ms.Cnt ++;
	if(sys_timer.Task_2ms.Cnt >= 4U)
	{
		sys_timer.Task_2ms.Cnt = 0;
		sys_timer.Task_2ms.Flag = 1;
	}

	sys_timer.Task_10ms.Cnt ++;
	if(sys_timer.Task_10ms.Cnt >= 20U)
	{
		sys_timer.Task_10ms.Cnt = 0;
		sys_timer.Task_10ms.Flag = 1;
	}

	sys_timer.Task_50ms.Cnt ++;
	if(sys_timer.Task_50ms.Cnt >= 100U)
	{
		sys_timer.Task_50ms.Cnt = 0;
		sys_timer.Task_50ms.Flag = 1;
	}
	
	sys_timer.Task_100ms.Cnt ++;
	if(sys_timer.Task_100ms.Cnt >= 200U)
	{
		sys_timer.Task_100ms.Cnt = 0;
		sys_timer.Task_100ms.Flag = 1;
	}
	
	sys_timer.Main_Can_10ms.Cnt ++;
	if(sys_timer.Main_Can_10ms.Cnt >= 20U)
	{
		sys_timer.Main_Can_10ms.Cnt = 0;
		sys_timer.Main_Can_10ms.Flag = 1;
	}
}

#endif



