#ifndef APP_CAN_DEFINE
#define APP_CAN_DEFINE

/****************************** references *********************************/

#include "main.h"

// 文件内部调用函数定义
//============================================

void MAILBOX0_0X235(PROTOCOL_CAN* RxMsg);
void MAILBOX1_0X236(PROTOCOL_CAN* RxMsg);
void MAILBOX2_0X668(PROTOCOL_CAN* RxMsg);
void MAILBOX3_0X67B(PROTOCOL_CAN* RxMsg);
void MAILBOX4_0X130(PROTOCOL_CAN* RxMsg);
void MAILBOX5_0X430(PROTOCOL_CAN* RxMsg);
void MAILBOX6_0X320(PROTOCOL_CAN* RxMsg);


/********************* 整车模式下报文********************/
void Can_Rece_Init(CAN_RECEIVE_STRUCT* can_receive_handle)
{
    can_receive_handle->Can_Rece_Flag       = 0;
    can_receive_handle->u16_Vcu_Status      = 0;
    can_receive_handle->u16_Dir_Cur_Cmd     = 0;
    can_receive_handle->u16_Igbt_Enable_Cmd = 0;
    can_receive_handle->u16_State_Cur_Cmd   = 0;
    can_receive_handle->u16_Torque_Low      = 0;
    can_receive_handle->u16_Torque_High     = 0;
    can_receive_handle->u16_Torque_Aim_Cmd  = 0;
    can_receive_handle->u16_Discharge_Cmd   = 0;
    can_receive_handle->u16_Vcu_Hv_Ready    = 0;
    can_receive_handle->u16_Vcu_Mode        = 0;
    can_receive_handle->u16_Vcu_Sub1_4Mode  = 0;
    can_receive_handle->u16_Vcu_Counter130  = 0;
    can_receive_handle->u16_Vbus_Bms        = 0;
    can_receive_handle->u16_Ramp_Cmd        = 0;
    can_receive_handle->u16_Bms_Bp_Cmd      = 0;
    can_receive_handle->u16_Gear_State      = 0;
    can_receive_handle->Can_Vcu_D_Flag      = 0;
    can_receive_handle->Can_Vcu_R_Flag      = 0;
    can_receive_handle->u16_VCU_Key_State   = 0;
    can_receive_handle->u16_Can_EPB_State   = 0;
}

void Can_Fault_Init(CAN_FAULT_STRUCT* can_fault_handle)
{
    can_fault_handle->u16_Can_Fault_Enable = 0;
    can_fault_handle->Can_Rece_Fault_Flag  = 0;
    can_fault_handle->Calibrate_Fault_Flag = 0;
}

void Calibrate_Init(CALIBRATE_STRUCT* calibrate_handle)
{
    Uint16 i = 0;

    calibrate_handle->param_data_read         = 0;
    calibrate_handle->param_data_write        = 0;
    calibrate_handle->param_data_write_eeprom = 0;
    calibrate_handle->param_data_reset        = 0;
    calibrate_handle->fault_data_read         = 0;
    calibrate_handle->fault_data_read_allow   = 0;
    calibrate_handle->fault_data_clear        = 0;
    calibrate_handle->fault_group_num         = 0;
    calibrate_handle->fault_data_cnt          = 0;
    for (i = 0; i < 10; i++)
    {
        calibrate_handle->param_read_address[i]  = 0;
        calibrate_handle->param_write_address[i] = 0;
        calibrate_handle->param_write_data[i]    = 0;
    }
}


