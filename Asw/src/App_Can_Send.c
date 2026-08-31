// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================
static void MAILBOX64_0X212(void);
static void MAILBOX65_0x39D(void);
static void MAILBOX66_0x616(void);
static void MAILBOX67_0x68C(void);
static void MAILBOX68_0x310(void);
static void MAILBOX69_0x311(void);
static void MAILBOX70_0x312(void);
static void MAILBOX71_0X313(void);
static void MAILBOX72_0x314(void);
static void MAILBOX73_0x431(void);
// CAN报文结构体定义
//==============================================
struct CAN_INIT_TX_DATA_FORMAT CANATxBoxInitDataFormat[] = {
    //  ID           处理函数   发送周期(ms)
    {0x212, MCAN_TX_BUF0, MAILBOX64_0X212, 10},         // BOX0
    {0x39D, MCAN_TX_BUF1, MAILBOX65_0x39D, 100},        // BOX1
    {0x616, MCAN_TX_BUF2, MAILBOX66_0x616, 200},        // BOX2
    {0x68C, MCAN_TX_BUF3, MAILBOX67_0x68C, 500},        // BOX3
    {0x310, MCAN_TX_BUF4, MAILBOX68_0x310, 10},         // BOX4
    {0x311, MCAN_TX_BUF5, MAILBOX69_0x311, 10},         // BOX5
    {0x312, MCAN_TX_BUF6, MAILBOX70_0x312, 10},         // BOX6
    {0x313, MCAN_TX_BUF7, MAILBOX71_0X313, 10},         // BOX7
    {0x314, MCAN_TX_BUF9, MAILBOX72_0x314, 10},         // BOX8
    {0x431, MCAN_TX_BUF8, MAILBOX73_0x431, 10},         // BOX9
};
Uint16 CANATxBoxNum = 10;             // 计算发送邮箱数
Uint16 CanA_Trans_Tickets[10];        // 每一个发送邮箱的计数器，用于周期性处理

/*********************************************************
 *功能：CAN发送数据初始化
 *输入：None
 *输出：None
 **********************************************************/
/******************************整车模式下**********************************************/
void Can_Send_Init(CAN_SEND_STRUCT* can_send_handle)
{
    can_send_handle->s32_Speed_Fb_Can       = 0;
    can_send_handle->u16_Voltage_Fb_Can     = 0;
    can_send_handle->u16_Ibus_Fb_Can        = 0;
    can_send_handle->s16_Tmotor_Fb_Can      = 0;
    can_send_handle->s16_Tigbt_Fb_Can       = 0;
    can_send_handle->s16_Tpcu_Fb_Can        = 0;
    can_send_handle->u16_Trq_Fb_Can         = 0;
    can_send_handle->u16_Mode_Fb_Can        = 0;
    can_send_handle->u16_Base_Speed_Fb_Can  = 0;
    can_send_handle->u16_Iphase_Fb_Can      = 0;
    can_send_handle->Trq_Drive_Max_Fb_Can   = 0;
    can_send_handle->Trq_Gen_Max_Fb_Can     = 0;
    can_send_handle->u16_Direction_Can      = 0;
    can_send_handle->u16_state_Can          = 0;
    can_send_handle->u16_HHC_State_Can      = 0;
    can_send_handle->u16_IGBT_Work_Fb_Can   = 0;
    can_send_handle->u16_ActDischarge_State = 0;
    can_send_handle->u16_PCU_Type           = 1;
    can_send_handle->u16_PCU_OEM            = 1;
    can_send_handle->u16_PCU_Veh_Type       = 22;
    can_send_handle->u16_Motor_Trq_Limit    = 0;
    can_send_handle->u16_Mcu_Checksum_0     = 0;
    can_send_handle->u16_Mcu_Cnt_0          = 0;
    can_send_handle->u16_Mcu_Checksum_1     = 0;
    can_send_handle->u16_Mcu_Cnt_1          = 0;
    can_send_handle->u16_Mcu_Checksum_2     = 0;
    can_send_handle->u16_Mcu_Cnt_2          = 0;
    can_send_handle->Can_Tm_Dtc             = 0;
}


/*********************************************************
 *功能：电机方向和状态判断
 *输入：反馈转速和反馈扭矩
 *输出：转向和扭矩状态
 **********************************************************/
