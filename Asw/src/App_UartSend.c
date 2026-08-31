#include "main.h"

uint8_t m_au8RxBuf[APP_FRAME_LEN_MAX] = {0};
uint8_t m_au8TxBuf[APP_FRAME_LEN_MAX] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x7F};
// uint8_t	m_au8TxBuf1[APP_FRAME_LEN_MAX1]={0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x80 ,0x7F};
// typedef union PROTOCOL_UNION *Protocol_Uart;

union UART_REV_UNION Protocol_Uart_Rx;
union UART_SEND_UNION Protocol_Uart_Tx;
BMS_INFO Battery_Msg;

union UART_HANDSHART_UNION Uart_Master_Handshart;
union UART_HANDSHART_UNION Uart_Slave_Handshart;

uint8_t isMaster = 0; // 0表示从机 1表示主机
uint8_t recflag = 0;
uint8_t HandShakeFlag = 0; // 握手成功标志位 0表示没成功 1表示握手成功
uint8_t HandShakeCnt = 0;  // 握手成功标志位 0表示没成功 1表示握手成功
void App_Uart_Init()
{

	Battery_Msg.Vbus = 0.0;								  ///< 电池组总电压
	Battery_Msg.Ibus = 0.0;								  ///< 电池组母线电流
	Battery_Msg.Battery_SOC = 0.0;						  ///< 电池组SOC
	Battery_Msg.Battery_SOH = 0;						  ///< 电池组SOH
	Battery_Msg.Cell_Undervoltage_Value = 0.0;			  ///< 单体欠压值
	Battery_Msg.Battery_Max_Temperature = 0;			  ///< 电池组最高温度 偏移量-40
	Battery_Msg.Battery_Min_Temperature = 0;			  ///< 电池组最低温度 偏移量-40
	Battery_Msg.Overcharge_Count = 0;					  ///< 过充电次数
	Battery_Msg.Overdischarge_Count = 0;				  ///< 过放电次数
	Battery_Msg.Cycle_Count = 0;						  ///< 电池组循环次数
	Battery_Msg.Incomplete_Charge_Count = 0;			  ///< 充电不完整次数
	Battery_Msg.MaxContinuous_Discharge_Current = 0.0;	  ///< 最大允许持续放电流
	Battery_Msg.MaxInstantaneous_Discharge_Current = 0.0; ///< 最大允许瞬间放电流
	Battery_Msg.MaxRegenerative_Charge_Current = 0.0;	  ///< 允许最大回馈充电流
	Battery_Msg.Charging_Current = 0.0;					  ///< 充电需求电流
	Battery_Msg.Charging_Voltage = 0.0;					  ///< 充电需求电压
	Battery_Msg.BatteryStatus.all = 0;					  /// 电池组状态
	Battery_Msg.Bms_Fault_Code.all = 0;					  /// 电池故障代码
	Battery_Msg.Insulation_Resistance = 0;				  ///< 绝缘电阻值
	Battery_Msg.Vendor_Code = 0;						  ///< 供应商代码
	Battery_Msg.Hardware_Code = 0;						  ///< 硬件代码
	Battery_Msg.Software_Code = 0;						  ///< 软件代码
	Battery_Msg.Max_Cell_Voltage = 0.0;					  ///< 最高单体电压值
	Battery_Msg.Min_Cell_Voltage = 0.0;					  ///< 最低单体电压值
	Battery_Msg.Battery_Series_Count = 0;				  ///< 电池组串数
}
/***************************************************
握手
***************************************************/
void Uart_HandShark(void)
{
	Uart_Slave_Handshart.str.head = UART_HEAD;
	Uart_Slave_Handshart.str.MasterAddr = UART_MASTER_IOT_CTRL;
	Uart_Slave_Handshart.str.CtrlCmd = UART_HANDSHAKE_CMD;
	Uart_Slave_Handshart.str.SlaveAddr = UART_SLAVE_BMS_CTRL;
	Uart_Slave_Handshart.str.CheckXor = UART_HANDSHAKE_CMD;
	Uart_Slave_Handshart.str.tail = UART_TAIL;
	Uart485DmaTra(Uart_Slave_Handshart.data_u8, sizeof(Uart_Slave_Handshart));
}

