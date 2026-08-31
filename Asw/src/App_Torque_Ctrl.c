#ifndef APP_TORQUE_CTRL_C
#define APP_TORQUE_CTRL_C

// 头文件
//============================================
#include "main.h"
#include "App_Max_Torque_Table.h"

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：扭矩控制数值初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Torque_Ctrl_Init(TORQUE_CTRL_STRUCT* mc_trq_handle)
{
    mc_trq_handle->f32_External_Char_Torque = 0;
    mc_trq_handle->f32_Fault_Limit_Coeff    = 0;
    mc_trq_handle->f32_Power_Limit_Torque   = 0;
    mc_trq_handle->f32_Torque_Limit_Value   = 0;
    mc_trq_handle->f32_Torque_Cmd_Limit     = 0;
    mc_trq_handle->f32_Torque_Cmd_SpeedLoop = 0;
    mc_trq_handle->f32_Torque_Cmd_Filter    = 0;

    mc_trq_handle->f32_Torque_FeedBack = 0;
    mc_trq_handle->u16_Torque_Dir      = 0U;

    mc_trq_handle->mTr_el_Filter = (1.0f / (2.0f * PI * Param_Cfg_Data.str.el_torque_cutfreq * 0.01f));        // 电动滤波截止频率
    mc_trq_handle->mTr_el_Filter = ((TORQ_TASK_TS) / (mc_trq_handle->mTr_el_Filter + (TORQ_TASK_TS)));
    mc_trq_handle->mTr_ge_Filter = (1.0f / (2.0f * PI * Param_Cfg_Data.str.ge_torque_cutfreq * 0.01f));        // 发电滤波截止频率
    mc_trq_handle->mTr_ge_Filter = ((TORQ_TASK_TS) / (mc_trq_handle->mTr_ge_Filter + (TORQ_TASK_TS)));

    mc_trq_handle->filter_coeff = mc_trq_handle->mTr_el_Filter;
}


/*********************************************************************
 * 功能描述：外特性扭矩限制计算
 * 输入参数：转速
 * 输出参数：外特性扭矩限值
 ********************************************************************/
void External_Char_Calc(void)
{
    Uint16 u16_array_index = 0;
    float  f32_tor_front   = 0;
    float  f32_tor_behind  = 0;
    float  table_speed     = 0;

    if (speed_calc.Speed_Table < 0)
    {
        table_speed = 0 - (speed_calc.Speed_Table);
    }
    else
    {
        table_speed = speed_calc.Speed_Table;
    }

    u16_array_index = (Uint16)(table_speed / (TRQ_LIMIT_STEP));

    /****************************接收扭矩外特性************************************************/

    f32_tor_front  = ((float)Torque_Max_Table[u16_array_index] * 0.1f);
    f32_tor_behind = ((float)Torque_Max_Table[u16_array_index + 1U] * 0.1f);

    if (f32_tor_front < 0)
    {
        f32_tor_front = 0;
    }
    if (f32_tor_behind < 0)
    {
        f32_tor_behind = 0;
    }
    torque_ctrl.f32_External_Char_Torque = f32_tor_front - (((f32_tor_front - f32_tor_behind) * (table_speed - ((TRQ_LIMIT_STEP)*u16_array_index))) / ((TRQ_LIMIT_STEP)));
    torque_ctrl.f32_External_Char_Torque = torque_ctrl.f32_External_Char_Torque * 0.8;
}

/*********************************************************************
 * 功能描述：故障降功率计算计算
 * 输入参数：故障信息，温度，电压，电流
 * 输出参数：故障降功率系数
 ********************************************************************/
