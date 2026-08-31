#ifndef	APP_PID_C
#define	APP_PID_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：PID数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Pid_Ctrl_Init(PIDREG_T *ptr)
{
    //输入变量
    ptr->Ref       = 0 ;
    ptr->Fdb       = 0 ;
    //中间变量
    ptr->Err       = 0 ;
    ptr->Up        = 0 ;
    ptr->Ui        = 0 ;
    ptr->Ud        = 0 ;
    ptr->OutPreSat = 0 ;
    ptr->SatErr    = 0 ;
    ptr->Up1       = 0 ;
    //输出变量
    ptr->Out       = 0 ;

    ptr->Ui_1       = 0 ;
}

/*********************************************************************
 * 功能描述：PID参数初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Pid_Parameter_Init(void)
{
	//id电流PID控制初始化
	pid_id.Kp = ((float)Param_Cfg_Data.str.id_kp) * 0.000001f;
	pid_id.Ki = ((float)Param_Cfg_Data.str.id_ki) * 0.0001f;
	pid_id.Kd = ((float)Param_Cfg_Data.str.id_kd) * 0.001f;
	pid_id.Kc = ((float)Param_Cfg_Data.str.id_kc) * 0.0001f;
	pid_id.OutMax = 1.2 ;
	pid_id.OutMin = -1.2;
	Pid_Ctrl_Init(&pid_id);

	//iq电流PID控制初始化
	pid_iq.Kp = ((float)Param_Cfg_Data.str.iq_kp) * 0.000001f;
	pid_iq.Ki = ((float)Param_Cfg_Data.str.iq_ki) * 0.0001f;
	pid_iq.Kd = ((float)Param_Cfg_Data.str.iq_kd) * 0.001f;
	pid_iq.Kc = ((float)Param_Cfg_Data.str.iq_kc) * 0.0001f;
	pid_iq.OutMax = 1.2f ;
	pid_iq.OutMin = -1.2f;
	Pid_Ctrl_Init(&pid_iq);

	//转速PID控制初始化
	pid_spd.Kp = ((float)Param_Cfg_Data.str.speed_kp) * 0.001f;
	pid_spd.Ki = ((float)Param_Cfg_Data.str.speed_ki) * 0.0001f;
	pid_spd.Kd = ((float)Param_Cfg_Data.str.speed_kd) * 0.001f;
	pid_spd.Kc = ((float)Param_Cfg_Data.str.speed_kc) * 0.0001f;
	pid_spd.OutMax = Param_Cfg_Data.str.max_torque *0.1;
	pid_spd.OutMin = -(pid_spd.OutMax);
	Pid_Ctrl_Init(&pid_spd);
}


#endif
