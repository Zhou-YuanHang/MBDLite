#ifndef	APP_CURRENTREGEN_C
#define	APP_CURRENTREGEN_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Current_Regen_Calc,"ramfuncs");
//#pragma CODE_SECTION(Current_Regen_Judge,"ramfuncs");

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：电流重构初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Current_Regen_Init(CURRENT_REGEN *v)
{
    v->pwm1_old = 0;
    v->pwm2_old = 0;
    v->pwm3_old = 0;
    v->IgnoreShunt =  use_all;
    v->Vlimit = (0.9f);   //4us 采样宽度
}

/*******************************************************************************
* Function Name  : 电流重构
* Description        :
* Input                  :
* Output               :
* Return                :
*******************************************************************************/
__RAM_FUNC  void Current_Regen_Calc(CURRENT_REGEN *v)
//void Current_Regen_Calc(CURRENT_REGEN *v)
{
    float Ia ;
    float Ib ;
    float Ic ;

    Ia = v->Iu;
    Ib = v->Iv;
    Ic = v->Iw;

    // select valid shunts and ignore one when needed
    switch(v->IgnoreShunt)
    {
    case ignore_a:
        Ia = -Ib - Ic;  // repair a based on b and c
        break;

    case ignore_b:
        Ib = -Ia - Ic;  // repair b based on a and c
        break;

    case ignore_c:
        Ic = -Ia - Ib;  // repair c based on a and b
        break;
    default:break;
    }

    v->Iu = Ia;
    v->Iv = Ib;
    v->Iw = Ic;
}
/*******************************************************************************
* Function Name  : 电流重构判断
* Description        :   根据PWM占空比判断，忽略占空比大的那相，采用其他两相电流做重构
* Input                   :
* Output                :
* Return                :
*******************************************************************************/
__RAM_FUNC void Current_Regen_Judge(CURRENT_REGEN *v)
//void Current_Regen_Judge(CURRENT_REGEN *v)
{
    v->pwm1  = svpwm.Ta;
    v->pwm2  = svpwm.Tb;
    v->pwm3  = svpwm.Tc;

//    // get ignore current
////    if(((v->pwm1 + v->pwm1_old) * 0.5f) > v->Vlimit)
////    {
////        v->IgnoreShunt =  ignore_a;
////    }
//    if(((v->pwm2 + v->pwm2_old) * 0.5f) > v->Vlimit)
//    {
//        v->IgnoreShunt =  ignore_b;
//    }
//    else if(((v->pwm3 + v->pwm3_old) * 0.5f) > v->Vlimit)
//    {
//        v->IgnoreShunt =  ignore_c;
//    }
//    else
//    {
//      //  v->IgnoreShunt =  use_all;
//			v->IgnoreShunt =  ignore_a;
//    }
    //v->IgnoreShunt = ignore_a;
    v->IgnoreShunt = ignore_c;
		
		
		
		    // get ignore current
//    if(((v->pwm1 + v->pwm1_old) * 0.5f) > v->Vlimit)
//    {
//        v->IgnoreShunt =  ignore_a;
//    }
//    if(((v->pwm2 + v->pwm2_old) * 0.5f) > v->Vlimit)
//    {
//        v->IgnoreShunt =  ignore_b;
//    }
//    else if(((v->pwm3 + v->pwm3_old) * 0.5f) > v->Vlimit)
//    {
//        v->IgnoreShunt =  ignore_c;
//    }
//    else
//    {
//      v->IgnoreShunt =  use_all;
//    }

    v->pwm1_old = v->pwm1;
    v->pwm2_old = v->pwm2;
    v->pwm3_old = v->pwm3;

}

#endif

