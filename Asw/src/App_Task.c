#ifndef APP_TASK_C
#define APP_TASK_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================


/*********************************************************************
 * 功能描述：1ms任务，主要是获取处理后的指令，最终获取电流值
 * 输入参数：工作指令
 * 输出参数：isd，isq
 ********************************************************************/
int16           speed_cmd_dir = 1;
__RAM_FUNC void Task_1ms_Manage(void)
{
    if (1U == sys_timer.Task_1ms.Flag)
    {
        sys_timer.Task_1ms.Flag = 0;
        Phase_Fault_Check();        // 366

        if (Param_Cfg_Data.str.sensor_speed == 1)
        {
            Speed_Calc_2ms();        // 1686
        }

        switch (work_state.u16_Mode_Select)        // 249
        {
        case cTorqueLoopMode:
            work_cmd_task.runComd    = work_cmd.runComd;
            work_cmd_task.Torque_Cmd = work_cmd.Torque_Cmd;
            if (work_cmd_task.Torque_Cmd > 0)
            {
                speed_cmd_dir = 1;
            }
            else
            {
                speed_cmd_dir = -1;
            }
            work_cmd_task.Speed_Cmd = (Param_Cfg_Data.str.max_speed) * speed_cmd_dir;

            if (Param_Cfg_Data.str.command_source == ANALOG)
            {
                // do nothing，电动三轮车停下即关管，会起步抖动，感受较差
            }
            else
            {
                if ((speed_calc.u16_High_Spd_Zero_Trq_Flag == 0) && (ABS(torque_ctrl.f32_Torque_Cmd_Filter) < 0.001) && (ABS(work_cmd_task.Torque_Cmd) < 0.001))
                {
                    work_cmd_task.runComd = STOP;
                }
            }
            break;

        case cSpeedLoopMode:
            work_cmd_task.runComd    = work_cmd.runComd;
            work_cmd_task.Speed_Cmd  = work_cmd.Speed_Cmd;
            work_cmd_task.Torque_Cmd = (Param_Cfg_Data.str.max_torque * 0.1);
            break;

        case cCurrentLoopMode:
            work_cmd_task.runComd = work_cmd.runComd;
            if ((Param_Cfg_Data.str.current_polar_coordinates == 1) && (TESTBED == Param_Cfg_Data.str.command_source))
            {
                work_cmd_task.Current_Cmd = (work_cmd.Current_Cmd);
                work_cmd_task.Theta_Cmd   = work_cmd.Theta_Cmd;        // * 0.0001;
            }
            else
            {
                work_cmd_task.Isd_Cmd = (work_cmd.Isd_Cmd);
                work_cmd_task.Isq_Cmd = (work_cmd.Isq_Cmd);
            }
            break;

        case cVvvfOpenMode:
            work_cmd_task.runComd  = work_cmd.runComd;
            work_cmd_task.Isd_Cmd  = 0;
            work_cmd_task.Isq_Cmd  = 0;
            work_cmd_task.Freq_Cmd = work_cmd.Freq_Cmd;
            break;

        case cParaRecogMode:
            work_cmd_task.runComd = work_cmd.runComd;
            work_cmd_task.Isd_Cmd = 0;
            work_cmd_task.Isq_Cmd = 0;
            break;

        case cSingleBoardMode:
            work_cmd_task.runComd = work_cmd.runComd;
            break;


        case cAgeingMode:
            work_cmd_task.runComd     = work_cmd.runComd;
            work_cmd_task.Current_Cmd = (work_cmd.Current_Cmd);
            work_cmd_task.Theta_Cmd   = work_cmd.Theta_Cmd;
            work_cmd_task.Isd_Cmd     = (work_cmd_task.Current_Cmd * _IQcosPU(work_cmd_task.Theta_Cmd));
            work_cmd_task.Isq_Cmd     = (work_cmd_task.Current_Cmd * _IQsinPU(work_cmd_task.Theta_Cmd));
            work_cmd_task.Freq_Cmd    = work_cmd.Freq_Cmd;
            break;

        case cNoneMode:
            work_cmd_task.runComd = STOP;
            break;

        default:
            break;
        }

        /********************************************************************************************
         * 扭矩值计算，转速环控制，输出id、iq电流值
         ********************************************************************************************/
        if ((work_state.u16_Mode_Select == cTorqueLoopMode) || ((work_state.u16_Mode_Select == cSpeedLoopMode) && (Param_Cfg_Data.str.SpdOutType == 0)))
        {
            Map_Spd_Calc();                 // 222
            External_Char_Calc();           // 457
            Fault_Limit_Calc();             // 258
            Power_Limit_Calc();             // 357
            Max_Torque_Limit();             // 174
            Speed_Cmd_Filter();             // 174
            Speed_Loop_Calc();              // 349
            Torque_Filter_Calc();           // 78
            Torque_Direction_Calc();        // 54

            Isd_Isq_Map();        // 1780

            work_cmd_task.Isd_Cmd = (idq_map.f32_Id_Ref);
            work_cmd_task.Isq_Cmd = (idq_map.f32_Iq_Ref);

            Torque_Feedback();        //扭矩反馈//540
        }
        else if ((work_state.u16_Mode_Select == cSpeedLoopMode) && (Param_Cfg_Data.str.SpdOutType == 1))
        {
            Speed_Cmd_Filter();        // 174
            Speed_Loop_Calc();         // 349
            work_cmd_task.Isd_Cmd = 0;
            work_cmd_task.Isq_Cmd = pid_spd.Out;
        }
        else if (work_state.u16_Mode_Select == cCurrentLoopMode)
        {
            if ((Param_Cfg_Data.str.current_polar_coordinates == 1) && (TESTBED == Param_Cfg_Data.str.command_source))
            {

                work_cmd_task.Isd_Cmd = (work_cmd_task.Current_Cmd * _IQsinPU(work_cmd_task.Theta_Cmd)) * (-1);
                work_cmd_task.Isq_Cmd = (work_cmd_task.Current_Cmd * _IQcosPU(work_cmd_task.Theta_Cmd));
            }
        }

        /********************************************************************************************
         * 电压闭环
         ********************************************************************************************/
        if (Param_Cfg_Data.str.vc1_enable == 1)
        {
            if ((work_state.u16_Mode_Select == cTorqueLoopMode) || ((work_state.u16_Mode_Select == cCurrentLoopMode) && (TESTBED == Param_Cfg_Data.str.command_source)))
            {
                VoltLoop_Calc();        // 811
            }
        }

        // DINT;
        if (Param_Cfg_Data.str.vc1_enable == 1)
        {
            if ((work_state.u16_Mode_Select == cTorqueLoopMode) || ((work_state.u16_Mode_Select == cCurrentLoopMode) && (TESTBED == Param_Cfg_Data.str.command_source)))
            {
                work_cmd_core.Isd_Cmd = voltloop.id_out;
                work_cmd_core.Isq_Cmd = voltloop.iq_out;
            }
            else
            {
                work_cmd_core.Isd_Cmd = work_cmd_task.Isd_Cmd;
                work_cmd_core.Isq_Cmd = work_cmd_task.Isq_Cmd;
            }
        }
        else
        {
            work_cmd_core.Isd_Cmd = work_cmd_task.Isd_Cmd;
            work_cmd_core.Isq_Cmd = work_cmd_task.Isq_Cmd;
        }
        work_cmd_core.Current_Cmd = sqrtf(work_cmd_core.Isd_Cmd * work_cmd_core.Isd_Cmd + work_cmd_core.Isq_Cmd * work_cmd_core.Isq_Cmd);
        work_cmd_core.Mode_Cmd    = work_state.u16_Mode_Select;
        work_cmd_core.runComd     = work_cmd_task.runComd;

        Param_Update();        //参数更新

        // EINT;

        Data_Process_Task();        //任务控制数据实时保存//830
        // Fault_Data_Save_Eeprom();	//故障数据存储到EEPROM
    }
}

