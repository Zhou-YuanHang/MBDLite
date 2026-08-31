#ifndef	APP_PRECHARGEJUDGE_C
#define	APP_PRECHARGEJUDGE_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************
*功能：预充电判断数据初始化
*输入：None
*输出：None
**********************************************************/
void Precharge_Over_Init(PRECHARGE_PROCESS *ptr)
{
	ptr->vdcrms = 0;     		//输入母线电压
	ptr->vdcrms_last = 0;     	//上次输入母线电压
	ptr->pre_time_count = 0; 	//预充计数器

	ptr->precharge_over_flag = 0;  //上电完成标志
	ptr->charge_enable = 1;
}

/*********************************************************
*功能：预充电判断
*输入：母线电压
*输出：预充电完成标志
**********************************************************/
void Precharge_Over_Judge(void)
{   
	if((Precharge_Data.charge_enable == 1) && (Precharge_Data.precharge_over_flag == 0))
	{
		Precharge_Data.vdcrms = ad_avrg.Vdc;

	    if(Precharge_Data.vdcrms > (Param_Cfg_Data.str.precharge_udc))  //母线电压  改成可配置量
		{	
			if((Precharge_Data.vdcrms - Precharge_Data.vdcrms_last) < (5.0f))
			{
				Precharge_Data.pre_time_count ++;
				if(Precharge_Data.pre_time_count >= 100)
				{
					Precharge_Data.pre_time_count = 0;
					Precharge_Data.precharge_over_flag = 1;
				}
			}
			else
			{
				Precharge_Data.pre_time_count = 0;

				Precharge_Data.vdcrms_last = Precharge_Data.vdcrms;
			}
		}
	}
}


#endif
/******************************END******************************/