void Fault_Limit_Calc(void)
{
    float f32_Torque_Limit = 1;
    float f32_Limit_Value  = 0;

    if ((Diagnose_Fault.bit.Tpcu_Circuit_Fault == TRUE) || (Diagnose_Fault.bit.Tmotor_Circuit_Fault == TRUE) || (Diagnose_Fault.bit.Tigbt_Circuit_Fault == TRUE))
    {
        f32_Torque_Limit = f32_Torque_Limit * 0.5f; /*控制器温度传感器、电机温度传感器、IGBT温度传感器限外特性*/
    }

    if (System_Warn.bit.Speed_Warn == TRUE) /*电机超速*/
    {
        f32_Limit_Value = ((float)Param_Cfg_Data.str.speed_limit_stop) - speed_calc.Speed_20ms_ABS;
        if (f32_Limit_Value < 0)
        {
            f32_Limit_Value = 0;
        }
        f32_Torque_Limit = (f32_Torque_Limit * (f32_Limit_Value / ((float)Param_Cfg_Data.str.speed_limit_stop - (float)Param_Cfg_Data.str.speed_limit_start)));        //（7500-7000）
    }

    if (System_Warn.bit.Tmotor_Warn == TRUE) /*电机过温*/
    {
        f32_Limit_Value = Param_Cfg_Data.str.motor_limit_stop - ad_avrg.Temp_Motor_Big;
        if (f32_Limit_Value < 0)
        {
            f32_Limit_Value = 0;
        }
        f32_Torque_Limit = f32_Torque_Limit * f32_Limit_Value / ((float)Param_Cfg_Data.str.motor_limit_stop - (float)Param_Cfg_Data.str.motor_limit_start);        //(180-170)
    }

    if (System_Warn.bit.Tpcu_Warn == TRUE) /*pcu过温*/
    {
        f32_Limit_Value = Param_Cfg_Data.str.heatsink_limit_stop - ad_avrg.Temp_HS;
        if (f32_Limit_Value < 0)
        {
            f32_Limit_Value = 0;
        }
        f32_Torque_Limit = f32_Torque_Limit * f32_Limit_Value / ((float)Param_Cfg_Data.str.heatsink_limit_stop - (float)Param_Cfg_Data.str.heatsink_limit_start);        //(95-85)
    }

    if (System_Warn.bit.Tigbt_Warn == TRUE) /*Igbt过温*/
    {
        f32_Limit_Value = Param_Cfg_Data.str.Tigbt_limit_stop - ad_avrg.Temp_IGBT;
        if (f32_Limit_Value < 0)
        {
            f32_Limit_Value = 0;
        }
        f32_Torque_Limit = f32_Torque_Limit * f32_Limit_Value / ((float)Param_Cfg_Data.str.Tigbt_limit_stop - (float)Param_Cfg_Data.str.Tigbt_limit_start);        //(105-85)
    }

    if (System_Warn.bit.Vbus_Under_Warn == TRUE) /*母线欠压*/
    {
        f32_Limit_Value = ad_avrg.Vdc - (CtrlCmd.udc_lower_limit_stop);
        if (f32_Limit_Value < 0)
        {
            f32_Limit_Value = 0;
        }
        f32_Torque_Limit = (f32_Torque_Limit * (f32_Limit_Value / ((float)CtrlCmd.udc_lower_limit_start - (float)CtrlCmd.udc_lower_limit_stop)));
    }

    if (System_Warn.bit.Vbus_Over_Warn == TRUE) /*母线过压*/
    {
        f32_Limit_Value = (CtrlCmd.udc_up_limit_stop) - ad_avrg.Vdc;
        if (f32_Limit_Value < 0)
        {
            f32_Limit_Value = 0;
        }
        f32_Torque_Limit = (f32_Torque_Limit * (f32_Limit_Value / ((float)CtrlCmd.udc_up_limit_stop - (float)CtrlCmd.udc_up_limit_start)));
    }

    if (f32_Torque_Limit <= 0)
    {
        f32_Torque_Limit = 0;
    }
    else if (f32_Torque_Limit >= 1)
    {
        f32_Torque_Limit = 1;
    }

    torque_ctrl.f32_Fault_Limit_Coeff = f32_Torque_Limit;
}

/*********************************************************************
 * 功能描述：功率限制计算
 * 输入参数：功率限值，转速
 * 输出参数：功率限制系数
 ********************************************************************/