void Can_McState_Updata(void)
{
    if (Param_Cfg_Data.str.forward_nor == 1)
    {
        if (speed_calc.Speed_20ms_ABS < (2))
        {
            CanBus_Send.u16_Direction_Can = 0;
        }
        else if (speed_calc.Speed_20ms > 0)
        {
            CanBus_Send.u16_Direction_Can = 1;
        }
        else if (speed_calc.Speed_20ms < 0)
        {
            CanBus_Send.u16_Direction_Can = 2;
        }
    }
    else
    {
        if (speed_calc.Speed_20ms_ABS < (2))
        {
            CanBus_Send.u16_Direction_Can = 0;
        }
        else if (speed_calc.Speed_20ms > 0)
        {
            CanBus_Send.u16_Direction_Can = 2;
        }
        else if (speed_calc.Speed_20ms < 0)
        {
            CanBus_Send.u16_Direction_Can = 1;
        }
    }

    if (torque_ctrl.f32_Torque_FeedBack == 0)
    {
        CanBus_Send.u16_state_Can = 0;
    }
    else if (speed_calc.Speed_20ms_ABS < (2))
    {
        CanBus_Send.u16_state_Can = 1;
    }
    else
    {
        if (((speed_calc.Speed_20ms * torque_ctrl.f32_Torque_FeedBack)) >= 0)
        {
            CanBus_Send.u16_state_Can = 1;
        }
        else
        {
            CanBus_Send.u16_state_Can = 2;
        }
    }
}

/*********************************************************
 *功能：电机故障上报处理函数，匹配整车厂协议修改
 *输入：故障标志数据
 *输出：DTC等
 **********************************************************/
void Can_Fault_Updata(void)
{
    static Uint16 fault_updata_count = 0;

    if (((System_Fault_Can.all != System_Fault.all)) || ((Diagnose_Fault_Can.all != Diagnose_Fault.all)))
    {
        fault_updata_count++;
        if (fault_updata_count >= 10)
        {
            fault_updata_count     = 0;
            System_Fault_Can.all   = System_Fault.all;
            Diagnose_Fault_Can.all = Diagnose_Fault.all;
        }
    }
    else
    {
        fault_updata_count = 0;
    }

    System_Warn_Can.all = System_Warn.all;
    /************************DTC故障判断********************************/
    if ((System_Fault_Can.bit.Fou_Fault == TRUE) || (System_Fault_Can.bit.Fov_Fault == TRUE) || (System_Fault_Can.bit.Fow_Fault == TRUE))
    {
        CanBus_Send.Can_Tm_Dtc = 169;        // IGBT模块FO故障，关管
    }
    else if (System_Fault_Can.bit.Speed_Over_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 162;        //电机过速故障，关管
    }
    else if ((System_Fault_Can.bit.Ia_Fault == TRUE) || (System_Fault_Can.bit.Ib_Fault == TRUE) || (System_Fault_Can.bit.Ic_Fault == TRUE))
    {
        CanBus_Send.Can_Tm_Dtc = 163;        //严重过流故障，关管
    }
    else if (System_Fault_Can.bit.Vbus_Over_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 164;        //电机过压故障，关管
    }
    else if (System_Fault_Can.bit.Vbus_Under_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 165;        //电机欠压故障，关管
    }
    else if (System_Fault_Can.bit.Tmotor_Over_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 166;        //电机过温故障，关管
    }
    else if (System_Fault_Can.bit.Tpcu_Over_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 167;        //电机控制器过温故障，关管
    }
    else if (System_Fault_Can.bit.Batter_12V_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 168;        //控制器电源模块故障，关管
    }
    else if (System_Fault_Can.bit.Position_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 170;        //旋变故障，关管
    }
    //	else if ((Diagnose_Fault_Can.bit.Vol_12V_High_Fault == TRUE) || (Diagnose_Fault_Can.bit.Vol_12V_Low_Fault == TRUE))
    //	{
    //		CanBus_Send.Can_Tm_Dtc = 243;   //12V电压故障，关管
    //	}
    else if ((Diagnose_Fault_Can.bit.Vol_5V_Fault == TRUE) || (Diagnose_Fault_Can.bit.Vol_15V_Fault == TRUE))
    {
        CanBus_Send.Can_Tm_Dtc = 48;        // 5V和15V电压故障，关管
    }
    else if (Diagnose_Fault_Can.bit.Eeprom_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 49;        //数据存储故障，关管
    }
    else if (System_Fault_Can.bit.TZ_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 44;        // IGBT硬件故障，关管
    }
    else if (Diagnose_Fault_Can.bit.Tigbt_Circuit_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 50;        // IGBT温度传感器故障
    }
    else if (Diagnose_Fault_Can.bit.Tpcu_Circuit_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 238;        // PCU温度传感器故障
    }
    else if (Diagnose_Fault_Can.bit.Tmotor_Circuit_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 171;        //电机温度传感器故障
    }
    else if (System_Fault_Can.bit.Ia_Sensor_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 237;        // U相电流传感器自检故障，关管
    }
    else if (System_Fault_Can.bit.Ib_Sensor_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 236;        // V相电流传感器自检故障，关管
    }
    else if (System_Fault_Can.bit.Ic_Sensor_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 235;        // W相电流传感器自检故障，关管
    }
    else if (System_Fault_Can.bit.Tigbt_Over_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 179;        // IGBT过温故障，关管
    }
    else if (System_Fault_Can.bit.Can_Bus_Fault == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 178;        // CAN通信故障
    }
    else if ((System_Warn_Can.bit.Ia_Warn == TRUE) || (System_Warn_Can.bit.Ib_Warn == TRUE) || (System_Warn_Can.bit.Ic_Warn == TRUE))
    {
        CanBus_Send.Can_Tm_Dtc = 82;
    }
    else if (System_Warn_Can.bit.Speed_Warn == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 81;
    }
    else if (System_Warn_Can.bit.Vbus_Over_Warn == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 83;
    }
    else if (System_Warn_Can.bit.Vbus_Under_Warn == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 84;
    }
    else if (System_Warn_Can.bit.Tigbt_Warn == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 89;
    }
    else if (System_Warn_Can.bit.Tmotor_Warn == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 85;
    }
    else if (System_Warn_Can.bit.Tpcu_Warn == TRUE)
    {
        CanBus_Send.Can_Tm_Dtc = 86;
    }
    else
    {
        CanBus_Send.Can_Tm_Dtc = 0;
    }
}

