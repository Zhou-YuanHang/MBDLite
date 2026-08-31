#ifndef	APP_PARK_C
#define	APP_PARK_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Current_Park_Calc,"ramfuncs");

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：2s/2r变换初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Park_Init(PARK *park_handle)
{
	park_handle->Alpha = 0 ;
	park_handle->Beta  = 0 ;
	park_handle->Angle = 0 ;
	park_handle->Ds    = 0 ;
	park_handle->Qs    = 0 ;
    park_handle->Ds_Filter    = 0 ;
    park_handle->Qs_Filter    = 0 ;

    LPF_RC_1st_Init(&LPF_ID ,Pwm_freq,100);
    LPF_RC_1st_Init(&LPF_IQ ,Pwm_freq,100);

}

/*********************************************************************
 * 功能描述：电流2s/2r变换
 * 输入参数：i_alpha，i_beta
 * 输出参数：id，iq
 ********************************************************************/
__RAM_FUNC void Current_Park_Calc(void)
//void Current_Park_Calc(void)
{
	park.Alpha = clark.alpha;
	park.Beta  = clark.beta;

	park.Angle = theta_calc.mTheta_Cur;

	PARK_CALC(park);

	if(Param_Cfg_Data.str.sensor_speed == 0)
	{
        /*低通*/
        park.Ds_Filter = LPF_RC_1st(&LPF_ID,park.Ds);
        park.Qs_Filter = LPF_RC_1st(&LPF_IQ,park.Qs);

	}
	else
	{
	    park.Ds_Filter = park.Ds;
	    park.Qs_Filter = park.Qs;
	}
}


#endif