void Power_Limit_Calc(void)
{
    //  0  500 1000 1500 2000 2500 3000 3500 4000 4500 5000 5500 6000 6500 7000 7500 8000 8500 9000 9500 10000 10500
    static Uint16 Power_coeff_Arr_60V[22] = {100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100};        //限功率系数，乘0.01
    static Uint16 Power_coeff_Arr_72V[22] = {100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100};        //限功率系数，乘0.01
    static Uint16 Power_coeff_Step        = 500;
    static float  Power_limit_coeff       = 1.0f;
    Uint16        u16_array_index         = 0;
    float         f32_tor_front           = 0;
    float         f32_tor_behind          = 0;
    float         max_power               = 0;
    float         f32_Power_Limit_Torque  = 0;
    float         speed                   = 1;

    u16_array_index = (Uint16)(speed_calc.Speed_20ms_ABS / Power_coeff_Step);
    if (u16_array_index > 20)        // 限制20，因为后面还有u16_array_index + 1U
    {
        u16_array_index = 20;
    }

    if (ad_avrg.Vdc > 66)        // if (Param_Cfg_Data.str.udc_select) //电压选择 72V
    {
        f32_tor_front  = ((float)Power_coeff_Arr_72V[u16_array_index] * 0.01f);
        f32_tor_behind = ((float)Power_coeff_Arr_72V[u16_array_index + 1U] * 0.01f);
    }
    else
    {
        f32_tor_front  = ((float)Power_coeff_Arr_60V[u16_array_index] * 0.01f);
        f32_tor_behind = ((float)Power_coeff_Arr_60V[u16_array_index + 1U] * 0.01f);
    }

    if (f32_tor_front < 0)
    {
        f32_tor_front = 0;
    }
    if (f32_tor_behind < 0)
    {
        f32_tor_behind = 0;
    }

    Power_limit_coeff = f32_tor_front - (((f32_tor_front - f32_tor_behind) * (speed_calc.Speed_20ms_ABS - ((Power_coeff_Step)*u16_array_index))) / (Power_coeff_Step));

    if ((speed_calc.Speed_20ms * work_cmd_task.Torque_Cmd) < 0)
    {
        max_power = (Param_Cfg_Data.str.power_max_neg) * 0.1f;
    }
    else
    {
        max_power = (Param_Cfg_Data.str.power_max) * 0.1f;
    }

    max_power = max_power * Power_limit_coeff;        //为了使得金彭台架上功率持平，加此系数

    //	switch (CtrlCmd.KGearFlag)
    //	{
    //	case R_GEAR:
    //			max_power = max_power * 1.0f;
    //			break;
    //	case L_GEAR:
    //			max_power = max_power * 0.6f;
    //			break;
    //	case M_GEAR:
    //			max_power = max_power * 0.8f;
    //			break;
    //	case H_GEAR:
    //			max_power = max_power * 1.0f;
    //			break;
    //	default:
    //			max_power = max_power * 1.0f;
    //			break;
    //	}

    if (speed_calc.Speed_20ms_ABS == 0)
    {
        speed = 1;
    }
    else
    {
        speed = speed_calc.Speed_20ms_ABS;
    }

    f32_Power_Limit_Torque = ((max_power * 9550) / speed);
    if (f32_Power_Limit_Torque > (Param_Cfg_Data.str.max_torque * 0.1))
    {
        torque_ctrl.f32_Power_Limit_Torque = (Param_Cfg_Data.str.max_torque * 0.1);
    }
    else
    {
        torque_ctrl.f32_Power_Limit_Torque = f32_Power_Limit_Torque;
    }
}

/*********************************************************************
 * 功能描述：最大扭矩限值计算
 * 输入参数：外特性扭矩限值、故障降功率系数、功率限制系数
 * 输出参数：限值后扭矩指令
 ********************************************************************/