/*********************************************************
 *功能：CAN通讯发送数据更新，匹配整车厂协议修改
 *输入：状态数据
 *输出：CAN报文数据
 **********************************************************/
void Can_Trans_Data_Updata(void)
{
    CanBus_Send.s16_Tmotor_Fb_Can = ad_avrg.Temp_Motor_Big + 40;
    if (CanBus_Send.s16_Tmotor_Fb_Can < 0)
    {
        CanBus_Send.s16_Tmotor_Fb_Can = 0;
    }
    CanBus_Send.s16_Tigbt_Fb_Can = ad_avrg.Temp_IGBT + 40;
    if (CanBus_Send.s16_Tigbt_Fb_Can < 0)
    {
        CanBus_Send.s16_Tigbt_Fb_Can = 0;
    }
    CanBus_Send.s16_Tpcu_Fb_Can = ad_avrg.Temp_HS + 40;
    if (CanBus_Send.s16_Tpcu_Fb_Can < 0)
    {
        CanBus_Send.s16_Tpcu_Fb_Can = 0;
    }
    CanBus_Send.s32_Speed_Fb_Can   = (int32)(speed_calc.Speed_20ms_ABS * 4);
    CanBus_Send.u16_Voltage_Fb_Can = (Uint16)(ad_avrg.Vdc * 0.25f);
    CanBus_Send.u16_Ibus_Fb_Can    = (Uint16)((ad_avrg.Idc) + 500);
    CanBus_Send.u16_Trq_Fb_Can     = (Uint16)(ABS(torque_ctrl.f32_Torque_FeedBack));
    if ((fault_handle.u16_Close_Pwm_Flag == 1) || (fault_handle.u16_Torque_Zero_Flag == 1))
    {
        CanBus_Send.u16_Motor_Trq_Limit = 0;
    }
    else
    {
        CanBus_Send.u16_Motor_Trq_Limit = (Uint16)(torque_ctrl.f32_Torque_Limit_Value);
    }

    if (work_state.u16_Igbt_Work_Flag == 0)
    {
        CanBus_Send.u16_IGBT_Work_Fb_Can = 0;
    }
    else
    {
        CanBus_Send.u16_IGBT_Work_Fb_Can = 3;
    }

    if ((TRUE == hill_hold.Hill_Hold_D_Flag) || (TRUE == hill_hold.Hill_Hold_R_Flag))
    {
        CanBus_Send.u16_HHC_State_Can = 3;
    }
    else
    {
        CanBus_Send.u16_HHC_State_Can = 0;
    }

    if (actdischarge.ActDischgStd == TRUE)
    {
        CanBus_Send.u16_ActDischarge_State = 3;
    }
    else
    {
        CanBus_Send.u16_ActDischarge_State = 0;
    }
}

/*************************************************************************************
 *Function:           CAN发送数据邮箱处理
 *Description:        根据协议，发送相应的数据到相应的ID邮箱中，进行发送。
 *Parameters:
 *Returns:            NULL
 *Author:             GH
 *Date:               2016.08.9
 *************************************************************************************/