/*********************************************************************
 * 功能描述：2ms任务，判断GPIO及故障等信息，进行工作状态的状态机切换
 * 输入参数：GPIO，故障信息，CAN工作指令
 * 输出参数：工作状态，工作指令
 ********************************************************************/
__RAM_FUNC void Task_2ms_Manage(void)
// void Task_2ms_Manage(void)
{
    //    static Uint16 start_timer = 0;

    if (1U == sys_timer.Task_2ms.Flag)
    {
        sys_timer.Task_2ms.Flag = 0;

        vScope_ReInit(&vScpoe);        //虚拟示波器模式及通道选择

        if (ANALOG == Param_Cfg_Data.str.command_source)        //电动三轮车项目
        {
            CtrlCmd_AntiTheft();        //防盗
            CtrlCmd_HDC();              //陡坡缓降
            // ActDischarge_Calc();  //主动放电判断
            Hill_Hold_Calc();        //防溜坡
        }

        Work_Cmd_Judge();        // 140

        if (work_state.u16_Work_State != POWER_ON)
        {
            Vol_Fault_Check();          // 120
            Temp_Fault_Check();         // 258
            Speed_Fault_Check();        // 84
            Speed_Zero_Calc();          // 72
        }
        Fault_Mode_Manage();        // 65

        switch (work_state.u16_Work_State)
        {
        case (Uint16)POWER_ON:
            PowerOn_Manage();
            break;
        case (Uint16)STANDBY:
            StandBy_Manage();
            break;
        case (Uint16)WORKING:
            Working_Manage();
            break;
        case (Uint16)FAULT:
            Fault_Manage();
            break;
        case (Uint16)SHUTDOWN:
            ShutDown_Manage();
            break;
        default:
            work_state.u16_Work_State = POWER_ON;
            break;
        }

        Can_Trans();
    }
}

