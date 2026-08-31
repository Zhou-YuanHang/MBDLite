#ifndef	APP_VOLTLOOP_C
#define	APP_VOLTLOOP_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：电压闭环弱磁控制初始化程序
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void VoltLoop_Init(void)
{
	voltloop.VMAP = 0;
	voltloop.VMAPFilt = 0;
	voltloop.IdMin = -1.0*((float)Param_Cfg_Data.str.weak_id_max);
	voltloop.is_limit = 1.0f;
	voltloop.idf = (((float)Param_Cfg_Data.str.Rotor_Flux * 0.0001f) / ((float)Param_Cfg_Data.str.motor_lsd * 0.00001f)); //计算特征电流
	voltloop.current_iq_ref = 0;
	voltloop.id_out = 0;
	voltloop.iq_out = 0;

	Pid_Ctrl_Init(&pid_Volt);
	pid_Volt.Kp = (VOLTLOOP_KP);
    pid_Volt.Ki = (VOLTLOOP_KI);
    pid_Volt.Kc = pid_Volt.Ki;
	pid_Volt.Kd = 0;
    pid_Volt.OutMax = 0;
    pid_Volt.OutMin = (-1);

	pid_Volt.Ref = ((float)Param_Cfg_Data.str.vdq_dest * 0.001f);// Vdq补偿目标值  VLIMT 参数配置表中参数
	if (pid_Volt.Ref > (UDQ_LIMIT_ABS - 0.01f))		//保证pid_Volt.Ref < UDQ_LIMIT_ABS否则电压环斜线弱磁会不起作用
	{
		pid_Volt.Ref = (UDQ_LIMIT_ABS - 0.01f);
	}
}

/*********************************************************************
 * 功能描述：电压闭环弱磁控制计算
 * 输入参数：电流指令值
 * 输出参数：闭环控制后电流指令值
 ********************************************************************/
float g_volt_udq_new = 0;
float g_volt_udq_old = 0;
__RAM_FUNC void VoltLoop_Calc(void)
//void VoltLoop_Calc(void)
{
    float id_ref = 0;
    float iq_ref = 0;

	pid_Volt.Fdb = voltloop.VMAPFilt;
	PID_AW_CALC(pid_Volt);
	
	/*************************************************************************
	* 斜线弱磁法，根据pi输出向特征电流点移动
	*************************************************************************/
 	if (work_state.u16_Mode_Select == cTorqueLoopMode)
 	{
		id_ref = work_cmd_task.Isd_Cmd;
		iq_ref = work_cmd_task.Isq_Cmd;
	}

	else if (work_state.u16_Mode_Select == cCurrentLoopMode)
	{
		id_ref = work_cmd_task.Isd_Cmd;
		iq_ref = voltloop.current_iq_ref;
	}

	id_ref = id_ref + ((id_ref + voltloop.idf) * (pid_Volt.Out));
	iq_ref = (iq_ref * (1 + pid_Volt.Out));

	//------------------------id iq限幅---------------------//
	UP16LIMIT(id_ref, 0, voltloop.IdMin);

	float iq_max_e2_temp = 0;
	float iq_max_temp = 0;
	iq_max_e2_temp = ((voltloop.is_limit * voltloop.is_limit) - (id_ref * id_ref));
	if(iq_max_e2_temp < 0)
	{
	 	iq_max_e2_temp = 0;
	}
	iq_max_temp = sqrtf(iq_max_e2_temp);
	voltloop.iq_limit = (iq_max_temp > Param_Cfg_Data.str.iq_max ? iq_max_temp : Param_Cfg_Data.str.iq_max);
	UP16LIMIT(iq_ref, voltloop.iq_limit, -voltloop.iq_limit);

	//------------------------最终输出id iq-------------------//

	if (work_state.u16_Mode_Select == cTorqueLoopMode)
 	{
		voltloop.id_out = id_ref;
		voltloop.iq_out = iq_ref;
	}
	else if (work_state.u16_Mode_Select == cCurrentLoopMode)
	{
		voltloop.id_out = id_ref;
		voltloop.iq_out = iq_ref;
	}

}


#endif