void ReadCanId(stc_mcan_rx_msg_t* RxMsg1, PROTOCOL_CAN* RxMsg)
{
    RxMsg->Id         = RxMsg1->ID;
    RxMsg->au8Data[0] = RxMsg1->au8Data[0];
    RxMsg->au8Data[1] = RxMsg1->au8Data[1];
    RxMsg->au8Data[2] = RxMsg1->au8Data[2];
    RxMsg->au8Data[3] = RxMsg1->au8Data[3];
    RxMsg->au8Data[4] = RxMsg1->au8Data[4];
    RxMsg->au8Data[5] = RxMsg1->au8Data[5];
    RxMsg->au8Data[6] = RxMsg1->au8Data[6];
    RxMsg->au8Data[7] = RxMsg1->au8Data[7];


    switch (RxMsg->Id)
    {
    case 0X235:
        /* CAN_MAILBOX0_0X235 */
        MAILBOX0_0X235(RxMsg);
        break;
    case 0X236:
        /* CAN_MAILBOX1_0X236 */
        MAILBOX1_0X236(RxMsg);
        break;
    case 0X668:
        /* CAN_MAILBOX2_0X668 */
        MAILBOX2_0X668(RxMsg);
        break;
    case 0X67B:
        /* CAN_MAILBOX3_0X67B */
        MAILBOX3_0X67B(RxMsg);
        break;
    case 0X130:
        /* CAN_MAILBOX4_0X130 */
        MAILBOX4_0X130(RxMsg);
        break;
    case 0X430:
        /* CAN_MAILBOX5_0X430 */
        MAILBOX5_0X430(RxMsg);
        break;
    case 0X320:
        /* CAN_MAILBOX6_0X320 */
        MAILBOX6_0X320(RxMsg);
        break;
    default:
        break;
    }
}


/************************邮箱16 CanID=0x235************************************/
void MAILBOX0_0X235(PROTOCOL_CAN* RxMsg)
{
    if ((CanBus_Receive.Can_Rece_Flag & 0x1) == 0)
    {
        CanBus_Receive.Can_Rece_Flag |= 0x1;
        Can_Fault.Can_Rece_Fault_Flag = 1;

        CanBus_Receive.u16_Vcu_Status      = RxMsg->au8Data[6] & 0x03;
        CanBus_Receive.u16_Dir_Cur_Cmd     = (RxMsg->au8Data[5] & 0x30) >> 4;        //µç»úµ±Ç°×ªÏò
        CanBus_Receive.u16_Igbt_Enable_Cmd = (RxMsg->au8Data[6] & 0xC0) >> 6;        //µç»ú¿ª¹ØÕ¶²¨×´Ì¬
        CanBus_Receive.u16_State_Cur_Cmd   = RxMsg->au8Data[7] & 0x03;
        CanBus_Receive.u16_Torque_Low      = (RxMsg->au8Data[5] & 0xC0) >> 6;
        CanBus_Receive.u16_Torque_High     = (RxMsg->au8Data[4] & 0xFF);
        CanBus_Receive.u16_Vcu_Hv_Ready    = (RxMsg->au8Data[6] & 0x0C) >> 2;        //¸ßÑ¹ÉÏµç×´Ì¬
        CanBus_Receive.u16_Discharge_Cmd   = (RxMsg->au8Data[7] & 0x0C) >> 2;        //Ö÷¶¯·Åµç×´Ì¬
        CanBus_Receive.u16_Vcu_Mode        = RxMsg->au8Data[0] & 0x0F;               // VCU¹¤×÷Ä£Ê½
        CanBus_Receive.u16_Vcu_Sub1_4Mode  = (RxMsg->au8Data[0] & 0xF0) >> 4;        // VCU¹¤×÷×ÓÄ£Ê½
        // CanBus_Receive.u16_Vcu_Counter130          = (RxMsg->au8Data[1] & 0xF0) >> 4;
        CanBus_Receive.u16_Torque_Aim_Cmd = ((((CanBus_Receive.u16_Torque_High & 0xFF) << 2) + (CanBus_Receive.u16_Torque_Low & 0x03)) & 0x3FF);
    }
}