void Max_Torque_Limit(void)
{
    float f32_Torque_Limit_Coeff = 0;
    float f32_Torque_Limit       = 0;
    float f32_Torque_Max         = 0;
    float f32_Torque_Min         = 0;

    f32_Torque_Limit_Coeff = (low_speed.mLs_Dep_T_Coeff < torque_ctrl.f32_Fault_Limit_Coeff) ? low_speed.mLs_Dep_T_Coeff : torque_ctrl.f32_Fault_Limit_Coeff;

    f32_Torque_Limit = (torque_ctrl.f32_External_Char_Torque * f32_Torque_Limit_Coeff);
    if (f32_Torque_Limit > torque_ctrl.f32_Power_Limit_Torque)
    {
        f32_Torque_Limit = torque_ctrl.f32_Power_Limit_Torque;
    }
    torque_ctrl.f32_Torque_Limit_Value = f32_Torque_Limit;

    f32_Torque_Max = f32_Torque_Limit;
    f32_Torque_Min = 0 - f32_Torque_Limit;

    if (work_cmd_task.Torque_Cmd > f32_Torque_Max)
    {
        torque_ctrl.f32_Torque_Cmd_Limit = f32_Torque_Max;
    }
    else if (work_cmd_task.Torque_Cmd < f32_Torque_Min)
    {
        torque_ctrl.f32_Torque_Cmd_Limit = f32_Torque_Min;
    }
    else
    {
        torque_ctrl.f32_Torque_Cmd_Limit = work_cmd_task.Torque_Cmd;
    }
}

/*********************************************************************
 * 功能描述：扭矩滤波计算
 * 输入参数：转速环输出扭矩指令
 * 输出参数：滤波后扭矩指令
 ********************************************************************/
void Torque_Filter_Calc(void)
{
    static float Trq_step = 0.0f;

    // if (ABS(torque_ctrl.f32_Torque_Cmd_Filter) < 1.0f)
    // {
    //     Trq_step = 0.02;
    // }
    // else if (ABS(torque_ctrl.f32_Torque_Cmd_Filter) < 10.0f)
    // {
    //     Trq_step = 0.03; // 1ms/0.03Nm  100ms/3Nm  700ms/21Nm
    // }
    // else
    // {
    //     Trq_step = 0.03;
    // }

    Trq_step = 0.02f;        // 1ms/0.02Nm  100ms/2Nm  1000ms/20Nm

    /**************************************** */
    if ((CtrlCmd.TGFlag == 0))        //为避免松转把有迟滞感，梯度加快2倍
    {
        Trq_step = Trq_step * 2.0f;
    }

    if (work_state.u16_Mode_Select == cTorqueLoopMode)
    {

        GIVE_SLOPE(torque_ctrl.f32_Torque_Cmd_SpeedLoop, torque_ctrl.f32_Torque_Cmd_Filter, Trq_step);
    }
    else if (work_state.u16_Mode_Select == cSpeedLoopMode)
    {
        GIVE_SLOPE(torque_ctrl.f32_Torque_Cmd_SpeedLoop, torque_ctrl.f32_Torque_Cmd_Filter, 2);
    }
}

/*********************************************************************
 * 功能描述：扭矩方向计算
 * 输入参数：根据转矩指令判断扭矩方向
 * 输出参数：扭矩方向指令
 ********************************************************************/
void Torque_Direction_Calc(void)
{
    if (torque_ctrl.f32_Torque_Cmd_Filter > 0)
    {
        torque_ctrl.u16_Torque_Dir = 0;
    }
    else if (torque_ctrl.f32_Torque_Cmd_Filter < 0)
    {
        torque_ctrl.u16_Torque_Dir = 1;
    }
}

/*********************************************************************
 * 功能描述：扭矩反馈计算
 * 输入参数：id、iq、isd、isq，扭矩指令
 * 输出参数：反馈扭矩
 ********************************************************************/
