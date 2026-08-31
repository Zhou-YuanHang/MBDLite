#ifndef APP_CTRL_CMD_CALC_C
#define APP_CTRL_CMD_CALC_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：GPIO初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void CtrlCmd_Init(CTRL_CMD* CtrlCmd_handle)
{
    CtrlCmd_handle->Input_State.BrakeState     = 1;
    CtrlCmd_handle->Input_State.BackState      = 1;
    CtrlCmd_handle->Input_State.KGearState     = 1;
    CtrlCmd_handle->Input_State.SportState     = 1;
    CtrlCmd_handle->Input_State.CCSState       = 1;
    CtrlCmd_handle->Input_State.HDCState       = 1;
    CtrlCmd_handle->Input_State.ABSState       = 1;
    CtrlCmd_handle->Input_State.RepairState    = 1;
    CtrlCmd_handle->Input_State.AntiTheftState = 1;
    CtrlCmd_handle->Input_State.AdcSpeed       = 0.0f;

    CtrlCmd_handle->TGFlag                = 0;
    CtrlCmd_handle->Torque_Cmd            = 0.0f;
    CtrlCmd_handle->Gearwheel_TrqAdd      = 0.0f;
    CtrlCmd_handle->udc_lower_limit_start = 0;
    CtrlCmd_handle->udc_lower_limit_stop  = 0;
    CtrlCmd_handle->udc_up_limit_start    = 0;
    CtrlCmd_handle->udc_up_limit_stop     = 0;
    CtrlCmd_handle->KGearFlag             = 3;
    CtrlCmd.AntiTheftFlag                 = 0;
}