/************************邮箱17 CanID=0x236************************************/
void MAILBOX1_0X236(PROTOCOL_CAN* RxMsg)
{
    CanBus_Receive.Can_Rece_Flag |= 0x2;
    Can_Fault.Can_Rece_Fault_Flag = 1;

    CanBus_Receive.u16_Vbus_Bms = ((RxMsg->au8Data[4] & 0xFF) << 8) + (RxMsg->au8Data[5] & 0xFF);
}

/************************邮箱18 CanID=0x668************************************/
void MAILBOX2_0X668(PROTOCOL_CAN* RxMsg)
{
    CanBus_Receive.Can_Rece_Flag |= 0x4;
    Can_Fault.Can_Rece_Fault_Flag = 1;

    CanBus_Receive.u16_Gear_State    = (RxMsg->au8Data[4] & 0x03);
    CanBus_Receive.u16_Ramp_Cmd      = ((RxMsg->au8Data[4] & 0xC0) >> 6);
    CanBus_Receive.u16_VCU_Key_State = ((RxMsg->au8Data[4] & 0x0C) >> 2);
}

/************************邮箱19 CanID=0x67B************************************/
void MAILBOX3_0X67B(PROTOCOL_CAN* RxMsg)
{
    CanBus_Receive.Can_Rece_Flag |= 0x10;
    Can_Fault.Can_Rece_Fault_Flag = 1;

    CanBus_Receive.u16_Bms_Bp_Cmd = ((RxMsg->au8Data[5] & 0xC0) >> 6);        //Ö÷½Ó´¥Æ÷0¶Ï¿ª1±ÕºÏ
}

