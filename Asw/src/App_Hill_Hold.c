#ifndef	APP_HILL_HOLD_C
#define	APP_HILL_HOLD_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================


/*********************************************************
*功能：驻坡数据初始化
*输入：None
*输出：None
**********************************************************/
void Hill_Hold_Init(HILL_HOLD_T * hill_hold_handle)
{
	hill_hold_handle->Enable_Flag		= Param_Cfg_Data.str.hillhold_enable;		//使能标志
	hill_hold_handle->Hill_Hold_D_En 	= 0;		//D档防溜坡使能
	hill_hold_handle->Hill_Hold_R_En 	= 0;		//R档防溜坡使能
	hill_hold_handle->Hill_Hold_D_Flag 	= 0;		//D档防溜坡标志
	hill_hold_handle->Hill_Hold_R_Flag 	= 0;		//R档防溜坡标志
	hill_hold_handle->Gear_State 		= 0;		//档位信息
	hill_hold_handle->Break_State 		= 0;		//刹车信息
	hill_hold_handle->Hill_Hold_Tim 	= Param_Cfg_Data.str.hill_hold_time;		//防溜坡时间
	hill_hold_handle->OverTimFlag 		= 0;		//防溜坡超时标志
	hill_hold_handle->Vehicle_Stable 	= 0;		//车辆静止状态
	hill_hold_handle->Speed				= 0;
	hill_hold_handle->Torque_Cmd		= 0;
	hill_hold_handle->Torque_Fdb		= 0;
}

/*********************************************************
*功能：驻坡坡超时定时，放在2ms任务中执行
*输入：None
*输出：None
**********************************************************/
void Hill_Hold_TimCnt(void)
{
	static Uint16 TimCnt = 0;

	if((TRUE == hill_hold.Hill_Hold_D_Flag) || (TRUE == hill_hold.Hill_Hold_R_Flag))
	{		
		if(TimCnt >= hill_hold.Hill_Hold_Tim)
		{			
			TimCnt = hill_hold.Hill_Hold_Tim;
			hill_hold.OverTimFlag = TRUE;
		}
		else
		{
			TimCnt ++;
		}
	}
	else
	{
		hill_hold.OverTimFlag = FALSE;
		TimCnt = 0;
	}		
}

