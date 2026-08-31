#include "main.h"


/****************PARAMETER DEFINE*****************/
FAULT_STATE  BatteryFaultState1;
MCU_FAULT_STATE McuFaultState1;
MCU_STATE_1	McuState1;
CAR_STATE_1 CarState1;  
union PARAM_SEND_DATA SendDataSIF;

SIF_SEND_CTRL_T SIF_Send_ctrl;
SIF_BIT_CTRL_T SIF_Bit_Ctrl;
SIF_BIT_CTRL_T SIF_SYNC_Bit_Ctrl;
SIF_BIT_CTRL_T SIF_DATA0_Bit_Ctrl;
SIF_BIT_CTRL_T SIF_DATA1_Bit_Ctrl;

uint16_t   SendOutFlip = SENDOOUTPUTFLIP;
/****************FUNCTION DEFINE*****************/

void SIF_Send_Data_init(void)
{
	BatteryFaultState1.all = 0;
	McuFaultState1.all = 0;
	McuState1.all = 0;
	CarState1.all = 0;
	SendDataSIF.str.DecNUM = 0x04; /// 金鹏固定设备编号
	SendDataSIF.str.SerNUM = 0x01; /// 金鹏固定设备流水号
	SendDataSIF.str.BatteryFaultState = BatteryFaultState1.all;
	SendDataSIF.str.MCUFaultState =	McuFaultState1.all;
	SendDataSIF.str.BatterySOC = 0;
	SendDataSIF.str.BatteryVolt = 0;
	SendDataSIF.str.SpeedHigh = 0;
	SendDataSIF.str.SpeedLow = 0;
	SendDataSIF.str.MCUState = McuState1.all;
	SendDataSIF.str.reserve9 = 0;
	SendDataSIF.str.CarState = CarState1.all;
	SendDataSIF.str.VerifyData = SIF_VerifyData(SendDataSIF.array,(sizeof(SendDataSIF)-1));

}

void SIF_Ctrl_Send_init(void)
{
	SIF_Send_ctrl.CtrlMode = SYNC_SIGNAL;
	SIF_Send_ctrl.DelayTime = SYNC_LOW_CNT;
	SIF_Send_ctrl.SendTime = 0;
	SIF_Send_ctrl.pData = NULL;
}

void SIF_BitTime_init(void)
{

	SIF_Bit_Ctrl.CtrlMode = SWITCHSTART;
	SIF_Bit_Ctrl.CtrlState = LEVEL0;

	SIF_SYNC_Bit_Ctrl.BitHighTime = SYNC_HIGH_CNT;
	SIF_SYNC_Bit_Ctrl.BitLowTime =  SYNC_LOW_CNT;
	SIF_SYNC_Bit_Ctrl.CtrlMode   = SWITCHSTART;

	SIF_DATA1_Bit_Ctrl.BitHighTime = BIT1HIGHCNT;
	SIF_DATA1_Bit_Ctrl.BitLowTime = BIT1LOWCNT;
	SIF_DATA1_Bit_Ctrl.CtrlMode = SWITCHOFF;

	SIF_DATA0_Bit_Ctrl.BitHighTime = BIT0HIGHCNT;
	SIF_DATA0_Bit_Ctrl.BitLowTime = BIT0LOWCNT;
	SIF_DATA0_Bit_Ctrl.CtrlMode = SWITCHOFF;
}

void SIF_Data_Init(void)
{
	SIF_Ctrl_Send_init();
	SIF_Send_Data_init();
	SIF_BitTime_init();
}


/************************
* McuFault由应用层更新
* 
*************************/
void SIF_McuFaultUpdata(void)
{
//	McuFaultState1.bit.Break_Fault=0;
//	McuFaultState1.bit.Curr_Fault=0;
//	McuFaultState1.bit.HallFault=0;
//	McuFaultState1.bit.LowVolt=0;
//	McuFaultState1.bit.MOS_Fault=0;
//	McuFaultState1.bit.OverVolt=0;
//	McuFaultState1.bit.Stall=0;
//	McuFaultState1.bit.TwistGripFault=0;
}

/************************
* McuState由应用层更新
* 
*************************/
void SIF_McuStateUpdata(void)
{
//	McuState1.bit.ChargeState=0;
//	McuState1.bit.GearState=0;
//	McuState1.bit.HDCState=0;
//	McuState1.bit.SpeedState=0;
//	McuState1.bit.VoltState=0;
}

/************************
* Fault由应用层更新
* 
*************************/
void SIF_BatteryFaultUpdata(void)
{
//	BatteryFaultState1.bit.Fault_Warn = 0;
//	BatteryFaultState1.bit.HighTemp_Fault = 0;
//	BatteryFaultState1.bit.LowTemp_Fault = 0;
//	BatteryFaultState1.bit.MOS_Fault = 0;
//	BatteryFaultState1.bit.ShortCircuit = 0;
//	BatteryFaultState1.bit.SOH_Fault = 0;
}
/************************
* 档位由应用层更新
* 
*************************/
void SIF_CarStateUpdata(void)
{
	CarState1.bit.SpeedState = 0;
	CarState1.bit.Batterytype = 0;
}

void SIF_Data_Updata(void)
{
   if(SIF_Send_ctrl.CtrlMode == SYNC_SIGNAL)
   {
		SIF_BatteryFaultUpdata();//电池故障
		SIF_CarStateUpdata();//档位
		SIF_McuStateUpdata();//
		SIF_McuFaultUpdata();//电机故障
		SendDataSIF.str.BatteryFaultState = BatteryFaultState1.all;
		SendDataSIF.str.MCUFaultState =	McuFaultState1.all;
		SendDataSIF.str.BatterySOC = 81;
		SendDataSIF.str.BatteryVolt = ad_avrg.Vdc;
		//SendDataSIF.str.SpeedHigh = speed_calc.Speed_20ms_ABS * 47.0 / 9000;;
		SendDataSIF.str.SpeedLow = 255;
		SendDataSIF.str.MCUState = McuState1.all;
		SendDataSIF.str.reserve9 = 0;
		SendDataSIF.str.CarState = CarState1.all;
		SendDataSIF.str.VerifyData=SIF_VerifyData(SendDataSIF.array,(sizeof(SendDataSIF)/sizeof(uint8_t)-1));
   }
}

void SIF_Data_Send_interhandle(void)
{
    SIF_Data_Updata();
    SIF_Send_InterHandler();
}