/************************邮箱20 CanID=0x130************************************/
void MAILBOX4_0X130(PROTOCOL_CAN* RxMsg)
{
    if (Param_Cfg_Data.str.command_source == TESTBED)
    {
        CanBus_Receive.Can_Rece_Flag |= 0x20;
        Can_Fault.Calibrate_Fault_Flag = 1;

        work_cmd_testbed.Mode_Cmd                    = (RxMsg->au8Data[0] >> 4) & 0x0F;
        work_cmd_testbed.runComd                     = RxMsg->au8Data[1] & 0x01;
        work_cmd_testbed.disChargeCmd                = (RxMsg->au8Data[1] >> 1) & 0x01;
        work_cmd_testbed.dirMode                     = (RxMsg->au8Data[1] >> 2) & 0x03;
        work_cmd_testbed.driveMode                   = (RxMsg->au8Data[1] >> 4) & 0x03;
        Param_Cfg_Data.str.current_polar_coordinates = (RxMsg->au8Data[1] >> 6) & 0x01;

        if (work_cmd_testbed.Mode_Cmd == cTorqueLoopMode)
        {
            work_cmd_testbed.Torque_Cmd = (float)((((RxMsg->au8Data[2] << 8) + RxMsg->au8Data[3]) - (2000)) * 0.1f);

            work_cmd_testbed.Speed_Cmd   = 0;
            work_cmd_testbed.Current_Cmd = 0;
            work_cmd_testbed.Theta_Cmd   = 0;
            work_cmd_testbed.Isd_Cmd     = 0;
            work_cmd_testbed.Isq_Cmd     = 0;
            work_cmd_testbed.Freq_Cmd    = 0;
        }
        else if (work_cmd_testbed.Mode_Cmd == cSpeedLoopMode)
        {
            work_cmd_testbed.Speed_Cmd = (float)(((RxMsg->au8Data[4] << 8)) + RxMsg->au8Data[5]) - (20000);

            work_cmd_testbed.Torque_Cmd  = 0;
            work_cmd_testbed.Current_Cmd = 0;
            work_cmd_testbed.Theta_Cmd   = 0;
            work_cmd_testbed.Isd_Cmd     = 0;
            work_cmd_testbed.Isq_Cmd     = 0;
            work_cmd_testbed.Freq_Cmd    = 0;
        }
        else if (work_cmd_testbed.Mode_Cmd == cCurrentLoopMode)
        {
            if (Param_Cfg_Data.str.current_polar_coordinates == 1)
            {
                work_cmd_testbed.Current_Cmd = (((float)((RxMsg->au8Data[2] << 8) + RxMsg->au8Data[3]) - 20000) * (0.1f));
                work_cmd_testbed.Theta_Cmd   = ((0.00025f) * ((RxMsg->au8Data[4] << 8) + RxMsg->au8Data[5]));
                work_cmd_testbed.Torque_Cmd  = 0;
                work_cmd_testbed.Speed_Cmd   = 0;
                work_cmd_testbed.Isd_Cmd     = 0;
                work_cmd_testbed.Isq_Cmd     = 0;
                work_cmd_testbed.Freq_Cmd    = 0;
            }
            else
            {
                work_cmd_testbed.Isd_Cmd = (((float)((RxMsg->au8Data[2] << 8) + RxMsg->au8Data[3]) - 20000) * (0.1f));
                work_cmd_testbed.Isq_Cmd = (((float)((RxMsg->au8Data[4] << 8) + RxMsg->au8Data[5]) - 20000) * (0.1f));

                work_cmd_testbed.Torque_Cmd  = 0;
                work_cmd_testbed.Speed_Cmd   = 0;
                work_cmd_testbed.Current_Cmd = 0;
                work_cmd_testbed.Theta_Cmd   = 0;
                work_cmd_testbed.Freq_Cmd    = 0;
            }
        }
        else if (work_cmd_testbed.Mode_Cmd == cVvvfOpenMode)
        {
            work_cmd_testbed.Freq_Cmd = ((RxMsg->au8Data[6] << 8) + RxMsg->au8Data[7]);

            work_cmd_testbed.Torque_Cmd  = 0;
            work_cmd_testbed.Speed_Cmd   = 0;
            work_cmd_testbed.Current_Cmd = 0;
            work_cmd_testbed.Theta_Cmd   = 0;
            work_cmd_testbed.Isd_Cmd     = 0;
            work_cmd_testbed.Isq_Cmd     = 0;
        }
        else if (work_cmd_testbed.Mode_Cmd == cAgeingMode)
        {
            work_cmd_testbed.Current_Cmd = (((float)((RxMsg->au8Data[2] << 8) + RxMsg->au8Data[3]) - 20000) * (0.1f));
            work_cmd_testbed.Theta_Cmd   = ((0.00025f) * ((RxMsg->au8Data[4] << 8) + RxMsg->au8Data[5]));
            work_cmd_testbed.Freq_Cmd    = ((RxMsg->au8Data[6] << 8) + RxMsg->au8Data[7]);

            work_cmd_testbed.Torque_Cmd = 0;
            work_cmd_testbed.Speed_Cmd  = 0;
            work_cmd_testbed.Isd_Cmd    = 0;
            work_cmd_testbed.Isq_Cmd    = 0;
        }
        else if (work_cmd_testbed.Mode_Cmd == cSingleBoardMode)
        {
            CmapA = (uint16_t)(RxMsg->au8Data[2] * Pwm_Period_reg * 0.01f);
            CmapB = (uint16_t)(RxMsg->au8Data[3] * Pwm_Period_reg * 0.01f);
            CmapC = (uint16_t)(RxMsg->au8Data[4] * Pwm_Period_reg * 0.01f);
            UP16LIMIT(CmapA, Pwm_Period_reg - 1, 1);
            UP16LIMIT(CmapB, Pwm_Period_reg - 1, 1);
            UP16LIMIT(CmapC, Pwm_Period_reg - 1, 1);

            work_cmd_testbed.Current_Cmd = 0;
            work_cmd_testbed.Theta_Cmd   = 0;
            work_cmd_testbed.Freq_Cmd    = 0;

            work_cmd_testbed.Torque_Cmd = 0;
            work_cmd_testbed.Speed_Cmd  = 0;
            work_cmd_testbed.Isd_Cmd    = 0;
            work_cmd_testbed.Isq_Cmd    = 0;
        }
        if ((work_cmd_testbed.runComd == 0) && (work_cmd_testbed.Mode_Cmd == cNoneMode))
        {
            work_state.u16_TestBed_Work_Enable = 1U;
        }
    }
}

