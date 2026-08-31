#ifndef    APP_VDQLIMIT_C
#define    APP_VDQLIMIT_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Vdq_Limit_Calc,"ramfuncs");

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：vd、vq限制数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Vdq_Limit_Init(VDQ_LIMIT_T *ptr)
{
    //输入变量
    ptr->Ud_In      = 0;
    ptr->Uq_In      = 0;
    ptr->Udq        = 0;
    ptr->Us_Max     = (1.0);
    ptr->Us_Limit_Coeff     = 0;
    
    //输出变量
    ptr->Ud_Out      = 0;
    ptr->Uq_Out      = 0;
}

/*********************************************************************
 * 功能描述：vd、vq幅度限制
 * 输入参数：pid_id.Out，pid_iq.Out，decouple.mUd，decouple.mUq
 * 输出参数：Vdq_limit.Ud_In，Vdq_limit.Uq_In
 ********************************************************************/
__RAM_FUNC void Vdq_Limit_Calc(void)
//void Vdq_Limit_Calc(void)
{
	/****************************************************
	*电压限幅
	*****************************************************/
	Vdq_limit.Ud_In = pid_id.Out + decouple.mUd ;
	Vdq_limit.Uq_In = pid_iq.Out + decouple.mUq ;

//		Vdq_limit.Ud_In = 0 ;
//	Vdq_limit.Uq_In = 0;

	
	//计算dq轴分量
	Vdq_limit.Udq = sqrtf((Vdq_limit.Ud_In*Vdq_limit.Ud_In) + (Vdq_limit.Uq_In*Vdq_limit.Uq_In));
	if(Vdq_limit.Udq > Vdq_limit.Us_Max)
	{
		Vdq_limit.Us_Limit_Coeff = (Vdq_limit.Us_Max / Vdq_limit.Udq);
	}
	else
	{
		Vdq_limit.Us_Limit_Coeff = 1;
	}
	Vdq_limit.Ud_Out = (Vdq_limit.Ud_In * Vdq_limit.Us_Limit_Coeff);
	Vdq_limit.Uq_Out = (Vdq_limit.Uq_In * Vdq_limit.Us_Limit_Coeff);
}

#endif