void Can_Trans(void)
{
    Uint16            i        = 0;
    uint8_t           checkSum = 0;
    stc_mcan_tx_msg_t stcTxMsg;

    for (i = 0; i < CANATxBoxNum; i++)
    {
        if ((((Param_Cfg_Data.str.command_source == ANALOG) || (Param_Cfg_Data.str.command_source == TESTBED)) && (i >= 4) && (i <= 9)) ||
            ((Param_Cfg_Data.str.command_source == VEHICLE) && (0 == Param_Cfg_Data.str.Vehicle_Calibration_flg) && ((i <= 3) || (i == 9))) ||
            ((Param_Cfg_Data.str.command_source == VEHICLE) && (1 == Param_Cfg_Data.str.Vehicle_Calibration_flg)))
        {
            CanA_Trans_Tickets[i]++;
            if (CanA_Trans_Tickets[i] >= (CANATxBoxInitDataFormat[i].TxPeriod / 2))
            {
                CanA_Trans_Tickets[i] = 0;
                CANATxBoxInitDataFormat[i].TxDealFunc();

                //							#if UARTMODE == UART_DMA
                //									Protocol_Uart_Tx.str.head = UART_HEAD;
                //									Protocol_Uart_Tx.str.Id = CANATxBoxInitDataFormat[i].MSGID;
                //									Protocol_Uart_Tx.str.len = MCAN_DLC8;
                //									Protocol_Uart_Tx.str.data0 = CANASendData.var[0];
                //									Protocol_Uart_Tx.str.data1 = CANASendData.var[1];
                //									Protocol_Uart_Tx.str.data2 = CANASendData.var[2];
                //									Protocol_Uart_Tx.str.data3 = CANASendData.var[3];
                //									Protocol_Uart_Tx.str.data4 = CANASendData.var[4];
                //									Protocol_Uart_Tx.str.data5 = CANASendData.var[5];
                //									Protocol_Uart_Tx.str.data6 = CANASendData.var[6];
                //									Protocol_Uart_Tx.str.data7 = CANASendData.var[7];

                //									for(i=0;i<(sizeof(Protocol_Uart_Tx)-1);i++)
                //											{
                //												checkSum += Protocol_Uart_Tx.data_u8[i];
                //											}
                //									Protocol_Uart_Tx.str.CheckSum = checkSum;
                //									Protocol_Uart_Tx.str.tail = UART_TAIL;
                //									UsartDmaTra(Protocol_Uart_Tx.data_u8,sizeof(Protocol_Uart_Tx));
                //							#else
                stcTxMsg.ID              = CANATxBoxInitDataFormat[i].MSGID;
                stcTxMsg.IDE             = 0U;
                stcTxMsg.RTR             = 0;
                stcTxMsg.DLC             = MCAN_DLC8;
                stcTxMsg.ESI             = 0;
                stcTxMsg.BRS             = 0;
                stcTxMsg.FDF             = 0;
                stcTxMsg.u32MsgMarker    = 0;
                stcTxMsg.u32StoreTxEvent = 0;
                stcTxMsg.u32TxBuffer     = CANATxBoxInitDataFormat[i].Buff;
                stcTxMsg.au8Data[0]      = CANASendData.var[0];
                stcTxMsg.au8Data[1]      = CANASendData.var[1];
                stcTxMsg.au8Data[2]      = CANASendData.var[2];
                stcTxMsg.au8Data[3]      = CANASendData.var[3];
                stcTxMsg.au8Data[4]      = CANASendData.var[4];
                stcTxMsg.au8Data[5]      = CANASendData.var[5];
                stcTxMsg.au8Data[6]      = CANASendData.var[6];
                stcTxMsg.au8Data[7]      = CANASendData.var[7];
                (void)MCAN_AddMsgToTxBuffer(MCAN_UNIT, &stcTxMsg);
                MCAN_EnableTxBufferRequest(MCAN_UNIT, stcTxMsg.u32TxBuffer);
                //								#endif
            }
        }
    }
}
/*********************************************************
 *功能：邮箱0 发送，匹配整车厂协议修改
 *输入：CAN报文数据 0x212
 *输出：None
 **********************************************************/
void MAILBOX64_0X212(void)
{
    Uint8 u8_Byte[7] = {0};

    CanBus_Send.u16_Mcu_Cnt_0 = CanBus_Send.u16_Mcu_Cnt_0 + 1;
    if (CanBus_Send.u16_Mcu_Cnt_0 > 15)
    {
        CanBus_Send.u16_Mcu_Cnt_0 = 0;
    }

    u8_Byte[0] = (((CanBus_Send.u16_Mcu_Cnt_0 & 0xF) << 4) + ((CanBus_Send.u16_Trq_Fb_Can & 0x300) >> 8) + ((CanBus_Send.u16_HHC_State_Can & 0x03) << 2));
    u8_Byte[1] = (CanBus_Send.u16_Trq_Fb_Can & 0xFF);
    u8_Byte[2] = (CanBus_Send.Can_Tm_Dtc & 0xFF);
    u8_Byte[3] = (CanBus_Send.u16_Voltage_Fb_Can & 0xFF);
    u8_Byte[4] = (CanBus_Send.s32_Speed_Fb_Can & 0xFF00) >> 8;
    u8_Byte[5] = (CanBus_Send.s32_Speed_Fb_Can & 0xFF);
    u8_Byte[6] =
        (CanBus_Send.u16_IGBT_Work_Fb_Can & 0x03) + ((CanBus_Send.u16_state_Can & 0x03) << 2) + ((CanBus_Send.u16_Direction_Can & 0x03) << 4) + ((CanBus_Send.u16_ActDischarge_State & 0x03) << 6);

    CanBus_Send.u16_Mcu_Checksum_0 = u8_Byte[0] + u8_Byte[1] + u8_Byte[2] + u8_Byte[3] + u8_Byte[4] + u8_Byte[5] + u8_Byte[6];
    CanBus_Send.u16_Mcu_Checksum_0 = ~(CanBus_Send.u16_Mcu_Checksum_0 & 0xFF);
    CanBus_Send.u16_Mcu_Checksum_0 = ((CanBus_Send.u16_Mcu_Checksum_0 + 1) & 0xFF);


    CANASendData.var[0] = CanBus_Send.u16_Mcu_Checksum_0 & 0xFF;
    CANASendData.var[1] = u8_Byte[0];
    CANASendData.var[2] = u8_Byte[1];
    CANASendData.var[3] = u8_Byte[2];
    CANASendData.var[4] = u8_Byte[3];
    CANASendData.var[5] = u8_Byte[4];
    CANASendData.var[6] = u8_Byte[5];
    CANASendData.var[7] = u8_Byte[6];
}