void Torque_Feedback(void)
{
#if 0
	static Uint16 Trq_Feedbk_Sum_Cnt = 0;
	static float32 Id_Sum = 0.0f;
	static float32 Iq_Sum = 0.0f;
	float32 Id_Value = 0.0f;
	float32 Iq_Value = 0.0f;
	float32 Id_Ave = 0.0f;
	float32 Iq_Ave = 0.0f;

    float32 Iphase = 0.0f;
    float32 Iphase_Act = 0.0f;
	float32 f32_Trq_Fb_Cal = 0.0f;
	//float64  Idq_Value = 0.0L;
	//float64  Iphase_Value = 0.0L;
	static Uint16 u16_Trq_Fb_Cnt = 0U;
	static Uint16 u16_Trq_Fb_Flg= 0U;

    if (park.Ds < 0.0f)
	{
    	Id_Value = (0.0f - park.Ds);
	}
    else
    {
    	Id_Value = park.Ds;
    }

	if (park.Qs < 0.0f)
	{
		Iq_Value = (0.0f - park.Qs);
	}
	else
	{
		Iq_Value = park.Qs;
	}

    Id_Sum += Id_Value;
    Iq_Sum += Iq_Value;
    Trq_Feedbk_Sum_Cnt ++;
    if (Trq_Feedbk_Sum_Cnt >= 50U)
    {
        Trq_Feedbk_Sum_Cnt = 0;
        Id_Ave = Id_Sum * 0.02f;
        Iq_Ave = Iq_Sum * 0.02f;
        Id_Sum = 0.0f;
        Iq_Sum = 0.0f;
    }

    Iphase = sqrtf(Id_Ave * Id_Ave + Iq_Ave * Iq_Ave);
    Iphase_Act = sqrtf(work_cmd_core.Isd_Cmd * work_cmd_core.Isd_Cmd + work_cmd_core.Isq_Cmd * work_cmd_core.Isq_Cmd);

    if (Iphase_Act <= 1.0f)
    {
        Iphase_Act = 1.0f;
    }

    if(fault_handle.u16_Close_Pwm_Flag == 0U)
    {
	    if((work_cmd_core.Mode_Cmd == cTorqueLoopMode) && (CanBus_Receive.u16_Can_EPB_State != 1U))
	    {
	    	if(u16_Trq_Fb_Flg == 0U)
	    	{
	    		f32_Trq_Fb_Cal = torque_ctrl.f32_Torque_Cmd_Filter;
	    	}
	    	else
	    	{
	    		u16_Trq_Fb_Cnt ++;
	    		f32_Trq_Fb_Cal = torque_ctrl.f32_Torque_Cmd_Filter;
	    		if(u16_Trq_Fb_Cnt >= 10000U)
	    		{
	    	    	u16_Trq_Fb_Cnt = 0U;
	    	    	u16_Trq_Fb_Flg = 0U;
	    		}
	    	}
	    }
	    else
	    {
	    	f32_Trq_Fb_Cal = torque_ctrl.f32_Torque_Cmd_Filter;
	    	u16_Trq_Fb_Flg = 1U;
	    	u16_Trq_Fb_Cnt = 0U;
	    }
	}
	else
	{
	    f32_Trq_Fb_Cal = 0U;
	    u16_Trq_Fb_Flg = 0U;
	    u16_Trq_Fb_Cnt = 0U;	
	}
    torque_ctrl.f32_Torque_FeedBack = (((Iphase * 100.0f) / Iphase_Act) * f32_Trq_Fb_Cal) / 100.0f;

    if (((torque_ctrl.f32_Torque_Cmd_Filter <= 5.0f) && (torque_ctrl.f32_Torque_Cmd_Filter >= -5.0f))
    && ((work_cmd.Torque_Cmd <= 5.0f) && (work_cmd.Torque_Cmd >= -5.0f)))
    {
    	torque_ctrl.f32_Torque_FeedBack = work_cmd.Torque_Cmd;
    }
#endif
    torque_ctrl.f32_Torque_FeedBack = torque_ctrl.f32_Torque_Cmd_Filter;
}

/*********************************************************************
 * 功能描述：防打滑限扭功能
 * 输入参数：转速、扭矩
 * 输出参数：扭矩
 ********************************************************************/
