#ifndef APP_CTRL_TACTIC_C
#define APP_CTRL_TACTIC_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************
 *功能：工作状态数据初始化
 *输入：None
 *输出：None
 **********************************************************/
void Work_State_Init(WORK_STATE_STRUCT* work_state_handle)
{
    work_state_handle->u16_Work_State          = POWER_ON;
    work_state_handle->u16_Work_State_Before   = POWER_ON;
    work_state_handle->u16_Mode_Select         = cNoneMode;
    work_state_handle->u16_Mode_Select_Before  = cNoneMode;
    work_state_handle->u16_Igbt_Work_Flag      = 0;
    work_state_handle->u16_Core_Reset_Flag     = 0;
    work_state_handle->u16_Speed_Enable        = 0;
    work_state_handle->u16_Torque_Enable       = 0;
    work_state_handle->u16_CurrentEnable       = 0;
    work_state_handle->u16_TestBed_Work_Enable = 0;
}

/*********************************************************
 *功能：工作指令数据初始化
 *输入：None
 *输出：None
 **********************************************************/
void Work_Cmd_Init(WORK_CMD_STRUCT* work_cmd_handle)
{
    work_cmd_handle->runComd      = 0;
    work_cmd_handle->disChargeCmd = 0;
    work_cmd_handle->dirMode      = 0;
    work_cmd_handle->driveMode    = 0;
    work_cmd_handle->Mode_Cmd     = cNoneMode;

    work_cmd_handle->Torque_Cmd  = 0;
    work_cmd_handle->Speed_Cmd   = 0;
    work_cmd_handle->Current_Cmd = 0;
    work_cmd_handle->Theta_Cmd   = 0;
    work_cmd_handle->Isd_Cmd     = 0;
    work_cmd_handle->Isq_Cmd     = 0;
    work_cmd_handle->Freq_Cmd    = 0;
}

/*********************************************************
 *功能：工作指令给定
 *输入：None
 *输出：None
 **********************************************************/
void Work_Cmd_Judge(void)
{
    switch (Param_Cfg_Data.str.command_source)
    {
    case VEHICLE:
        if (work_cmd_vehicle.runComd == 1)
        {
            work_cmd_source.runComd      = 1;
            work_cmd_source.disChargeCmd = work_cmd_vehicle.disChargeCmd;
            work_cmd_source.Mode_Cmd     = cTorqueLoopMode;
            work_cmd_source.Torque_Cmd   = work_cmd_vehicle.Torque_Cmd;
            work_cmd_source.Speed_Cmd    = 0;
            work_cmd_source.Current_Cmd  = 0;
            work_cmd_source.Theta_Cmd    = 0;
            work_cmd_source.Isd_Cmd      = 0;
            work_cmd_source.Isq_Cmd      = 0;
            work_cmd_source.Freq_Cmd     = 0;
        }
        else
        {
            work_cmd_source.runComd      = 0;
            work_cmd_source.disChargeCmd = work_cmd_vehicle.disChargeCmd;
            work_cmd_source.Mode_Cmd     = cNoneMode;
            work_cmd_source.Torque_Cmd   = 0;
            work_cmd_source.Speed_Cmd    = 0;
            work_cmd_source.Current_Cmd  = 0;
            work_cmd_source.Theta_Cmd    = 0;
            work_cmd_source.Isd_Cmd      = 0;
            work_cmd_source.Isq_Cmd      = 0;
            work_cmd_source.Freq_Cmd     = 0;
        }
        break;
    case TESTBED:
        if (1U == work_state.u16_TestBed_Work_Enable)
        {
            work_cmd_source.runComd      = work_cmd_testbed.runComd;
            work_cmd_source.disChargeCmd = work_cmd_testbed.disChargeCmd;
            work_cmd_source.Mode_Cmd     = work_cmd_testbed.Mode_Cmd;
            work_cmd_source.Torque_Cmd   = work_cmd_testbed.Torque_Cmd;
            work_cmd_source.Speed_Cmd    = work_cmd_testbed.Speed_Cmd;
            work_cmd_source.Current_Cmd  = work_cmd_testbed.Current_Cmd;
            work_cmd_source.Theta_Cmd    = work_cmd_testbed.Theta_Cmd;
            work_cmd_source.Isd_Cmd      = work_cmd_testbed.Isd_Cmd;
            work_cmd_source.Isq_Cmd      = work_cmd_testbed.Isq_Cmd;
            work_cmd_source.Freq_Cmd     = work_cmd_testbed.Freq_Cmd;
        }
        else
        {
            Work_Cmd_Init(&work_cmd_source);
        }
        break;
    case ANALOG:
        if (work_cmd_analog.runComd == 1)
        {
            work_cmd_source.runComd      = work_cmd_analog.runComd;
            work_cmd_source.disChargeCmd = 0;
            work_cmd_source.Mode_Cmd     = work_cmd_analog.Mode_Cmd;
            work_cmd_source.Torque_Cmd   = work_cmd_analog.Torque_Cmd;
            work_cmd_source.Speed_Cmd    = work_cmd_analog.Speed_Cmd;
            work_cmd_source.Current_Cmd  = 0;
            work_cmd_source.Theta_Cmd    = 0;
            work_cmd_source.Isd_Cmd      = 0;
            work_cmd_source.Isq_Cmd      = 0;
            work_cmd_source.Freq_Cmd     = 0;
        }
        else
        {
            Work_Cmd_Init(&work_cmd_source);
        }
        break;
    }
}