/*********************************************************
 *功能：邮箱1 发送，匹配整车厂协议修改
 *输入：CAN报文数据 0x39D
 *输出：None
 **********************************************************/
void MAILBOX65_0x39D(void)
{
    CANASendData.var[0] = (CanBus_Send.u16_Motor_Trq_Limit & 0xFF);
    CANASendData.var[1] = 0;
    CANASendData.var[2] = 0;
    CANASendData.var[3] = (Uint16)CanBus_Send.s16_Tigbt_Fb_Can & 0xFF;
    CANASendData.var[4] = ((Uint16)(CanBus_Send.s16_Tmotor_Fb_Can) & 0xFF);
    CANASendData.var[5] = (Uint16)CanBus_Send.s16_Tpcu_Fb_Can & 0xFF;
    CANASendData.var[6] = 37;
    CANASendData.var[7] = 80;
}

/*********************************************************
 *功能：邮箱2 发送，匹配整车厂协议修改
 *输入：CAN报文数据 0x616
 *输出：None
 **********************************************************/
void MAILBOX66_0x616(void)
{
    CANASendData.var[0] = 0;
    CANASendData.var[1] = 0;
    CANASendData.var[2] = 0;
    CANASendData.var[3] = 0;
    CANASendData.var[4] = 0;
    CANASendData.var[5] = 0;
    CANASendData.var[6] = 0;
    CANASendData.var[7] = 0;
}

/*********************************************************
 *功能：邮箱3 发送，匹配整车厂协议修改
 *输入：CAN报文数据 0x68C
 *输出：None
 **********************************************************/
void MAILBOX67_0x68C(void)
{
    CANASendData.var[0] = (CanBus_Send.u16_PCU_OEM & 0x1F) + ((CanBus_Send.u16_PCU_Type & 0x07) << 5);
    CANASendData.var[1] = (CanBus_Send.u16_PCU_Veh_Type & 0xFF);
    CANASendData.var[2] = 0;
    CANASendData.var[3] = 0;
    CANASendData.var[4] = 0;
    CANASendData.var[5] = 0;
    CANASendData.var[6] = 0;
    CANASendData.var[7] = 0;
}

/*********************************************************
 *功能：邮箱4 发送，匹配整车厂协议修改 310
 *输入：CAN报文数据
 *输出：None
 **********************************************************/