void Torque_Skid_Limit(void)
{
    static Uint16 u16_Speed_Skid_Flag      = 0;
    static Uint16 u16_Speed_Skid_Cnt       = 0;
    static Uint16 u16_Skid_Exit_Cnt        = 0;
    static int32  s32_Speed_Skid_New       = 0;
    static int32  s32_Speed_Skid_Old       = 0;
    static int32  s32_Speed_Skid_Deff      = 0;
    static int32  s32_Speed_Skid_Deff_Ave  = 0;
    static Uint16 u16_Skid_Deff_Table_Addr = 0;
    static int32  Speed_Skid_Deff_Table[2] = {0, 0};
    int32         s32_Skid_Deff_Sum        = 0;
    Uint16        i                        = 0;

    u16_Speed_Skid_Cnt++;
    if (u16_Speed_Skid_Cnt >= 5)        //计算转速变化率,5ms计算一次
    {
        u16_Speed_Skid_Cnt  = 0;
        s32_Speed_Skid_Old  = s32_Speed_Skid_New;
        s32_Speed_Skid_New  = speed_calc.Speed_20ms_ABS;
        s32_Speed_Skid_Deff = s32_Speed_Skid_New - s32_Speed_Skid_Old;

        if (u16_Skid_Deff_Table_Addr <= 2)
        {
            Speed_Skid_Deff_Table[u16_Skid_Deff_Table_Addr] = s32_Speed_Skid_Deff;
            u16_Skid_Deff_Table_Addr++;
            if (u16_Skid_Deff_Table_Addr >= 2)
            {
                u16_Skid_Deff_Table_Addr = 0;
            }
        }

        for (i = 0; i < 2; i++)
        {
            s32_Skid_Deff_Sum = s32_Skid_Deff_Sum + Speed_Skid_Deff_Table[i];
        }
        s32_Speed_Skid_Deff_Ave = ABS(s32_Skid_Deff_Sum * 0.5f);
    }

    if (speed_calc.Speed_20ms_ABS > 200)        //进入防打滑条件
    {
        if (s32_Speed_Skid_Deff_Ave > 100)
        {
            torque_ctrl.f32_Torque_Cmd_SpeedLoop = (torque_ctrl.f32_Torque_Cmd_Limit * 100) / s32_Speed_Skid_Deff_Ave;        //根据转速变化率大小进行限扭
            u16_Speed_Skid_Flag                  = 1;
            u16_Skid_Exit_Cnt                    = 0;
        }
        else if (s32_Speed_Skid_Deff_Ave < 50)
        {
            torque_ctrl.f32_Torque_Cmd_SpeedLoop = torque_ctrl.f32_Torque_Cmd_Limit;        //转速变化率小于一定值则不限扭
            if (u16_Speed_Skid_Flag == 1)
            {
                u16_Skid_Exit_Cnt++;
                if (u16_Skid_Exit_Cnt >= 200)        // 200ms后才退出防打滑标志
                {
                    u16_Skid_Exit_Cnt   = 0;
                    u16_Speed_Skid_Flag = 0;
                }
            }
        }
        else
        {
            if (u16_Speed_Skid_Flag == 0)
            {
                torque_ctrl.f32_Torque_Cmd_SpeedLoop = torque_ctrl.f32_Torque_Cmd_Limit;
                u16_Skid_Exit_Cnt                    = 0;
            }
            else
            {
                if ((ABS(torque_ctrl.f32_Torque_Cmd_SpeedLoop)) > (ABS(torque_ctrl.f32_Torque_Cmd_Limit)))
                {
                    torque_ctrl.f32_Torque_Cmd_SpeedLoop = torque_ctrl.f32_Torque_Cmd_Limit;        //取两者间较小值
                    u16_Skid_Exit_Cnt                    = 0;
                }
            }
        }
    }
    else
    {
        torque_ctrl.f32_Torque_Cmd_SpeedLoop = torque_ctrl.f32_Torque_Cmd_Limit;
        u16_Skid_Exit_Cnt                    = 0;
        u16_Speed_Skid_Flag                  = 0;
    }

    //    Param_Cfg_Data.str.dspower_rsv3 = u16_Speed_Skid_Flag;
    //    Param_Cfg_Data.str.dspower_rsv4 = s32_Speed_Skid_Deff_Ave;
}

#endif