/*********************************************************
 *功能：工作模式状态机
 *输入：None
 *输出：None
 **********************************************************/
void Mc_Mode_Manage(void)
{
    work_state.u16_Mode_Select_Before = work_state.u16_Mode_Select;

    if (TESTBED == Param_Cfg_Data.str.command_source)
    {
        switch (work_cmd_source.Mode_Cmd)
        {
        case cTorqueLoopMode:
            work_state.u16_Mode_Select = cTorqueLoopMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            work_cmd.Torque_Cmd        = work_cmd_source.Torque_Cmd;
            break;

        case cSpeedLoopMode:
            work_state.u16_Mode_Select = cSpeedLoopMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            work_cmd.Speed_Cmd         = work_cmd_source.Speed_Cmd;
            if (work_state.u16_Mode_Select_Before != cSpeedLoopMode)
            {
                speed_ctrl.SpeedCmdFilter = speed_calc.Speed_2ms;
            }
            break;

        case cCurrentLoopMode:
            work_state.u16_Mode_Select = cCurrentLoopMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            if (Param_Cfg_Data.str.current_polar_coordinates == 1)
            {
                work_cmd.Current_Cmd = work_cmd_source.Current_Cmd;
                work_cmd.Theta_Cmd   = work_cmd_source.Theta_Cmd;
            }
            else
            {
                work_cmd.Isd_Cmd = work_cmd_source.Isd_Cmd;
                work_cmd.Isq_Cmd = work_cmd_source.Isq_Cmd;
            }
            break;

        case cVvvfOpenMode:
            work_state.u16_Mode_Select = cVvvfOpenMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            work_cmd.Freq_Cmd          = work_cmd_source.Freq_Cmd;
            break;

        case cParaRecogMode:
            work_state.u16_Mode_Select = cParaRecogMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            break;

        case cSingleBoardMode:
            work_state.u16_Mode_Select = cSingleBoardMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            break;

        case cAgeingMode:
            work_state.u16_Mode_Select = cAgeingMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            work_cmd.Current_Cmd       = work_cmd_source.Current_Cmd;
            work_cmd.Theta_Cmd         = work_cmd_source.Theta_Cmd;        // BUG：老化模式哪来的角度
            work_cmd.Freq_Cmd          = work_cmd_source.Freq_Cmd;
            break;

        case cNoneMode:
            work_state.u16_Mode_Select = cNoneMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            break;

        default:
            work_state.u16_Mode_Select = cNoneMode;
            break;
        }
    }
    else if (VEHICLE == Param_Cfg_Data.str.command_source)
    {
        switch (work_cmd_source.Mode_Cmd)
        {
        case cTorqueLoopMode:
            work_state.u16_Mode_Select = cTorqueLoopMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            work_cmd.Torque_Cmd        = work_cmd_source.Torque_Cmd;
            break;
        case cSpeedLoopMode:
            work_state.u16_Mode_Select = cSpeedLoopMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            work_cmd.Speed_Cmd         = work_cmd_source.Speed_Cmd;
            if (work_state.u16_Mode_Select_Before != cSpeedLoopMode)
            {
                speed_ctrl.SpeedCmdFilter = speed_calc.Speed_2ms;
            }
            break;
        case cCurrentLoopMode:
            work_state.u16_Mode_Select = cCurrentLoopMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            work_cmd.Isd_Cmd           = work_cmd_source.Isd_Cmd;
            work_cmd.Isq_Cmd           = work_cmd_source.Isq_Cmd;
            break;
        case cNoneMode:
            work_state.u16_Mode_Select = cNoneMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            break;
        default:
            work_state.u16_Mode_Select = cNoneMode;
            break;
        }
    }
    else if (ANALOG == Param_Cfg_Data.str.command_source)
    {
        switch (work_cmd_source.Mode_Cmd)
        {
        case cTorqueLoopMode:
            work_state.u16_Mode_Select = cTorqueLoopMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            work_cmd.Torque_Cmd        = work_cmd_source.Torque_Cmd;
            break;

        case cSpeedLoopMode:
            work_state.u16_Mode_Select = cSpeedLoopMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            work_cmd.Speed_Cmd         = work_cmd_source.Speed_Cmd;
            if (work_state.u16_Mode_Select_Before != cSpeedLoopMode)
            {
                speed_ctrl.SpeedCmdFilter = speed_calc.Speed_2ms;
            }
            break;
        case cNoneMode:
            work_state.u16_Mode_Select = cNoneMode;
            work_cmd.runComd           = work_cmd_source.runComd;
            break;

        default:
            work_state.u16_Mode_Select = cNoneMode;
            break;
        }
    }
}