/*********************************************************************
 * 功能描述：周期10ms获取GPIO输入
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void CtrlCmd_Get_Input(void)
{
    //    CtrlCmd.Input_State.AntiTheftState = Gpio_Input_Signal.str.Gpio_AntiTheftSignal.signal;
    //    CtrlCmd.Input_State.RepairState = Gpio_Input_Signal.str.Gpio_RepairSignal.signal;
    //    CtrlCmd.Input_State.HDCState = Gpio_Input_Signal.str.Gpio_HDCSignal.signal;
    //    CtrlCmd.Input_State.ABSState = Gpio_Input_Signal.str.Gpio_ABSSignal.signal;
    //    CtrlCmd.Input_State.CCSState = Gpio_Input_Signal.str.Gpio_CCSSignal.signal;
    //    CtrlCmd.Input_State.SportState = Gpio_Input_Signal.str.Gpio_SportSignal.signal;
    //    CtrlCmd.Input_State.KGearState = Gpio_Input_Signal.str.Gpio_KGearSignal.signal;
    CtrlCmd.Input_State.BackState = Gpio_Input_Signal.str.Gpio_BackSignal.signal;
    // CtrlCmd.Input_State.BrakeState = Gpio_Input_Signal.str.Gpio_BrakeSignal.signal;
    CtrlCmd.Input_State.AdcSpeed = ad_obj.V_Acc1.Digital_Value / 4095.0 * 5;
}

/*********************************************************************
 * 功能描述：模式选择
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void CtrlCmd_Mode_Seclect(void)
{
    static Uint16 Standby_Flag = 0;
    static Uint16 TimeCnt      = 0;

    if ((0 == check_self.u16_Over_Flag) || (Precharge_Data.precharge_over_flag == 0))
    {
        work_cmd_analog.runComd    = 0;
        work_cmd_analog.Mode_Cmd   = cNoneMode;
        work_cmd_analog.Torque_Cmd = 0;
    }
    else
    {
        if ((speed_calc.u16_High_Spd_Zero_Trq_Flag == 0) && (ABS(torque_ctrl.f32_Torque_Cmd_Filter) < 1.0) && (ABS(work_cmd_analog.Torque_Cmd) < 1.0) && (CtrlCmd.TGFlag == FALSE))
        {
            TimeCnt++;
            if (TimeCnt >= 500)        // 车辆停下5s，关管
            {
                TimeCnt      = 500;
                Standby_Flag = TRUE;
            }
        }
        else
        {
            TimeCnt      = 0;
            Standby_Flag = FALSE;
        }

        if ((P_GEAR == CtrlCmd.KGearFlag) || (TRUE == Standby_Flag))
        {
            work_cmd_analog.runComd    = 0;
            work_cmd_analog.Mode_Cmd   = cNoneMode;
            work_cmd_analog.Torque_Cmd = 0;
        }
        else
        {
            work_cmd_analog.runComd    = 1;
            work_cmd_analog.Mode_Cmd   = cTorqueLoopMode;
            work_cmd_analog.Torque_Cmd = CtrlCmd.Torque_Cmd;
        }

        if (speed_calc.Speed_20ms_ABS > 1000)        // 防止高速关管
        {
            work_cmd_analog.runComd = 1;
        }
    }
}

/*********************************************************************
 * 功能描述：转把故障检查
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void CtrlCmd_TwistGrip_Fault_Check(void)
{
    static Uint16 Fault_Check_Start_Flag = 0;

    // 转把启动飞车判断
    if ((CtrlCmd.Input_State.AdcSpeed > TWISTGRIP_UP) && (Fault_Check_Start_Flag == FALSE))        // 拧动转把，油门信号＞1.1
    {
        System_Warn.bit.TwistGrip_Warn = TRUE;        // 如果上电后，一直有转把信号，则判断转把故障
    }
    else
    {
        System_Warn.bit.TwistGrip_Warn = FALSE;
        Fault_Check_Start_Flag         = TRUE;
    }

    if (TRUE == Fault_Check_Start_Flag)        // 如果上电后转把正常，则开始监测转把故障
    {
        // 转把故障判断
        if ((CtrlCmd.Input_State.AdcSpeed > TWISTGRIP_VTH_HIGH) || (CtrlCmd.Input_State.AdcSpeed < TWISTGRIP_VTH_UP))        // 超出0.5~4.5V的范围，判断为转把故障
        {
            Diagnose_Fault.bit.TwistGrip_Fault = TRUE;
        }
        else
        {
            Diagnose_Fault.bit.TwistGrip_Fault = FALSE;
        }
    }
}

/*********************************************************************
 * 功能描述：输入处理函数10ms
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void CtrlCmd_Calc()
{
    static Uint16 T_cnt            = 0;
    static Uint16 Brake_State_Old  = 0;
    static Uint16 Brake_In_Flag    = 0;
    static Uint16 PInitState       = 0;
    static float  Trq_External_Max = 0.0f;
    static Uint16 Fault_Stay_Flag  = 0;

    static Uint16 Time_cnt = 0;

    if ((work_state.u16_Mode_Select_Before == POWER_ON) && (work_state.u16_Work_State == STANDBY) && (0 == PInitState))
    {
        if (speed_calc.Speed_20ms_ABS > 20)
        {
            CtrlCmd.KGearFlag = H_GEAR;
        }
        else
        {
            // CtrlCmd.KGearFlag = P_GEAR;
        }
        PInitState = 1;
    }

    if (T_cnt >= PTIME)        // 车辆停下，记时60s进入P档
    {
        // CtrlCmd.KGearFlag = P_GEAR;
        T_cnt = 0;
    }

    if ((CtrlCmd.KGearFlag == P_GEAR) && (1 == check_self.u16_Over_Flag))        // P挡退出策略，踩一下刹车即退出P挡,需要关联自检完成标志
    {
        if ((FALSE == Brake_State_Old) && (TRUE == CtrlCmd.Input_State.BrakeState))        // 踩下刹车
        {
            Brake_In_Flag = TRUE;
        }

        if ((TRUE == Brake_In_Flag) && (FALSE == CtrlCmd.Input_State.BrakeState))        // 松开刹车则退出P挡
        {
            CtrlCmd.KGearFlag = M_GEAR;        // 退出P档进中速档
            Brake_In_Flag     = FALSE;
            T_cnt             = 0;
        }
    }
    Brake_State_Old = CtrlCmd.Input_State.BrakeState;
    // CtrlCmd.KGearFlag = H_GEAR; // 退出P档进中速档
    if (CtrlCmd.Input_State.AdcSpeed > TWISTGRIP_UP)        // 大于1.1V，有转把信号
    {
        T_cnt          = 0;
        CtrlCmd.TGFlag = TRUE;        // 转把信号置TRUE

        if (P_GEAR != CtrlCmd.KGearFlag)
        {
            if (0 == CtrlCmd.Input_State.BrakeState)
            {
                CtrlCmd.Input_State.AdcSpeed = 0;        // 刹车则扭矩给0
            }
        }
        else
        {
            CtrlCmd.Input_State.AdcSpeed = 0;        // 在p档，扭矩给0
        }
    }
    else
    {
        CtrlCmd.TGFlag = FALSE;
        if (0 == CtrlCmd.Input_State.BrakeState)
        {
            T_cnt = 0;        // 刹车则扭矩给0
        }
        else
        {
            T_cnt++;
        }
        if (1 == CtrlCmd_Vehicle_Stable(500))
        {
            if ((CtrlCmd.Input_State.BackState == 0) && (CtrlCmd.KGearFlag != P_GEAR))
            {
                CtrlCmd.KGearFlag = R_GEAR;
            }
            else
            {
                CtrlCmd.KGearFlag = H_GEAR;        // 退出P档进中速档
            }

            CtrlCmd.AntiTheftFlag = ((1 == CtrlCmd.Input_State.AntiTheftState) ? FALSE : TRUE);        // 防盗
        }
    }

    //    if ((0 == CtrlCmd.Input_State.KGearState) && (CtrlCmd.KGearFlag != P_GEAR))
    //    {
    //        CtrlCmd.KGearFlag++;
    //        CtrlCmd.KGearFlag = CtrlCmd.KGearFlag % 3 + 1;
    //    }

    // 故障处理
    if ((TRUE == Diagnose_Fault.bit.TwistGrip_Fault) || (TRUE == System_Fault.bit.Vbus_Under_Fault) || (TRUE == System_Fault.bit.Vbus_Over_Fault) || (TRUE == System_Fault.bit.TZ_Fault) ||
        (TRUE == System_Warn.bit.TwistGrip_Warn))
    {
        CtrlCmd.Input_State.AdcSpeed = 0.0f;
        CtrlCmd.Torque_Cmd           = 0.0f;
        Time_cnt                     = 0;
    }
    else if (TRUE == CtrlCmd.TGFlag)        // 大于1.1V，有转把信号
    {
        // CtrlCmd.Gearwheel_TrqAdd = 0.70;
        CtrlCmd.Gearwheel_TrqAdd = 0.0;
        CtrlCmd_Trq_Calc();
        Time_cnt = 0;
    }
    else
    {
        Time_cnt++;
        Trq_External_Max = torque_ctrl.f32_External_Char_Torque;
        if (Trq_External_Max > Param_Cfg_Data.str.max_torque * 0.1)
        {
            Trq_External_Max = Param_Cfg_Data.str.max_torque * 0.1;        // 20Nm
        }

        CtrlCmd.Gearwheel_TrqAdd = Trq_External_Max * 0.035;        // 靠齿扭矩最大为20*0.035 = 0.75
        if (CtrlCmd.Gearwheel_TrqAdd < 0.3)
        {
            CtrlCmd.Gearwheel_TrqAdd = 0.3;
        }
        else if (CtrlCmd.Gearwheel_TrqAdd > 0.70)
        {
            CtrlCmd.Gearwheel_TrqAdd = 0.70;
        }

        if (speed_calc.Speed_20ms_ABS < 100)
        {
            CtrlCmd.Gearwheel_TrqAdd = 0.050f;        // 防止举升时转动
        }

        // CtrlCmd.Gearwheel_TrqAdd = 0.5f;

        if (Time_cnt >= 80)        // 800ms后靠齿扭矩降为0
        {
            Time_cnt                 = 80;
            CtrlCmd.Gearwheel_TrqAdd = CtrlCmd.Gearwheel_TrqAdd * 0.1;
        }

        CtrlCmd.Gearwheel_TrqAdd = 0.0f;

        if (P_GEAR == CtrlCmd.KGearFlag)        // P挡扭矩给0
        {
            GIVE_SLOPE(0.0, CtrlCmd.Torque_Cmd, 1);
        }
        else
        {
            if (CtrlCmd.KGearFlag == R_GEAR)
            {
                if (speed_calc.Speed_20ms < -100)
                {
                    GIVE_SLOPE(0.0, CtrlCmd.Torque_Cmd, 1);        // 防止发电，超过100rpm，扭矩给0
                }
                else
                {
                    GIVE_SLOPE(CtrlCmd.Gearwheel_TrqAdd, CtrlCmd.Torque_Cmd, 1);        // 反装电机，倒挡给0.5Nm的靠齿扭矩
                    // GIVE_SLOPE(0.5, CtrlCmd.Torque_Cmd, 1); // 反装电机，倒挡给0.5Nm的靠齿扭矩
                }
            }
            else
            {
                if (speed_calc.Speed_20ms > 100)
                {
                    GIVE_SLOPE(0.0, CtrlCmd.Torque_Cmd, 1);        // 防止发电，超过100rpm，扭矩给0
                }
                else
                {
                    GIVE_SLOPE((0 - CtrlCmd.Gearwheel_TrqAdd), CtrlCmd.Torque_Cmd, 1);        // 反装电机，前进挡给-0.5Nm的靠齿扭矩
                    // GIVE_SLOPE(-0.5, CtrlCmd.Torque_Cmd, 1); // 反装电机，倒挡给0.5Nm的靠齿扭矩
                }
            }
        }
    }

    if ((TRUE == System_Fault.bit.Vbus_Under_Fault) || (TRUE == System_Fault.bit.Vbus_Over_Fault))
    {
        Fault_Stay_Flag = 1;
    }
    else if (0 == CtrlCmd.TGFlag)        //松转把才可以恢复
    {
        Fault_Stay_Flag = 0;
    }

    if (Fault_Stay_Flag == 1)        //故障触发后扭矩限到0
    {
        CtrlCmd.Torque_Cmd = 0.0f;
    }
}

/*********************************************************************
 * 功能描述：电压选择
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void CtrlCmd_Udc_Select(void)
{
    //    if (UDC_SELECT) // 电压选择 72V
    //    {
    //        CtrlCmd.udc_lower_limit_start = Param_Cfg_Data.str.udc_lower_limit_start_72V; // 欠压警告65~63V
    //        CtrlCmd.udc_lower_limit_stop = Param_Cfg_Data.str.udc_lower_limit_stop_72V;
    //        CtrlCmd.udc_up_limit_start = Param_Cfg_Data.str.udc_up_limit_start_72V; // 过压警告91~93V
    //        CtrlCmd.udc_up_limit_stop = Param_Cfg_Data.str.udc_up_limit_stop_72V;
    //    }
    //    else // 电压选择 60V
    //    {
    //        CtrlCmd.udc_lower_limit_start = Param_Cfg_Data.str.udc_lower_limit_start; // 欠压警告54~52V
    //        CtrlCmd.udc_lower_limit_stop = Param_Cfg_Data.str.udc_lower_limit_stop;
    //        CtrlCmd.udc_up_limit_start = Param_Cfg_Data.str.udc_up_limit_start; // 过压警告76~78V
    //        CtrlCmd.udc_up_limit_stop = Param_Cfg_Data.str.udc_up_limit_stop;
    //    }

    if (Param_Cfg_Data.str.command_source == ANALOG)
    {
        CtrlCmd.udc_lower_limit_start = 54;        // 欠压警告54~52V
        CtrlCmd.udc_lower_limit_stop  = 52;
        CtrlCmd.udc_up_limit_start    = 91;        // 过压警告76~78V
        CtrlCmd.udc_up_limit_stop     = 93;
    }
    else
    {
        CtrlCmd.udc_lower_limit_start = 20;        // 欠压警告54~52V
        CtrlCmd.udc_lower_limit_stop  = 10;
        CtrlCmd.udc_up_limit_start    = 91;        // 过压警告76~78V
        CtrlCmd.udc_up_limit_stop     = 93;
    }
}

/*********************************************************************
 * 功能描述：防盗策略
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void CtrlCmd_AntiTheft(void)
{
    if (TRUE == CtrlCmd.AntiTheftFlag)
    {
        work_cmd_analog.Mode_Cmd  = cSpeedLoopMode;
        work_cmd_analog.Speed_Cmd = 0;        // 目标转速为0
        work_cmd_analog.runComd   = 1;
    }
}

/*********************************************************************
 * 功能描述：陡坡缓降策略
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void CtrlCmd_HDC(void)
{
    static Uint16 HDC_State_Old = 0;
    static Uint16 HDC_State_New = 0;
    static float  Speed_Cmd     = 0.0f;

    //    HDC_State_New = CtrlCmd.Input_State.HDCFlag;
    //
    //    if ((HDC_State_New == 1) && (HDC_State_Old == 0))
    //    {
    //        Speed_Cmd = -1500;//speed_calc.Speed_20ms; // 记录陡坡缓降按键按下时刻的转速作为目标转速
    //
    //        if (Speed_Cmd > 0)
    //        {
    //            Speed_Cmd = 0; // R挡不做陡坡缓降
    //        }
    //    }
    //
    //    HDC_State_Old = CtrlCmd.Input_State.HDCFlag;

    if ((0 == CtrlCmd.Input_State.HDCState) && (FALSE == CtrlCmd.TGFlag) && (FALSE == CtrlCmd.Input_State.BrakeState))
    {
        work_cmd_analog.Mode_Cmd = cSpeedLoopMode;
        work_cmd_analog.runComd  = 1;

        if (MOTORDIR)        // 电机正装
        {
            work_cmd_analog.Speed_Cmd = 1200;        // Speed_Cmd;
        }
        else
        {
            work_cmd_analog.Speed_Cmd = -1200;        // Speed_Cmd;
        }
    }
}

/*********************************************************************
 * 功能描述：车辆静止判断
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
Uint16 CtrlCmd_Vehicle_Stable(Uint16 Speed)
{
    static Uint16 VehStable_Count     = 0;
    static Uint16 Vehicle_Stable_Flag = 0;

    // 判断车辆静止
    if ((speed_calc.Speed_20ms_ABS < Speed) && (ABS(torque_ctrl.f32_Torque_FeedBack) < 1.0))
    {
        if (FALSE == Vehicle_Stable_Flag)
        {
            VehStable_Count++;
            if (VehStable_Count > 5)
            {
                VehStable_Count     = 0;
                Vehicle_Stable_Flag = TRUE;
            }
        }
    }
    else
    {
        VehStable_Count     = 0;
        Vehicle_Stable_Flag = FALSE;
    }
    return Vehicle_Stable_Flag;
}

/*********************************************************************
 * 功能描述：车辆速度限制
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void CtrlCmd_Trq_Calc(void)
{
    //   0  250  500  750 1000 1250 1500 1750 2000 2250 2500 2750 3000 3250 3500 3750 4000 4250 4500 4750 5000 5250 5500 5750 6000 6250 6500 6750 7000 7250 7500 7750 8000 8250 8500 8750 9000 9250 9500
    //   9750 10000 10250
    static Uint16 Trq_coeff_Arr_HSP_60V[42]  = {100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100,
                                               100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 70,  20,  0,   0,   0,   0,   0,   0,   0};        //高速挡油门曲线100%
    static Uint16 Trq_coeff_Arr_HSP_72V[42]  = {100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100,
                                               100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 50,  10,  0,   0,   0,   0};        //高速挡油门曲线100%
    static Uint16 Trq_coeff_Arr_MSP_60V[42]  = {80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80,
                                               80, 80, 80, 80, 80, 80, 80, 30, 3,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0};        //中速挡油门曲线80%
    static Uint16 Trq_coeff_Arr_MSP_72V[42]  = {80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80,
                                               80, 80, 80, 80, 80, 80, 80, 80, 80, 30, 3,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0};        //中速挡油门曲线80%
    static Uint16 Trq_coeff_Arr_LSP_60V[42]  = {60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
                                               20, 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0};        //低速挡油门曲线60%
    static Uint16 Trq_coeff_Arr_LSP_72V[42]  = {60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
                                               60, 30, 6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0};        //低速挡油门曲线60%
    static Uint16 Trq_coeff_Arr_Back_60V[42] = {92, 88, 75, 62, 49, 36, 23, 10, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                                0,  0,  0,  0,  0,  0,  0,  0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};        //倒挡油门曲线
    static Uint16 Trq_coeff_Arr_Back_72V[42] = {96, 88, 75, 62, 49, 36, 23, 10, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                                0,  0,  0,  0,  0,  0,  0,  0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};        //倒挡油门曲线
    static Uint16 Trq_coeff_Step             = 250;
    static float  Trq_limit_coeff            = 1.0f;
    Uint16        u16_array_index            = 0;
    float         f32_tor_front              = 0;
    float         f32_tor_behind             = 0;
    static float  Trq_Cmd                    = 0.0f;

    Trq_Cmd = (CtrlCmd.Input_State.AdcSpeed - TWISTGRIP_UP) / (TWISTGRIP_HIGH - TWISTGRIP_UP) * torque_ctrl.f32_External_Char_Torque;        // 扭矩曲线
    if (Trq_Cmd > torque_ctrl.f32_External_Char_Torque)
    {
        Trq_Cmd = torque_ctrl.f32_External_Char_Torque;
    }
    else if (Trq_Cmd < CtrlCmd.Gearwheel_TrqAdd)
    {
        Trq_Cmd = CtrlCmd.Gearwheel_TrqAdd;        // 靠齿扭矩
    }
    else
    {
    }

    u16_array_index = (Uint16)(speed_calc.Speed_20ms_ABS / Trq_coeff_Step);
    if (u16_array_index > 40)        //限制40，因为后面还有u16_array_index + 1U
    {
        u16_array_index = 40;
    }

    // CtrlCmd.KGearFlag = H_GEAR; //
    // CtrlCmd.Input_State.BackState = 0;

    if (ad_avrg.Vdc > 67)        // if (UDC_SELECT) // 电压选择 72V
    {
        switch (CtrlCmd.KGearFlag)
        {
        case R_GEAR:
            f32_tor_front  = ((float)Trq_coeff_Arr_Back_72V[u16_array_index] * 0.01f);
            f32_tor_behind = ((float)Trq_coeff_Arr_Back_72V[u16_array_index + 1U] * 0.01f);
            break;
        case L_GEAR:
            f32_tor_front  = ((float)Trq_coeff_Arr_HSP_72V[u16_array_index] * 0.01f);
            f32_tor_behind = ((float)Trq_coeff_Arr_HSP_72V[u16_array_index + 1U] * 0.01f);
            break;
        case M_GEAR:
            f32_tor_front  = ((float)Trq_coeff_Arr_HSP_72V[u16_array_index] * 0.01f);
            f32_tor_behind = ((float)Trq_coeff_Arr_HSP_72V[u16_array_index + 1U] * 0.01f);
            break;
        case H_GEAR:
            f32_tor_front  = ((float)Trq_coeff_Arr_HSP_72V[u16_array_index] * 0.01f);
            f32_tor_behind = ((float)Trq_coeff_Arr_HSP_72V[u16_array_index + 1U] * 0.01f);
            break;
        default:
            f32_tor_front  = ((float)Trq_coeff_Arr_HSP_72V[u16_array_index] * 0.01f);
            f32_tor_behind = ((float)Trq_coeff_Arr_HSP_72V[u16_array_index + 1U] * 0.01f);
            break;
        }
    }
    else
    {
        switch (CtrlCmd.KGearFlag)
        {
        case R_GEAR:
            f32_tor_front  = ((float)Trq_coeff_Arr_Back_60V[u16_array_index] * 0.01f);
            f32_tor_behind = ((float)Trq_coeff_Arr_Back_60V[u16_array_index + 1U] * 0.01f);
            break;
        case L_GEAR:
            f32_tor_front  = ((float)Trq_coeff_Arr_HSP_60V[u16_array_index] * 0.01f);
            f32_tor_behind = ((float)Trq_coeff_Arr_HSP_60V[u16_array_index + 1U] * 0.01f);
            break;
        case M_GEAR:
            f32_tor_front  = ((float)Trq_coeff_Arr_HSP_60V[u16_array_index] * 0.01f);
            f32_tor_behind = ((float)Trq_coeff_Arr_HSP_60V[u16_array_index + 1U] * 0.01f);
            break;
        case H_GEAR:
            f32_tor_front  = ((float)Trq_coeff_Arr_HSP_60V[u16_array_index] * 0.01f);
            f32_tor_behind = ((float)Trq_coeff_Arr_HSP_60V[u16_array_index + 1U] * 0.01f);
            break;
        default:
            f32_tor_front  = ((float)Trq_coeff_Arr_HSP_60V[u16_array_index] * 0.01f);
            f32_tor_behind = ((float)Trq_coeff_Arr_HSP_60V[u16_array_index + 1U] * 0.01f);
            break;
        }
    }

    if (f32_tor_front < 0)
    {
        f32_tor_front = 0;
    }
    if (f32_tor_behind < 0)
    {
        f32_tor_behind = 0;
    }

    Trq_limit_coeff = f32_tor_front - (((f32_tor_front - f32_tor_behind) * (speed_calc.Speed_20ms_ABS - ((Trq_coeff_Step)*u16_array_index))) / ((Trq_coeff_Step)));

    Trq_Cmd = Trq_Cmd * Trq_limit_coeff;

    if ((R_GEAR == CtrlCmd.KGearFlag) && (0 == CtrlCmd.Input_State.BackState))        // 倒挡切换完成，则扭矩取反
    {
        CtrlCmd.Torque_Cmd = Trq_Cmd * (-1);
    }
    else if (((R_GEAR != CtrlCmd.KGearFlag) && (0 == CtrlCmd.Input_State.BackState)) || ((R_GEAR == CtrlCmd.KGearFlag) && (1 == CtrlCmd.Input_State.BackState)))        // 倒挡没切换完成，则扭矩为0
    {
        CtrlCmd.Torque_Cmd = 0;
    }
    else
    {
        CtrlCmd.Torque_Cmd = Trq_Cmd;
    }

    if (MOTORDIR)        // 电机正装
    {
        CtrlCmd.Torque_Cmd = CtrlCmd.Torque_Cmd;
    }
    else
    {
        CtrlCmd.Torque_Cmd = CtrlCmd.Torque_Cmd * (-1);
    }
}

#endif
