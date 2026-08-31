#ifndef	APP_VOLTCALC_C
#define	APP_VOLTCALC_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Volt_Calc,"ramfuncs");

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：电压重构数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Volt_Calc_Init(VOLT *ptr)
{
	ptr->OutOfPhase = 1;
	ptr->Udc = 0;
	ptr->MfuncV1 = 0;
	ptr->MfuncV2 = 0;
	ptr->MfuncV3 = 0;
	ptr->VphaseA = 0;
	ptr->VphaseB = 0;
	ptr->VphaseC = 0;
	ptr->VAlpha = 0;
	ptr->VBeta = 0;
}

/*********************************************************************
 * 功能描述：电压重构数据计算
 * 输入参数：SVPWM周期
 * 输出参数：重构电压值
 ********************************************************************/
__RAM_FUNC void Volt_Calc(void)
//void Volt_Calc(void)
{
	volt.Udc = (1.732f);//标幺值
	volt.MfuncV1 = svpwm.Ta;
	volt.MfuncV2 = svpwm.Tb;
	volt.MfuncV3 = svpwm.Tc;

	VOLT_CALC(volt);
}

#endif