/*********************************************************
 *功能：上电模式管理
 *输入：None
 *输出：None
 **********************************************************/
void PowerOn_Manage(void)
{
    Sensor_Self_Check();
    Ctrl_Reset();

    if (1 == check_self.u16_Over_Flag)
    {
        if (fault_handle.u16_Close_Pwm_Flag)
        {
            work_state.u16_Work_State        = FAULT;
            work_state.u16_Work_State_Before = POWER_ON;
            work_state.u16_Mode_Select       = cNoneMode;
        }
        else
        {
            work_state.u16_Work_State        = STANDBY;
            work_state.u16_Work_State_Before = POWER_ON;
            work_state.u16_Mode_Select       = cNoneMode;
        }
    }
}

/*********************************************************
 *功能：待机模式管理
 *输入：None
 *输出：None
 **********************************************************/
void StandBy_Manage(void)
{
    Get_Sensor_Offset(&ad_obj);        //重新定零位
    Ctrl_Reset();
    EncMode_Clr(&etheta);        //清除掉角度学习变量

    if (fault_handle.u16_Close_Pwm_Flag)
    {
        check_self.u16_Get_Offset_Flag   = 0;
        work_state.u16_Work_State        = FAULT;
        work_state.u16_Work_State_Before = STANDBY;
        work_state.u16_Mode_Select       = cNoneMode;
    }
    else if (((work_cmd_source.Mode_Cmd != cNoneMode) && (TRUE == work_cmd_source.runComd) && (1U == Precharge_Data.precharge_over_flag)) || (work_cmd_source.Mode_Cmd == cSingleBoardMode))
    {
        check_self.u16_Get_Offset_Flag   = 0;
        work_state.u16_Work_State        = WORKING;
        work_state.u16_Work_State_Before = STANDBY;
    }
}

/*********************************************************
 *功能：工作模式管理
 *输入：None
 *输出：None
 **********************************************************/
void Working_Manage(void)
{
    Mc_Mode_Manage();//转work_cmd
    if (fault_handle.u16_Torque_Zero_Flag == 1)
    {
        work_state.u16_Mode_Select = cTorqueLoopMode;
        work_cmd.runComd           = work_cmd_source.runComd;
        work_cmd.Torque_Cmd        = 0;
    }

    if (1 == fault_handle.u16_Close_Pwm_Flag)
    {
        work_state.u16_Work_State        = FAULT;
        work_state.u16_Work_State_Before = WORKING;
        work_state.u16_Mode_Select       = cNoneMode;
    }
    else if (((FALSE == work_cmd_source.runComd) && (work_state.u16_Mode_Select != cSingleBoardMode)) || (work_state.u16_Mode_Select == cNoneMode))
    {
        work_state.u16_Work_State        = STANDBY;
        work_state.u16_Work_State_Before = WORKING;
        work_state.u16_Mode_Select       = cNoneMode;
    }
}

/*********************************************************
 *功能：故障模式管理
 *输入：None
 *输出：None
 **********************************************************/
void Fault_Manage(void)
{
    Ctrl_Reset();

    //故障恢复时退出到standby
    if (fault_handle.u16_Close_Pwm_Flag == 0)
    {
        work_state.u16_Work_State        = STANDBY;
        work_state.u16_Work_State_Before = FAULT;
        work_state.u16_Mode_Select       = cNoneMode;
    }
}

/*********************************************************
 *功能：下电模式管理
 *输入：None
 *输出：None
 **********************************************************/
void ShutDown_Manage(void)
{
    Ctrl_Reset();
}

#endif