void MAILBOX68_0x310(void)
{
    Uint16 speed_send  = 0;
    Uint16 torque_send = 0;
    Uint16 Vdc_send    = 0;

    CANASendData.var[0] = work_state.u16_Work_State + (work_state.u16_Mode_Select << 4);
    CANASendData.var[1] = work_state.u16_Igbt_Work_Flag + (actdischarge.ActDischgStd << 1) + (CanBus_Send.u16_Direction_Can << 2) + (CanBus_Send.u16_state_Can << 4);
    if (work_state.u16_Mode_Select == cSingleBoardMode)
    {
#if 0
	    CANASendData.var[2]  = (Gpio_Input_Signal.str.Gpio_HV_Err.signal & 0x01) \
				 + ((Gpio_Input_Signal.str.Gpio_IA_Err.signal & 0x01) << 1) \
				 + ((Gpio_Input_Signal.str.Gpio_IC_Err.signal & 0x01) << 2) \
				 + ((Gpio_Input_Signal.str.Gpio_15V_Err.signal & 0x01) << 3) \
				 + ((Gpio_Input_Signal.str.Gpio_5V_Err.signal & 0x01) << 4) \
				 + ((Gpio_Input_Signal.str.Gpio_FOU_Err.signal & 0x01) << 5) \
				 + ((Gpio_Input_Signal.str.Gpio_FOV_Err.signal & 0x01) << 6) \
				 + ((Gpio_Input_Signal.str.Gpio_FOW_Err.signal & 0x01) << 7);
	    CANASendData.var[3]  = (Gpio_Input_Signal.str.Gpio_Key.signal & 0x01) \
				 + ((Gpio_Input_Signal.str.Gpio_6805_Errhold.signal & 0x01) << 1) \
				 + ((Gpio_Input_Signal.str.Gpio_6805_Err.signal & 0x01) << 2) \
				 + ((Gpio_Input_Signal.str.Gpio_6805_Errdc1.signal & 0x01) << 3) \
				 + ((Gpio_Input_Signal.str.Gpio_6805_Errdc2.signal & 0x01) << 4) \
				 + ((Gpio_Input_Signal.str.Gpio_6805_Errdc3.signal & 0x01) << 5) \
				 + ((Gpio_Input_Signal.str.Gpio_TZ_Err.signal & 0x01) << 6);
#endif
        CANASendData.var[2] = 0;
        CANASendData.var[3] = 0;        //((Gpio_Input_Signal.str.Gpio_TZ_Err.signal & 0x01) << 6);
        CANASendData.var[4] = 0;
        CANASendData.var[5] = 0;
        CANASendData.var[6] = 0;
        CANASendData.var[7] = 0;
    }
    else
    {
        speed_send          = (Uint16)((speed_calc.Speed_20ms) + 20000);
        CANASendData.var[2] = (speed_send >> 8) & 0xFF;
        CANASendData.var[3] = speed_send & 0xFF;
        torque_send         = (Uint16)((torque_ctrl.f32_Torque_Cmd_Filter * 10) + 2000);
        Vdc_send            = (Uint16)(ad_avrg.Vdc);
        CANASendData.var[4] = (torque_send >> 4) & 0xFF;
        CANASendData.var[5] = ((torque_send & 0xF) << 4) + ((Vdc_send >> 8) & 0xF);
        CANASendData.var[6] = Vdc_send & 0xFF;
        CANASendData.var[7] = CanBus_Send.s16_Tmotor_Fb_Can;
        //		CANASendData.var[7]  = ad_avrg.HalfVdc + 40;
    }
}

/*********************************************************
 *功能：邮箱5 发送，匹配整车厂协议修改 311
 *输入：CAN报文数据
 *输出：None
 **********************************************************/
void MAILBOX69_0x311(void)
{
    static Uint16 singleboard_mode_cnt = 1;

    Uint16 vsd_send = 0;
    Uint16 vsq_send = 0;
    Uint16 isd_send = 0;

    vsd_send = (Uint16)((vdq_calc.UdFilt * 1000) + 1000);
    vsq_send = (Uint16)((vdq_calc.UqFilt * 1000) + 1000);
    isd_send = (Uint16)((pid_id.Ref * 10) + 10000);

    if (work_state.u16_Mode_Select == cSingleBoardMode)
    {
        if (singleboard_mode_cnt == 1)
        {
            CANASendData.var[0]  = (singleboard_mode_cnt << 4) + ((ad_obj.Ia.Digital_Value >> 8) & 0x0F);
            CANASendData.var[1]  = ad_obj.Ia.Digital_Value & 0xFF;
            CANASendData.var[2]  = (ad_obj.ISH.Digital_Value >> 4) & 0xFF;
            CANASendData.var[3]  = ((ad_obj.ISH.Digital_Value & 0x0F) << 4) + ((ad_obj.ISL.Digital_Value >> 8) & 0x0F);
            CANASendData.var[4]  = ad_obj.ISL.Digital_Value & 0xFF;
            CANASendData.var[5]  = (ad_obj.Vdc.Digital_Value >> 4) & 0xFF;
            CANASendData.var[6]  = ((ad_obj.Vdc.Digital_Value & 0x0F) << 4) + ((ad_obj.V_Temp_IGBT.Digital_Value >> 8) & 0x0F);
            CANASendData.var[7]  = ad_obj.V_Temp_IGBT.Digital_Value & 0xFF;
            singleboard_mode_cnt = 2;
        }
        else if (singleboard_mode_cnt == 2)
        {
            CANASendData.var[0]  = (singleboard_mode_cnt << 4) + ((ad_obj.Ic.Digital_Value >> 8) & 0x0F);
            CANASendData.var[1]  = ad_obj.Ic.Digital_Value & 0xFF;
            CANASendData.var[2]  = (ad_obj.Idc.Digital_Value >> 4) & 0xFF;
            CANASendData.var[3]  = ((ad_obj.Idc.Digital_Value & 0x0F) << 4) + ((ad_obj.V_Temp_HS.Digital_Value >> 8) & 0x0F);
            CANASendData.var[4]  = ad_obj.V_Temp_HS.Digital_Value & 0xFF;
            CANASendData.var[5]  = (ad_obj.V_Temp_Motor1.Digital_Value >> 4) & 0xFF;
            CANASendData.var[6]  = ((ad_obj.V_Temp_Motor1.Digital_Value & 0x0F) << 4) + ((ad_obj.V_P15V.Digital_Value >> 8) & 0x0F);
            CANASendData.var[7]  = ad_obj.V_P15V.Digital_Value & 0xFF;
            singleboard_mode_cnt = 1;
        }
    }
    else
    {
        CANASendData.var[0] = CanBus_Send.s16_Tpcu_Fb_Can;
        CANASendData.var[1] = CanBus_Send.s16_Tigbt_Fb_Can;
        CANASendData.var[2] = (vsd_send >> 8) & 0xFF;
        CANASendData.var[3] = vsd_send & 0xFF;
        CANASendData.var[4] = (vsq_send >> 8) & 0xFF;
        CANASendData.var[5] = vsq_send & 0xFF;
        CANASendData.var[6] = (isd_send >> 8) & 0xFF;
        CANASendData.var[7] = isd_send & 0xFF;
    }
}

