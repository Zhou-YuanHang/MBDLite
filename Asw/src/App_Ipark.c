#ifndef	APP_IPARK_C
#define	APP_IPARK_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Voltage_iPark_Calc,"ramfuncs");

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：2r/2s变换初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Ipark_Init(IPARK *ipark_handle)
{
	ipark_handle->Alpha = 0 ;
	ipark_handle->Beta  = 0 ;
	ipark_handle->Angle = 0 ;
	ipark_handle->Ds    = 0 ;
	ipark_handle->Qs    = 0 ;
}

/*********************************************************************
 * 功能描述：电压2r/2s变换计算
 * 输入参数：vd，vq
 * 输出参数：v_alpha，v_beta
 ********************************************************************/
__RAM_FUNC void Voltage_iPark_Calc(void)
//void Voltage_iPark_Calc(void)
{

	if(Param_Cfg_Data.str.sensor_speed == 0)
	{
		ipark.Ds = Vdq_limit.Ud_Out + sensorless_hfi.InjectUd;
		ipark.Qs = Vdq_limit.Uq_Out ;
	}
	else
	{
		ipark.Ds = Vdq_limit.Ud_Out + Fault_LossPhase.InjectUd;
    ipark.Qs = Vdq_limit.Uq_Out;
	}


	ipark.Angle = theta_calc.mTheta_Vol;

	IPARK_CALC(ipark);
}


#endif