/*********************************************************
*功能：驻坡坡判断
*输入：None
*输出：None
**********************************************************/
void Hill_Hold_Calc(void)
{
	static Uint16 Vehicle_Stable_Count = 0;

    if ((P_GEAR == CtrlCmd.KGearFlag) && (FALSE == CtrlCmd.AntiTheftFlag) \
         && (TRUE == hill_hold.Enable_Flag)) //增加开启防盗时不判断防溜坡
    {
        if (R_GEAR == CtrlCmd.KGearFlag)
        {
            hill_hold.Gear_State = 2; //2为R挡
        }
        else
        {
            hill_hold.Gear_State = 1;  //1为D挡
        }

        if (0 == CtrlCmd.Input_State.BrakeState)
        {
            hill_hold.Break_State = 1; //刹车
        }
        else
        {
            hill_hold.Break_State = 0;
        }

        if (speed_calc.Speed_20ms == 0)
        {
            hill_hold.Speed = 0;
        }
        else
        {
            if(MOTORDIR)
            {
                hill_hold.Speed = speed_calc.Speed_20ms;
            }
            else
            {
                hill_hold.Speed = -speed_calc.Speed_20ms;
            }
        }

        if (work_cmd_source.Torque_Cmd == 0)
        {
            hill_hold.Torque_Cmd = 0;
        }
        else
        {
            if(MOTORDIR)
            {
                hill_hold.Torque_Cmd = work_cmd_source.Torque_Cmd;
            }
            else
            {
                hill_hold.Torque_Cmd = -work_cmd_source.Torque_Cmd;
            }
        }

        if (torque_ctrl.f32_Torque_FeedBack == 0)
        {
            hill_hold.Torque_Fdb = 0;
        }
        else
        {
            if(MOTORDIR)
            {
                hill_hold.Torque_Fdb = torque_ctrl.f32_Torque_FeedBack;
            }
            else
            {
                hill_hold.Torque_Fdb = -torque_ctrl.f32_Torque_FeedBack;
            }
        }

        if (hill_hold.Gear_State == 1) //D挡
        {
//            if (hill_hold.Speed > (-10.0f))
//            {
//                hill_hold.Hill_Hold_D_En = TRUE;
//            }

              hill_hold.Hill_Hold_D_En = TRUE; //金彭要求上电后溜即进防溜坡
        }
        else
        {
            hill_hold.Hill_Hold_D_En = FALSE;
        }
        if (hill_hold.Gear_State == 2) //R挡
        {
//            if (hill_hold.Speed < (10.0f))
//            {
//                hill_hold.Hill_Hold_R_En = TRUE;
//            }
              hill_hold.Hill_Hold_R_En = TRUE; //金彭要求上电后溜即进防溜坡
        }
        else
        {
            hill_hold.Hill_Hold_R_En = FALSE;
        }

        //车辆静止  //金彭要求持续驻坡，故屏蔽此段
//        if ((ABS(hill_hold.Speed) < 20) && (ABS(hill_hold.Torque_Fdb) < 1))
//        {
//            if (FALSE == hill_hold.Vehicle_Stable)
//            {
//                Vehicle_Stable_Count++;
//                if (Vehicle_Stable_Count > 750)
//                {
//                    Vehicle_Stable_Count = 0;
//                    hill_hold.Vehicle_Stable = TRUE;
//                }
//            }
//        }
//        else
//        {
//            Vehicle_Stable_Count = 0;
//            hill_hold.Vehicle_Stable = FALSE;
//        }

        if ((FALSE == hill_hold.Hill_Hold_D_Flag) && (TRUE == hill_hold.Hill_Hold_D_En))
        {
            if ((hill_hold.Gear_State == 1) && (hill_hold.Break_State == 0) \
             && (ABS(hill_hold.Torque_Cmd) < 1) && (hill_hold.Speed < (-50.0)))
            {
                hill_hold.Hill_Hold_D_Flag = TRUE;
            }
        }
        if (TRUE == hill_hold.Hill_Hold_D_Flag)
        {
            if ((hill_hold.Gear_State != 1) || (hill_hold.Break_State == 1) \
                || (hill_hold.Torque_Cmd > hill_hold.Torque_Fdb)\
                || (TRUE == hill_hold.Vehicle_Stable))
            {
                hill_hold.Hill_Hold_D_Flag = FALSE;
            }
        }

        if ((FALSE == hill_hold.Hill_Hold_R_Flag) && (TRUE == hill_hold.Hill_Hold_R_En))
        {
            if ((hill_hold.Gear_State == 2) && (hill_hold.Break_State == 0) \
            && (ABS(hill_hold.Torque_Cmd) < 1) && (hill_hold.Speed > (50.0f)))
            {
                hill_hold.Hill_Hold_R_Flag = TRUE;
            }
        }
        if (TRUE == hill_hold.Hill_Hold_R_Flag)
        {
            if ((hill_hold.Gear_State != 2) || (hill_hold.Break_State == 1) \
                || (hill_hold.Torque_Cmd < hill_hold.Torque_Fdb) \
                || (TRUE == hill_hold.Vehicle_Stable))
            {
                hill_hold.Hill_Hold_R_Flag = FALSE;
            }
        }
    }
    else
    {
        hill_hold.Hill_Hold_D_Flag = FALSE;
        hill_hold.Hill_Hold_R_Flag = FALSE;
    }

		Hill_Hold_TimCnt();		//驻坡计时

//    if ((TRUE == hill_hold.Hill_Hold_D_Flag) && (FALSE == hill_hold.OverTimFlag))
	if (TRUE == hill_hold.Hill_Hold_D_Flag) //金彭要求持续驻坡，故不加时间超时
    {
        work_cmd_analog.Mode_Cmd = cSpeedLoopMode;
        work_cmd_analog.runComd = 1;

        if (ad_avrg.Temp_IGBT < 70)
        {
            work_cmd_analog.Speed_Cmd = 0;
        }
        else
        {
            work_cmd_analog.Speed_Cmd = 200;
        }
    }
}

#endif