/*********************************************************
 *功能：邮箱6 发送，匹配整车厂协议修改 312
 *输入：CAN报文数据
 *输出：None
 **********************************************************/
void MAILBOX70_0x312(void)
{
    static Uint16 singleboard_mode_cnt = 1;

    Uint16 isq_send = 0;
    Uint16 id_send  = 0;
    Uint16 iq_send  = 0;
    Uint16 idc_send = 0;

    isq_send = (Uint16)((pid_iq.Ref * 10) + 10000);
    id_send  = (Uint16)((pid_id.Fdb * 10) + 10000);
    iq_send  = (Uint16)((pid_iq.Fdb * 10) + 10000);
    idc_send = (Uint16)((ad_avrg.Idc * 10) + 10000);

    if (work_state.u16_Mode_Select == cSingleBoardMode)
    {
        if (singleboard_mode_cnt == 1)
        {
            CANASendData.var[0] = (singleboard_mode_cnt << 4) + ((ad_obj.V_P5V.Digital_Value >> 8) & 0x0F);
            CANASendData.var[1] = ad_obj.V_P5V.Digital_Value & 0xFF;
            CANASendData.var[2] = (ad_obj.V_P12V.Digital_Value >> 4) & 0xFF;
            CANASendData.var[3] = ((ad_obj.V_P12V.Digital_Value & 0x0F) << 4);
            //            CANASendData.var[3]  = ((ad_obj.V_P12V.Digital_Value & 0x0F) << 4) + ((ad_obj.V_VKey.Digital_Value >> 8) & 0x0F);
            //            CANASendData.var[4]  = ad_obj.V_VKey.Digital_Value & 0xFF;
            CANASendData.var[5] = (ad_obj.Ib.Digital_Value >> 4) & 0xFF;
            CANASendData.var[6] = ((ad_obj.Ib.Digital_Value & 0x0F) << 4) + ((ad_obj.Id.Digital_Value >> 8) & 0x0F);
            CANASendData.var[7] = ad_obj.Id.Digital_Value & 0xFF;
        }
    }
    else
    {
        CANASendData.var[0] = (isq_send >> 8) & 0xFF;
        CANASendData.var[1] = isq_send & 0xFF;
        CANASendData.var[2] = (id_send >> 8) & 0xFF;
        CANASendData.var[3] = id_send & 0xFF;
        CANASendData.var[4] = (iq_send >> 8) & 0xFF;
        CANASendData.var[5] = iq_send & 0xFF;
        CANASendData.var[6] = (idc_send >> 8) & 0xFF;
        CANASendData.var[7] = idc_send & 0xFF;
    }
}

/*********************************************************
 *功能：邮箱7 发送，匹配整车厂协议修改 313
 *输入：CAN报文数据
 *输出：None
 **********************************************************/
void MAILBOX71_0X313(void)
{
    static Uint16 fault_send_flag  = 2;
    Uint32        fault_flag_32bit = 0;
    Uint16        fault_flag_16bit = 0;

    if (fault_send_flag == 2)
    {
        fault_flag_32bit = System_Fault.all;
        fault_flag_16bit = interrupt_Fault.all;
        fault_send_flag  = 1;
    }
    else
    {
        fault_flag_32bit = Diagnose_Fault.all;
        fault_flag_16bit = System_Warn.all;
        fault_send_flag  = 2;
    }

    CANASendData.var[0] = fault_send_flag;
    CANASendData.var[1] = (fault_flag_32bit >> 24) & 0xFF;
    CANASendData.var[2] = (fault_flag_32bit >> 16) & 0xFF;
    CANASendData.var[3] = (fault_flag_32bit >> 8) & 0xFF;
    CANASendData.var[4] = fault_flag_32bit & 0xFF;
    CANASendData.var[5] = (fault_flag_16bit >> 8) & 0xFF;
    CANASendData.var[6] = fault_flag_16bit & 0xFF;
    CANASendData.var[7] = 0;
}