/************************邮箱21 CanID=0x430************************************/
void MAILBOX5_0X430(PROTOCOL_CAN* RxMsg)
{
    Uint16 calibrate_mode    = 0;
    Uint16 calibrate_submode = 0;
    Uint16 i                 = 0;

    CanBus_Receive.Can_Rece_Flag |= 0x40;

    calibrate_mode = RxMsg->au8Data[0] & 0x0F;
    if (calibrate_mode == 1)        //标定数据处理
    {
        calibrate_submode = (RxMsg->au8Data[0] >> 4) & 0x0F;
        switch (calibrate_submode)
        {
        case 1:
            for (i = 0; i < 10; i++)
            {
                if (calibrate.param_write_address[i] == 0)
                {
                    calibrate.param_write_address[i] = (RxMsg->au8Data[2] << 8) + RxMsg->au8Data[3];
                    calibrate.param_write_data[i]    = (RxMsg->au8Data[4] << 8) + RxMsg->au8Data[5];
                    break;
                }
            }
            calibrate.param_data_write_eeprom = RxMsg->au8Data[1] & 0x01;
            calibrate.param_data_write        = 1;
            break;
        case 2:
            for (i = 0; i < 10; i++)
            {
                if (calibrate.param_read_address[i] == 0)
                {
                    calibrate.param_read_address[i] = (RxMsg->au8Data[2] << 8) + RxMsg->au8Data[3];
                    break;
                }
            }
            calibrate.param_data_read = 1;
            break;
        case 3:
            calibrate.param_data_reset = 1;
            break;
        default:
            break;
        }
    }
    else if (calibrate_mode == 2)        //故障数据读取
    {
        calibrate.fault_data_read = 1;
        calibrate.fault_group_num = (RxMsg->au8Data[0] >> 4) & 0x0F;
    }
    else if (calibrate_mode == 3)        //故障清楚
    {
        calibrate.fault_data_clear = 1;
    }
}

/************************邮箱22 CanID=0x320************************************/
void MAILBOX6_0X320(PROTOCOL_CAN* RxMsg)
{
    if ((CanBus_Receive.Can_Rece_Flag & 0x08) == 0)
    {
        CanBus_Receive.Can_Rece_Flag |= 0x08;
        Can_Fault.Can_Rece_Fault_Flag = 1;

        fault_save.u16_Can_Fault_Send_Rq = RxMsg->au8Data[0] & 0x03;               //ÇëÇóÀúÊ·¹ÊÕÏ´ÎÊý
        fault_save.u16_Can_Fault_Clr_Rq  = (RxMsg->au8Data[0] & 0x0C) >> 2;        //Çå³ýÀúÊ·¹ÊÕÏ
    }
}

