#ifndef	 APP_CLARK_C
#define	 APP_CLARK_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Current_Clarke_Calc,"ramfuncs");

// 内部函数定义
//============================================
int16 IAlpha_i16 = 0;  //观测用
int16 IBate_i16 = 0;   //观测用

/*********************************************************
*功能：3s/2s变换初始化
*输入：None
*输出：None
**********************************************************/
void Clarke_Init(CLARKE *clark_handle)
{
	clark_handle->U_Ia    = 0 ; //输入
	clark_handle->U_Ib    = 0 ;
	clark_handle->U_Ic    = 0 ;

	clark_handle->alpha = 0 ;
	clark_handle->beta  = 0 ;
}

/*********************************************************
*功能：电流3s/2s变换计算
*输入：ia,ib,ic
*输出：i_alpha,i_beta
**********************************************************/
__RAM_FUNC void Current_Clarke_Calc(void)
//void Current_Clarke_Calc(void)
{
	/*****************************************************
	*功能：CLARK 输入变量赋值
	*****************************************************/
	if(Param_Cfg_Data.str.nor_isample == NEGATIVE)    //电流采样需要取反
	{
		if(Param_Cfg_Data.str.sample_mode==AB_SAMPLE) //AB
		{
			clark.U_Ia = -ad_obj.Ia.Value;
			clark.U_Ib = -ad_obj.Ib.Value;
			clark.U_Ic = -(clark.U_Ia + clark.U_Ib);
		}
		else if(Param_Cfg_Data.str.sample_mode==AC_SAMPLE)
		{
			clark.U_Ia = -ad_obj.Ia.Value;
			clark.U_Ic = -ad_obj.Ic.Value;
			clark.U_Ib = -(clark.U_Ia + clark.U_Ic);
		}
		else if(Param_Cfg_Data.str.sample_mode==BC_SAMPLE)
		{
			clark.U_Ib = -ad_obj.Ib.Value;
			clark.U_Ic = -ad_obj.Ic.Value;
			clark.U_Ia = -(clark.U_Ib + clark.U_Ic);
		}
		else if(Param_Cfg_Data.str.sample_mode==ABC_SAMPLE)
		{
		    clark.U_Ia = -ad_obj.Ia.Value;
		    clark.U_Ib = -ad_obj.Ib.Value;
		    clark.U_Ic = -ad_obj.Ic.Value;
		}
	}
	else
	{
		if(Param_Cfg_Data.str.sample_mode==AB_SAMPLE) //AB
		{
			clark.U_Ia = ad_obj.Ia.Value;
			clark.U_Ib = ad_obj.Ib.Value;
			clark.U_Ic = -(clark.U_Ia + clark.U_Ib);
		}
		else if(Param_Cfg_Data.str.sample_mode==AC_SAMPLE)
		{
			clark.U_Ia = ad_obj.Ia.Value;
			clark.U_Ic = ad_obj.Ic.Value;
			clark.U_Ib = -(clark.U_Ia + clark.U_Ic);
		}
		else if(Param_Cfg_Data.str.sample_mode==BC_SAMPLE)
		{
			clark.U_Ib = ad_obj.Ib.Value;
			clark.U_Ic = ad_obj.Ic.Value;
			clark.U_Ia = -(clark.U_Ib + clark.U_Ic);
		}
        else if(Param_Cfg_Data.str.sample_mode==ABC_SAMPLE)
        {
            clark.U_Ia = ad_obj.Ia.Value;
            clark.U_Ib = ad_obj.Ib.Value;
            clark.U_Ic = ad_obj.Ic.Value;
        }
	}

	/****************************************************
	*CLARK 变换
	*****************************************************/
	if(Param_Cfg_Data.str.sample_mode==ABC_SAMPLE)
	{
	    CLARKE_CALC_ABC(clark);
	}
	else
	{
	    CLARKE_CALC_AB(clark);
	}

	IAlpha_i16 = (int16)(clark.alpha * 100.0f) ;
	IBate_i16 = (int16)(clark.beta * 100.0f) ;

}


#endif