void MAILBOX72_0x314(void)
{
    static Uint16 data[4] = {0, 0, 0, 0};

    //    CANASendData.var[0] = ((Uint16)NumTimer[0] >> 8) & 0xFF;
    //    CANASendData.var[1] = (Uint16)NumTimer[0] & 0xFF;
    //    CANASendData.var[2] = (Uint16)NumTimer[1] & 0xFF;
    //    CANASendData.var[3] = (Uint16)NumTimer[2] & 0xFF;
    //    CANASendData.var[4] = (Uint16)NumTimer[3] & 0xFF;
    //    CANASendData.var[5] = (Uint16)NumTimer[4] & 0xFF;
    //    CANASendData.var[6] = (Uint16)NumTimer[5] & 0xFF;
    //    CANASendData.var[7] = 0;

    data[0] = (Uint16)((speed_calc.Speed_Table * 1) + 10000);
    data[1] = (Uint16)((torque_ctrl.f32_External_Char_Torque * 10) + 10000);
    data[2] = (Uint16)((torque_ctrl.f32_Torque_Cmd_Filter * 10) + 10000);
    data[3] = (Uint16)((ad_obj.V_Acc1.Digital_Value * 1) + 10000);

    data[0] = (Uint16)((Param_Cfg_Data.str.rms_fault_set_rsv30 * 1) + 10000);

    CANASendData.var[0] = (data[0] >> 8) & 0xFF;
    CANASendData.var[1] = data[0] & 0xFF;
    CANASendData.var[2] = (data[1] >> 8) & 0xFF;
    CANASendData.var[3] = data[1] & 0xFF;
    CANASendData.var[4] = (data[2] >> 8) & 0xFF;
    CANASendData.var[5] = data[2] & 0xFF;
    CANASendData.var[6] = (data[3] >> 8) & 0xFF;
    CANASendData.var[7] = data[3] & 0xFF;
}

/*********************************************************
 *功能：邮箱8 发送，匹配整车厂协议修改 431
 *输入：CAN报文数据
 *输出：None
 **********************************************************/
void MAILBOX73_0x431(void)
{
    Uint16 address    = 0;
    Uint16 word_data  = 0;
    Uint16 word_data2 = 0;
    Uint16 word_data3 = 0;
    Uint16 i          = 0;

    if (etheta.SendFlag == 1)
    {
        address   = 7338;
        word_data = Param_Cfg_Data.str.pos_init;
    }
    else if (calibrate.param_data_read == 1)
    {
        address = calibrate.param_read_address[0];
        if (address == 0)
        {
            calibrate.param_data_read = 0;
            return;
        }
        word_data = Param_Cfg_Data.array[(address - 7200)];
        for (i = 0; i < 9; i++)
        {
            calibrate.param_read_address[i] = calibrate.param_read_address[i + 1];
        }
        calibrate.param_read_address[9] = 0;
    }
    else if (calibrate.fault_data_read_allow == 1)
    {
        address    = calibrate.fault_data_cnt * 3;
        word_data  = fault_save_data.all[address];
        word_data2 = fault_save_data.all[address + 1];
        word_data3 = fault_save_data.all[address + 2];
    }


    if ((etheta.SendFlag == 1) || (calibrate.param_data_read == 1))
    {
        CANASendData.var[0] = 1;
        CANASendData.var[1] = 0;
        CANASendData.var[2] = (address >> 8) & 0xFF;
        CANASendData.var[3] = address & 0xFF;
        CANASendData.var[4] = (word_data >> 8) & 0xFF;
        CANASendData.var[5] = word_data & 0xFF;
        CANASendData.var[6] = 0;
        CANASendData.var[7] = 0;

        if (etheta.SendFlag == 1)
        {
            etheta.SendFlag = 0;
        }
    }
    else if (calibrate.fault_data_read_allow == 1)
    {
        CANASendData.var[0] = 2 + ((calibrate.fault_group_num & 0x3) << 4) + ((calibrate.fault_data_cnt & 0x300) >> 2);
        CANASendData.var[1] = calibrate.fault_data_cnt & 0xFF;
        CANASendData.var[2] = (word_data >> 8) & 0xFF;
        CANASendData.var[3] = word_data & 0xFF;
        CANASendData.var[4] = (word_data2 >> 8) & 0xFF;
        CANASendData.var[5] = word_data2 & 0xFF;
        CANASendData.var[6] = (word_data3 >> 8) & 0xFF;
        CANASendData.var[7] = word_data3 & 0xFF;

        calibrate.fault_data_cnt++;
        if (calibrate.fault_data_cnt >= 330)
        {
            calibrate.fault_data_cnt        = 0;
            calibrate.fault_data_read_allow = 0;
        }
    }
}