void Can_Rece_Data(void)
{
    if ((CanBus_Receive.Can_Rece_Flag & 0x01) == 0x01)
    {
        if (CanBus_Receive.u16_Discharge_Cmd == 3)
        {
            work_cmd_vehicle.runComd      = 1;
            work_cmd_vehicle.disChargeCmd = 1;
        }
        else
        {
            if ((CanBus_Receive.u16_Vcu_Hv_Ready == 3) && (CanBus_Receive.u16_VCU_Key_State != 0))
            {
                if (CanBus_Receive.u16_Vcu_Mode == 2)
                {
                    if (CanBus_Receive.u16_Igbt_Enable_Cmd == 0x03)
                    {
                        if (CanBus_Receive.u16_Vcu_Sub1_4Mode == 0)
                        {
                            work_cmd_vehicle.runComd = 1;
                        }
                        else if (CanBus_Receive.u16_Vcu_Sub1_4Mode == 3)
                        {
                            work_cmd_vehicle.runComd = 1;
                        }
                        else
                        {
                            work_cmd_vehicle.runComd = 0;
                        }
                    }
                    else
                    {
                        work_cmd_vehicle.runComd = 0;
                    }
                }
                else
                {
                    work_cmd_vehicle.runComd = 0;
                }
            }
            else
            {
                work_cmd_vehicle.runComd = 0;
            }
        }


        if ((CanBus_Receive.u16_Torque_Aim_Cmd == 0) || (work_cmd_vehicle.runComd == 0) || (CanBus_Receive.u16_Dir_Cur_Cmd == 0))
        {
            work_cmd_vehicle.Torque_Cmd = 0;
        }
        else
        {
            if (((CanBus_Receive.u16_Dir_Cur_Cmd == 1) && (CanBus_Receive.u16_State_Cur_Cmd == 1)) || ((CanBus_Receive.u16_Dir_Cur_Cmd == 2) && (CanBus_Receive.u16_State_Cur_Cmd == 2)))
            {
                if (MOTORDIR)
                {
                    work_cmd_vehicle.Torque_Cmd = (CanBus_Receive.u16_Torque_Aim_Cmd);
                }
                else
                {
                    work_cmd_vehicle.Torque_Cmd = (0 - CanBus_Receive.u16_Torque_Aim_Cmd);
                }
            }
            else if (((CanBus_Receive.u16_Dir_Cur_Cmd == 2) && (CanBus_Receive.u16_State_Cur_Cmd == 1)) || ((CanBus_Receive.u16_Dir_Cur_Cmd == 1) && (CanBus_Receive.u16_State_Cur_Cmd == 2)))
            {
                if (MOTORDIR)
                {
                    work_cmd_vehicle.Torque_Cmd = (0 - CanBus_Receive.u16_Torque_Aim_Cmd);
                }
                else
                {
                    work_cmd_vehicle.Torque_Cmd = (CanBus_Receive.u16_Torque_Aim_Cmd);
                }
            }
            else
            {
                work_cmd_vehicle.Torque_Cmd = 0;
            }
        }

        /*******防止整车在高速时挂空挡不发指令造成IGBT关断，母线有负电流产生***/
        if ((speed_calc.Speed_20ms_ABS > (1000.0f)) && (CanBus_Receive.u16_Vcu_Hv_Ready == 3))
        {
            work_cmd_vehicle.runComd = 1;
        }

        CanBus_Receive.Can_Rece_Flag &= 0xfffe;
    }
    if ((CanBus_Receive.Can_Rece_Flag & 0x08) == 0x08)
    {
        if ((3 == fault_save.u16_Can_Fault_Send_Rq) && (fault_save.u16_Eeprom_Read_Rq == 0))
        {
            fault_save.u16_Eeprom_Read_Rq = 1;
        }
        if (3 == fault_save.u16_Can_Fault_Clr_Rq)
        {
            if (0 == fault_save.u16_Fault_Clr_Rq_Flag)
            {
                fault_save.u16_Fault_Clr_Rq_Flag = 1;
                fault_save.u16_Eeprom_Clr_Rq     = 1;
            }
        }
        /*
        if (0x03 == Eeprom_Cmd.u16_Version_Rq)
        {
            Eeprom_Cmd.u16_Version_Rq_Flag = 1;
        }*/

        CanBus_Receive.Can_Rece_Flag &= 0xfff7;
    }

    if ((speed_calc.Speed_20ms_ABS >= (500.0f)) || (ABS(work_cmd_vehicle.Torque_Cmd) > (2.0f)))
    {
        Can_Fault.u16_Can_Fault_Enable = 1;
    }
    else
    {
        Can_Fault.u16_Can_Fault_Enable = 0;
    }
}

#endif
