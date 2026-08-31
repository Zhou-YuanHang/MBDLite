#include "main.h"

/********************************************************************
*
*														 	 _______
*															 |			|
*sync___________50ms___________|	1ms	|
*														______________
*						   							|				 			|
*Byte0______64osc__________	|	 	32osc 	 	|
*				    			___________________________
*			     			 |	        								|
*Byte1___32osc___|	   			 64osc	  			|
*
*
*SIF数据发送时位状态
*
**********************************************************************/

/****************MACRO DEFINE*****************/

void SendByte(uint8_t LevelLowTime,uint8_t LevelHighTime,SIF_BIT_CTRL_T *datamode)
 {
	if(SIF_Bit_Ctrl.CtrlMode == SWITCHSTART )
	{
		SIF_Bit_Ctrl.BitHighTime = LevelHighTime;
		SIF_Bit_Ctrl.BitLowTime = LevelLowTime;
		SIF_Bit_Ctrl.CtrlState = LEVEL0;
		SIF_Bit_Ctrl.CtrlMode = SWITCHOFF;
	}
	switch(SIF_Bit_Ctrl.CtrlState)
	{
		case LEVEL0:
			{
				SIF_Bit_Ctrl.BitLowTime -- ;
				if(SIF_Bit_Ctrl.BitLowTime == (0))
				{
					SIF_Bit_Ctrl.CtrlState = LEVEL1;
				}
				break;
			}
		case LEVEL1:
			{
				SIF_Bit_Ctrl.BitHighTime--;
				if(SIF_Bit_Ctrl.BitHighTime == (0))
				{
					datamode->CtrlMode = SWITCHOFF;
					SIF_Bit_Ctrl.CtrlState = LEVEL0;
				}
				break;
			}
	}
}

	static uint8_t Buffcnt = 0;
	static uint8_t Bytecnt = 0;
	static uint8_t ByteState = 0;
	static uint8_t data1=0;
	static uint8_t cnt=0;

void SIF_Send_State(uint8_t Mode,uint8_t data)
{

	switch(Mode)
	{
		case SYNC_SIGNAL:
			SendByte(SIF_SYNC_Bit_Ctrl.BitLowTime,SIF_SYNC_Bit_Ctrl.BitHighTime,&SIF_SYNC_Bit_Ctrl);
			if(SIF_SYNC_Bit_Ctrl.CtrlMode == SWITCHOFF)
			{
				SIF_Bit_Ctrl.CtrlMode = SWITCHSTART;
				SIF_SYNC_Bit_Ctrl.CtrlMode = SWITCHSTART;
				SIF_Send_ctrl.CtrlMode = SEND_BUFF;
				SIF_DATA0_Bit_Ctrl.CtrlMode = SWITCHOFF;
				SIF_DATA1_Bit_Ctrl.CtrlMode = SWITCHOFF;
			}
			break;
		case SEND_BUFF:
			if(Bytecnt == 0)
			{
				data1= data;
			}
			if((Bytecnt < 8) && ((SIF_DATA0_Bit_Ctrl.CtrlMode == SWITCHOFF)||(SIF_DATA1_Bit_Ctrl.CtrlMode == SWITCHOFF)))
			{
				SIF_Bit_Ctrl.CtrlMode = SWITCHSTART;
				SIF_DATA0_Bit_Ctrl.CtrlMode = SWITCHSTART;
				SIF_DATA1_Bit_Ctrl.CtrlMode = SWITCHSTART;
//				ByteState = data1 & 0x01;
//				data1 = data1>>1;
				ByteState = (data1 & 0x80)>>7;
				data1 = data1<<1;
				Bytecnt++;
			}
			if(ByteState == 1)
			{
				SendByte(SIF_DATA1_Bit_Ctrl.BitLowTime,SIF_DATA1_Bit_Ctrl.BitHighTime,&SIF_DATA1_Bit_Ctrl);
			}
			else
			{
				SendByte(SIF_DATA0_Bit_Ctrl.BitLowTime,SIF_DATA0_Bit_Ctrl.BitHighTime,&SIF_DATA0_Bit_Ctrl);
			}
			if((Bytecnt == 8) && ((SIF_DATA0_Bit_Ctrl.CtrlMode == SWITCHOFF)||(SIF_DATA1_Bit_Ctrl.CtrlMode == SWITCHOFF)))
				{
					Bytecnt=0;
					if(Buffcnt != (sizeof(SendDataSIF)-1))
					{
						SIF_Send_ctrl.CtrlMode = SEND_BUFF;
						Buffcnt++;
					}
					else if(Buffcnt == (sizeof(SendDataSIF)-1)) 
					{   
						Buffcnt=0;
						SIF_Bit_Ctrl.CtrlMode = SWITCHSTART;
						SIF_Send_ctrl.CtrlMode = SYNC_SIGNAL;
					}
				}
			break;
	}
}

void SIF_Send_InterHandler(void)
{

    static uint8_t *p_BYTE;
    p_BYTE = (uint8_t *)(&SendDataSIF.array[0]);

	switch(SIF_Send_ctrl.CtrlMode)
	{
		case SYNC_SIGNAL:
		{
			SIF_Send_State(SIF_Send_ctrl.CtrlMode,0);
			break;
		}
		case SEND_BUFF:
		{
			SIF_Send_State(SIF_Send_ctrl.CtrlMode,*(p_BYTE+Buffcnt));
			break;
		}
	}
	if (SendOutFlip == 0)
	{
		if(SIF_Bit_Ctrl.CtrlState == LEVEL1)
		{
			GPIOOutput_DGO_YXT_b(PIN_SET);
		}
		else
		{
			GPIOOutput_DGO_YXT_b(PIN_RESET);
		}
	}
	else if (SendOutFlip == 1)
	{
		if(SIF_Bit_Ctrl.CtrlState == LEVEL1)
		{
			GPIOOutput_DGO_YXT_b(PIN_RESET);
		}
		else
		{
			GPIOOutput_DGO_YXT_b(PIN_SET);
		}

	}

}

