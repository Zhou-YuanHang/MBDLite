#ifndef	APP_DCCURRENT_C
#define	APP_DCCURRENT_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(DcCurrent_con_set,"ramfuncs");
//#pragma CODE_SECTION(DcCurrent_Calc,"ramfuncs");

// 内部函数定义
//============================================
//用于参数随机数
const Uint16 RandCur[]={1,7,5,2,4,5,8,6,3,5,1,10,7,5,0,2,4,5,8,6,3,8,6,3,5,1,10,7,5,2,10,7,5,0,2,4,5,8,6,3,8};

/*********************************************************************
 * 功能描述：母线电流计算初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void DcCurrent_Init(DCCURRENT * dccurrent_handle)
{
	dccurrent_handle->BMSCur = (1000.0f) * Param_Cfg_Data.str.power_max /  Param_Cfg_Data.str.base_udc; //最大功率/额定电压
	dccurrent_handle->Ialpha = 0;//直轴电流
	dccurrent_handle->Ibeta = 0;//交轴电流
	dccurrent_handle->Ualpha = 0;//直轴电压
	dccurrent_handle->Ubeta = 0;//交轴电压
	dccurrent_handle->DrvCoeff = 1.0f;//电动调节系数
	dccurrent_handle->GenCoeff = 1.0f;//发电调节系数
	dccurrent_handle->CurOut = 0; //输出直流母线电流
}

/*********************************************************************
 * 功能描述：母线电流计算模块
 * 输入参数：电流、电压、BMS母线电流
 * 输出参数：母线电流
 ********************************************************************/
void DcCurrent_Calc(void)
{
	static float UalphaOld = 0;	//电压超前电流一个周期
	static float UbetaOld = 0;
	static Uint16 i = 0;            //用于产生随机数

	float CurBuf = 0;
	float rand_buf = 0;

	i = i + 1;
	if(i >= 40)
	{
		i = 0;
	}
	rand_buf = (5.0f) + (0.5f) * RandCur[i];//5~10

	//--------------------------计算

	CurBuf = ((0.866f) * ((UalphaOld * dccurrent.Ialpha) + (UbetaOld * dccurrent.Ibeta)));
	
	//--------------------------电动发电判断，并且限幅处理
	if(CurBuf >= 0)
	{
		CurBuf = (CurBuf * dccurrent.DrvCoeff); //电动,控制器效率约
		CurBuf = CurBuf;
		UP16LIMIT(CurBuf ,(dccurrent.BMSCur - rand_buf),0);
	}
	else
	{
		CurBuf = (CurBuf * dccurrent.GenCoeff);	//发电
		CurBuf = CurBuf;
		UP16LIMIT(CurBuf ,0,-(dccurrent.BMSCur + rand_buf));
	}

	//--------------------------电压赋值
	UalphaOld = dccurrent.Ualpha;
	UbetaOld = 	dccurrent.Ubeta;

	//--------------------------输出赋值
	FirstOrder_LPF_Calc(CurBuf, dccurrent.CurOut, (0.01f));
}

/*********************************************************************
 * 功能描述：母线电流变量赋值
 * 输入参数：Ialpha，Ibeta，Ualpha，Ubeta
 * 输出参数：None
 ********************************************************************/
void DcCurrent_con_set(void)
{	
	if(work_state.u16_Work_State_Before == WORKING)
	{
		dccurrent.BMSCur = 0;//J1939_Data.BMSCur;
		dccurrent.Ialpha = park.Alpha;
		dccurrent.Ibeta  = park.Beta;
		dccurrent.Ualpha = volt.VAlpha;
		dccurrent.Ubeta  = volt.VBeta;
	}
	else
	{
		dccurrent.Ialpha = 0;
		dccurrent.Ibeta  = 0;
		dccurrent.Ualpha = 0;
		dccurrent.Ubeta  = 0;
	}
}

#endif

