#ifndef  APP_SPEED_CTRL_C
#define  APP_SPEED_CTRL_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：转速控制数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Speed_Ctrl_Init(SPEED_CTRL_STRUCT * spd_ctrl_handle)
{
	spd_ctrl_handle->SpeedCmd = 0;               // 有符号转速指令
	spd_ctrl_handle->SpeedCmdFilter = 0;          // 滤波后转速指令

	spd_ctrl_handle->mInverse_Max_Speed = 1.0f / Param_Cfg_Data.str.max_speed;  //最高转速的倒数

	spd_ctrl_handle->Speed_Step_S = ((float)Param_Cfg_Data.str.speed_step_s * 0.1f);
	spd_ctrl_handle->Speed_Step_B = ((float)Param_Cfg_Data.str.speed_step_b * 0.1f);
	spd_ctrl_handle->Speed_Step = ((float)Param_Cfg_Data.str.speed_step_s * 0.1f);
	//spd_ctrl_handle->Spd_Step_Chang = ((float)Param_Cfg_Data.str.speed_step_change_max / Param_Cfg_Data.str.max_speed);
	spd_ctrl_handle->Spd_Step_Chang = (float)Param_Cfg_Data.str.speed_step_change_max;
}

/*********************************************************************
 * 功能描述：转速指令滤波
 * 输入参数：转速指令
 * 输出参数：转速滤波指令
 ********************************************************************/
void Speed_Cmd_Filter(void)
{
	float f32_Speed_Max = 0;
	float f32_Speed_Min = 0;

	f32_Speed_Max = (Param_Cfg_Data.str.max_speed);
	f32_Speed_Min = -f32_Speed_Max;

    if(work_cmd_task.Speed_Cmd > f32_Speed_Max)
    {
        speed_ctrl.SpeedCmd = f32_Speed_Max;
    }
    else if(work_cmd_task.Speed_Cmd < f32_Speed_Min)
    {
        speed_ctrl.SpeedCmd = f32_Speed_Min;
    }
    else
    {
        speed_ctrl.SpeedCmd = work_cmd_task.Speed_Cmd;
    }

    if(work_state.u16_Mode_Select == cTorqueLoopMode)
    {
        GIVE_SLOPE(speed_ctrl.SpeedCmd, speed_ctrl.SpeedCmdFilter, (0.2f));
    }
    else if(work_state.u16_Mode_Select == cSpeedLoopMode)
    {
        GIVE_SLOPE(speed_ctrl.SpeedCmd, speed_ctrl.SpeedCmdFilter, (0.2f));
    }
    else
    {
        speed_ctrl.SpeedCmdFilter = 0;
    }
}

/*********************************************************************
 * 功能描述：转速环计算
 * 输入参数：转速滤波指令
 * 输出参数：转速计算输出扭矩
 ********************************************************************/
void Speed_Loop_Calc(void)
{
	pid_spd.Ref = speed_ctrl.SpeedCmdFilter;
	pid_spd.Fdb = speed_calc.Speed_2ms;
//	pid_spd.Kp = (((float)Param_Cfg_Data.str.speed_kp) * 0.001);
//	pid_spd.Ki = (((float)Param_Cfg_Data.str.speed_ki) * 0.001);
	pid_spd.Kp = (0.001 * Param_Cfg_Data.str.speed_kp);
	pid_spd.Ki = (0.001 * Param_Cfg_Data.str.speed_ki);

	if(work_state.u16_Mode_Select == cTorqueLoopMode)
	{
        if (Param_Cfg_Data.str.command_source == ANALOG)
        {
            Torque_Skid_Limit(); //防打滑限扭策略
        }
        else
        {
            torque_ctrl.f32_Torque_Cmd_SpeedLoop = torque_ctrl.f32_Torque_Cmd_Limit;
        }

        Clear_Pid_Single(&pid_spd);
    }
    else if (work_state.u16_Mode_Select == cSpeedLoopMode)
    {
        if (Param_Cfg_Data.str.SpdOutType == 0) //输出为扭矩
        {
            if (CtrlCmd.Input_State.HDCState == 0) //陡坡缓降
            {
                if(MOTORDIR)
                {
                    pid_spd.OutMax = 0;   //溜到坡底即停
                    pid_spd.OutMin = -20; //-(torque_ctrl.f32_Torque_Cmd_Limit);
                }
                else
                {
                    pid_spd.OutMax = 20; //torque_ctrl.f32_Torque_Cmd_Limit;
                    pid_spd.OutMin = 0;  //溜到坡底即停
                }
            }
            else if (TRUE == hill_hold.Hill_Hold_D_Flag) //D挡驻坡，R挡不做防溜坡
            {
                if(MOTORDIR) //电机正装
                {
                    pid_spd.OutMax = 20; //torque_ctrl.f32_Torque_Cmd_Limit;
                    pid_spd.OutMin = 0;   //不正向调节
                }
                else
                {
                    pid_spd.OutMax = 0;
                    pid_spd.OutMin = -20; //-(torque_ctrl.f32_Torque_Cmd_Limit);
                }
            }
            else //防盗
            {
                pid_spd.OutMax = torque_ctrl.f32_Torque_Cmd_Limit;
                pid_spd.OutMin = -(torque_ctrl.f32_Torque_Cmd_Limit);
            }

            if (pid_spd.OutMax > torque_ctrl.f32_Torque_Cmd_Limit)
            {
                pid_spd.OutMax = torque_ctrl.f32_Torque_Cmd_Limit; //转速环输出限幅
            }
            else
            {}

            if (pid_spd.OutMin < (0 - torque_ctrl.f32_Torque_Cmd_Limit))
            {
                pid_spd.OutMin = 0 - torque_ctrl.f32_Torque_Cmd_Limit; //转速环输出限幅
            }
            else
            {}

            pid_spd.OutPreSat = torque_ctrl.f32_Torque_Cmd_Filter;

            //转速的闭环PI调节
            PID_INC_CALC_Q15(pid_spd);

            torque_ctrl.f32_Torque_Cmd_SpeedLoop = pid_spd.Out;
// #endif
	    }
	    else                                                //输出为电流
	    {
	        if(hfi_smo_switch.start_flg == 1)
	        {
                pid_spd.OutMax = (0.01) * Param_Cfg_Data.str.speed_out_max;
                pid_spd.OutMin = 0;

                //转速的闭环PI调节
                PID_INTLIMIT_CALC(pid_spd);
	        }
	        else
	        {
		        pid_spd.OutMax = (0.01) * Param_Cfg_Data.str.speed_out_max;
                pid_spd.OutMin = -(0.01) * Param_Cfg_Data.str.speed_out_max;

                //转速的闭环PI调节
                PID_INTLIMIT_CALC(pid_spd);
	        }
	    }
	}
	else
	{
		torque_ctrl.f32_Torque_Cmd_SpeedLoop = 0;

		Clear_Pid_Single(&pid_spd);
	}
}

#endif
//===========================================================================
// End of file.
//===========================================================================

