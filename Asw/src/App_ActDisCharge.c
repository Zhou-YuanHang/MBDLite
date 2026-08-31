#ifndef	APP_ACTDISCHARGE_C
#define	APP_ACTDISCHARGE_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================


/*********************************************************
*功能：主动放电函数，断高压后，对控制器高压快速放电，放电时间小于1s
*输入：None
*输出：None
**********************************************************/
void ActDischarge_Init(ACTDISCHARGE * actdischarge_handle)
{
	actdischarge_handle->ActDischgCmd = FALSE;	//主动放电命令
	actdischarge_handle->ActDischgStd = FALSE;	//主动放电状态
	actdischarge_handle->RelayState = 0;		//主继电器状态，整车下发
	actdischarge_handle->DischgTim = 1500;		//主动放电时间 3s超时
	actdischarge_handle->OverTimFlag = FALSE;	//放电超时标志
	actdischarge_handle->DischgCur = (-0.01f) * Param_Cfg_Data.str.ActDischarge_cur;	//主动放电电流
}

/*********************************************************
*功能：主动放电超时定时，放在2ms任务中执行
*输入：None
*输出：None
**********************************************************/
void ActDisChgTimCnt(void)
{
	static Uint16 TimCnt = 0;

	if ((TRUE == actdischarge.ActDischgStd) && (FALSE == actdischarge.OverTimFlag))
	{		
		if (TimCnt >= actdischarge.DischgTim)
		{			
			TimCnt = actdischarge.DischgTim;
			actdischarge.OverTimFlag = TRUE;
		}
		else
		{
			TimCnt ++;
		}
	}
	else
	{
		if (1 == CanBus_Receive.u16_VCU_Key_State) //整车重新正常上电
		{
			actdischarge.OverTimFlag = FALSE;
			TimCnt = 0;
		}
	}		
}

/*********************************************************
*功能：主动放电函数，断高压后，对控制器高压快速放电，放电时间小于1s
*输入：None
*输出：None
**********************************************************/
void ActDischarge_Calc(void)
{
    //主动放电状态判断
    if ((0 == CanBus_Receive.u16_VCU_Key_State) && (2 == CanBus_Receive.u16_Vcu_Mode)) //整车的条件，避免充电时误触发
	{
		actdischarge.ActDischgCmd = TRUE;
	}
	else
	{
		actdischarge.ActDischgCmd = FALSE;
	}

    if ((TRUE == actdischarge.ActDischgCmd) && (VEHICLE == Param_Cfg_Data.str.command_source) && (FALSE == actdischarge.OverTimFlag) \
        && (ad_avrg.Vdc >= 24) && (speed_calc.Speed_20ms_ABS <= 300) && (ABS(torque_ctrl.f32_Torque_Cmd_Filter) <= 1))  //PCU的条件
	{
		actdischarge.ActDischgStd = TRUE;
	}
	else
	{
		actdischarge.ActDischgStd = FALSE;
	}

	ActDisChgTimCnt();			//主动放电计时处理//47

	//----------------主动放电执行
	if (TRUE == actdischarge.ActDischgStd)
	{
		work_cmd_source.runComd = 1;
		work_cmd_source.Mode_Cmd = cCurrentLoopMode;
		work_cmd_source.Isd_Cmd = actdischarge.DischgCur;
		work_cmd_source.Isq_Cmd = 0;
		Param_Cfg_Data.str.current_polar_coordinates = 0;
	}
}

#endif