void Uart_Read(void)
{
}
void Uart_Write(void)
{
}
void UartSendData_Read(void)
{
	Battery_Msg.Vbus = ((Protocol_Uart_Rx.str.data[0] << 8) + (Protocol_Uart_Rx.str.data[1])) / 10.0;
	Battery_Msg.Ibus = ((Protocol_Uart_Rx.str.data[2] << 8) + (Protocol_Uart_Rx.str.data[3])) / 10.0;
	Battery_Msg.Battery_SOC = ((Protocol_Uart_Rx.str.data[4] << 8) + (Protocol_Uart_Rx.str.data[5])) / 10.0;
	Battery_Msg.Battery_SOH = Protocol_Uart_Rx.str.data[6];
	Battery_Msg.Cell_Undervoltage_Value = ((Protocol_Uart_Rx.str.data[7] << 8) + (Protocol_Uart_Rx.str.data[8])) / 1000.0;
	Battery_Msg.Battery_Max_Temperature = Protocol_Uart_Rx.str.data[9] - 40;
	Battery_Msg.Battery_Min_Temperature = Protocol_Uart_Rx.str.data[10] - 40;
	Battery_Msg.Overcharge_Count = ((Protocol_Uart_Rx.str.data[11] << 8) + (Protocol_Uart_Rx.str.data[12]));
	Battery_Msg.Overdischarge_Count = ((Protocol_Uart_Rx.str.data[13] << 8) + (Protocol_Uart_Rx.str.data[14]));
	Battery_Msg.Cycle_Count = ((Protocol_Uart_Rx.str.data[15] << 8) + (Protocol_Uart_Rx.str.data[16]));
	Battery_Msg.Incomplete_Charge_Count = ((Protocol_Uart_Rx.str.data[17] << 8) + (Protocol_Uart_Rx.str.data[18]));
	Battery_Msg.MaxContinuous_Discharge_Current = ((Protocol_Uart_Rx.str.data[19] << 8) + (Protocol_Uart_Rx.str.data[20])) / 10.0;
	Battery_Msg.MaxInstantaneous_Discharge_Current = ((Protocol_Uart_Rx.str.data[21] << 8) + (Protocol_Uart_Rx.str.data[22])) / 10.0;
	Battery_Msg.MaxRegenerative_Charge_Current = ((Protocol_Uart_Rx.str.data[23] << 8) + (Protocol_Uart_Rx.str.data[24])) / 10.0;
	Battery_Msg.Charging_Current = ((Protocol_Uart_Rx.str.data[25] << 8) + (Protocol_Uart_Rx.str.data[26])) / 10.0;
	Battery_Msg.Charging_Voltage = ((Protocol_Uart_Rx.str.data[27] << 8) + (Protocol_Uart_Rx.str.data[27])) / 10.0;
	Battery_Msg.BatteryStatus.all = Protocol_Uart_Rx.str.data[29];
	Battery_Msg.Bms_Fault_Code.all = ((Protocol_Uart_Rx.str.data[29] << 8) + (Protocol_Uart_Rx.str.data[30]));
	Battery_Msg.Insulation_Resistance = ((Protocol_Uart_Rx.str.data[31] << 8) + (Protocol_Uart_Rx.str.data[32]));
	Battery_Msg.Vendor_Code = Protocol_Uart_Rx.str.data[33];
	Battery_Msg.Hardware_Code = Protocol_Uart_Rx.str.data[34];
	Battery_Msg.Software_Code = Protocol_Uart_Rx.str.data[35];
	Battery_Msg.Max_Cell_Voltage = ((Protocol_Uart_Rx.str.data[36] << 8) + (Protocol_Uart_Rx.str.data[37])) / 1000.0;
	Battery_Msg.Min_Cell_Voltage = ((Protocol_Uart_Rx.str.data[38] << 8) + (Protocol_Uart_Rx.str.data[39])) / 1000.0;
	Battery_Msg.Battery_Series_Count = ((Protocol_Uart_Rx.str.data[40] << 8) + (Protocol_Uart_Rx.str.data[41]));
}

void Uart_SendData(void)
{
	if (1 == isMaster) // 主机
	{
		Uart_HandShark();
		if (HandShakeFlag == 0) // 先握手
		{
			if (HandShakeCnt < 40U)
			{
				HandShakeCnt++;
				Uart_HandShark();
			}
			else
			{
				// 握手不成功两秒后停掉
			}
		}
		else if (HandShakeFlag == 1) // 握手成功轮训请求
		{
			Protocol_Uart_Tx.str.head = UART_HEAD;
			Protocol_Uart_Tx.str.MasterAddr = UART_MASTER_IOT_CTRL;
			Protocol_Uart_Tx.str.SlaveAddr = UART_SLAVE_BMS_CTRL;
			Protocol_Uart_Tx.str.CtrlCmd = UART_READ_CMD;
			Protocol_Uart_Tx.str.DataAddr = 0x01;
			Protocol_Uart_Tx.str.len = 0x2a;
			Protocol_Uart_Tx.str.CheckXor = 0x7d;
			Protocol_Uart_Tx.str.tail = UART_TAIL;
			Uart485DmaTra(Protocol_Uart_Tx.data_u8, sizeof(Protocol_Uart_Tx));
		}
	}
	else if (0 == isMaster) // 从机
	{
		// 收到才回
	}
}

void UsartDmaRcv(void)
{
	if (Protocol_Uart_Rx.str.head == UART_HEAD)
	{
		recflag = 1;	   // 串口收到数据
		if (1 == isMaster) // 主机
		{
			if (HandShakeFlag == 0)
			{
				// 判断握手指令
				// 握手成功
				HandShakeFlag = 1;
			}
			else
			{
				// 判断数据校验位
				UartSendData_Read();
			}
		}
		else if (0 == isMaster) // 从机
		{
			//
		}
	}
}
