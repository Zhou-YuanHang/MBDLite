#ifndef APP_CAN_TIMER_C
#define APP_CAN_TIMER_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************
*功能：CAN定时器初始化
*输入：None
*输出：None
**********************************************************/
void Can_Timer_Init(CAN_TIMER_STRUCT * timer_handle)
{
	Uint16 i = 0;

	for(i=0;i<5;i++)
	{
		timer_handle->Can_Send_10Ms[i].Flag = 0;
		timer_handle->Can_Send_10Ms[i].Cnt = i;
	}
	timer_handle->Can_Send_10Ms[0].Flag = 1;

	timer_handle->Can_Send_100Ms.Flag = 0;
	timer_handle->Can_Send_200Ms.Flag = 0;
	timer_handle->Can_Send_500Ms.Flag = 0;
	timer_handle->Main_100Ms.Flag = 0;

	timer_handle->Can_Send_100Ms.Cnt= 0;
	timer_handle->Can_Send_200Ms.Cnt = 0;
	timer_handle->Can_Send_500Ms.Cnt = 0;
	timer_handle->Main_100Ms.Cnt = 0;
}

/*********************************************************
*功能：CAN定时器计算
*输入：None
*输出：定时标志位
**********************************************************/
void Can_Timer_Calc(void)
{
	Uint16 i = 0;

	for(i=0;i<5;i++)
	{
		can_timer.Can_Send_10Ms[i].Cnt ++;
		if(can_timer.Can_Send_10Ms[i].Cnt >= 20U)
		{
			can_timer.Can_Send_10Ms[i].Flag = 1;
			can_timer.Can_Send_10Ms[i].Cnt = 0;
		}
	}

	can_timer.Can_Send_100Ms.Cnt ++;
	if(can_timer.Can_Send_100Ms.Cnt >= 200U)
	{
		can_timer.Can_Send_100Ms.Flag = 1;
		can_timer.Can_Send_100Ms.Cnt = 0;
	}

	can_timer.Can_Send_200Ms.Cnt ++;
	if(can_timer.Can_Send_200Ms.Cnt >= 400U)
	{
		can_timer.Can_Send_200Ms.Flag = 1;
		can_timer.Can_Send_200Ms.Cnt = 0;
	}

	can_timer.Can_Send_500Ms.Cnt ++;
	if(can_timer.Can_Send_500Ms.Cnt >= 1000U)
	{
		can_timer.Can_Send_500Ms.Flag = 1;
		can_timer.Can_Send_500Ms.Cnt = 0;
	}
}

#endif
