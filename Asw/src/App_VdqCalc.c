#ifndef    APP_VDQCALC_C
#define    APP_VDQCALC_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Vdq_Calc,"ramfuncs");

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：Vd、Vq计算数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Vdq_Calc_Init(VDQ_CALC_T *ptr)
{
    ptr->mVdWeak = 0;
    ptr->mVqWeak = 0;

	ptr->mVdq_k  = (0.0001); //电机标定

    ptr->mVdq    = 0;  //瞬时值
    ptr->mVdq1   = 0;  //滤波后的值
	ptr->UdFilt  = 0;   //
	ptr->UqFilt  = 0;

	LPF_RC_1st_Init(&LPF_WeakId ,Pwm_freq,100);
}

/*********************************************************************
 * 功能描述：Vd、Vq计算
 * 输入参数：vd、vq计算，并滤波
 * 输出参数：反馈用vd、vq，电压闭环vdq
 ********************************************************************/
__RAM_FUNC void Vdq_Calc(void)
//void Vdq_Calc(void)
{
	vdq_calc.mVdWeak = ipark.Ds;
	vdq_calc.mVqWeak = ipark.Qs;
	//VDQ_VOLT_CALC(vdq_calc);
	vdq_calc.mVdq   = sqrtf(vdq_calc.mVdWeak * vdq_calc.mVdWeak + vdq_calc.mVqWeak * vdq_calc.mVqWeak);

	FirstOrder_LPF_Calc(ipark.Ds,vdq_calc.UdFilt,(0.0005f));
	FirstOrder_LPF_Calc(ipark.Qs,vdq_calc.UqFilt,(0.0005f));

	voltloop.VMAP = vdq_calc.mVdq;
	FirstOrder_LPF_Calc(voltloop.VMAP,voltloop.VMAPFilt,(0.01f));

	weak_id.Uout = vdq_calc.mVdq;
	weak_id.Uout_lpf = LPF_RC_1st(&LPF_WeakId,weak_id.Uout);
}

#endif