/*********************************************************************
 * 功能描述：10ms任务，CAN数据发送、ad采样数据平均值计算和实际值计算
 * 输入参数：CAN数据，ad采样数据
 * 输出参数：CAN工作指令，ad采样实际值
 ********************************************************************/
__RAM_FUNC void Task_10ms_Manage(void)
{
    if (1U == sys_timer.Task_10ms.Flag)
    {
        sys_timer.Task_10ms.Flag = 0;
        BusOffRecover_10ms();
        Precharge_Over_Judge();                     //预充电判断//84
        Can_Fault_Check();                          // 108
        Can_McState_Updata();                       /// 114
        Can_Fault_Updata();                         // 593
        Can_Trans_Data_Updata();                    // 372
        Adc_Average_calc(&ad_avrg, &ad_obj);        // AD采样有效值计算//938
        Adc_Value_calc();                           // 533
        IoModeSwitch();

        // Low_Speed_Calc();//475

        Circuit_Fault_Check();         // 432
        Low_Vol_Fault_Check();         // 277
        Resolver_Fault_Check();        // 97

        Param_Write_Handle();        // 84
        Fault_Data_Read();           // 126
        Fault_Data_Clear();          // 72469160
        CtrlCmd_Udc_Select();        //电压选择
        if (Param_Cfg_Data.str.command_source == ANALOG)
        {
            Gpio_Input_Get(&Gpio_Input_Signal);        // GPIO口采样
            Gpio_Signal_Filter();                      // GPIO口滤波 10ms*10

            CtrlCmd_Get_Input();                    // 控制指令输入
            CtrlCmd_Mode_Seclect();                 // 模式选择
            CtrlCmd_TwistGrip_Fault_Check();        // 转把故障检查

            CtrlCmd_Calc();        // 控制指令计算
        }
    }
}


/*********************************************************************
 * 功能描述：50ms任务，CAN数据发送、ad采样数据平均值计算和实际值计算
 * 输入参数：CAN数据，ad采样数据
 * 输出参数：CAN工作指令，ad采样实际值
 ********************************************************************/

__RAM_FUNC void Task_50ms_Manage(void)
{
    static uint8_t timeout_1500ms_Cnt  = 0;
    static uint8_t timeout_1500ms_flag = 0;
    if (1U == sys_timer.Task_50ms.Flag)
    {
        sys_timer.Task_50ms.Flag = 0;
        timeout_1500ms_Cnt++;
        // 如果上电超过1.5s后 并且485没有收到数据 则进入主机模式
        if ((timeout_1500ms_Cnt >= 30U) && (0 == timeout_1500ms_flag))
        {
            timeout_1500ms_flag = 1;
            if (0 == recflag)
            {
                isMaster = 1;
            }
            else
            {
                isMaster = 0;
            }
        }
        Uart_SendData();
        //	ReadAllReg();
    }
}

/*********************************************************************
 * 功能描述：50ms任务，CAN数据发送、ad采样数据平均值计算和实际值计算
 * 输入参数：CAN数据，ad采样数据
 * 输出参数：CAN工作指令，ad采样实际值
 ********************************************************************/
__RAM_FUNC void Task_100ms_Manage(void)
{
    if (1U == sys_timer.Task_100ms.Flag)
    {
        sys_timer.Task_100ms.Flag = 0;
        Uart_SendData();
    }
}
#endif
