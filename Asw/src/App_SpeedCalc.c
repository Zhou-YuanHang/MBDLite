#ifndef APP_SPEEDCALC_C
#define APP_SPEEDCALC_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Speed_Calc_20ms,"ramfuncs");

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：转速计算数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Speed_Calc_Init(SPEED_CALC_T* speed_calc_handle)
{
    speed_calc_handle->Speed_20ms     = 0;
    speed_calc_handle->Speed_20ms_ABS = 0;
    speed_calc_handle->Speed_2ms      = 0;
    speed_calc_handle->Speed_2ms_ABS  = 0;
    speed_calc_handle->Speed_Table    = 0;

    speed_calc_handle->Rotate_Delt_Add_4ms = 0;
    speed_calc_handle->Rotate_Delt_Add_2ms = 0;

    speed_calc_handle->Count_4ms = 0;

    speed_calc_handle->u16_High_Spd_Zero_Trq_Flag = 0;

    speed_calc_handle->mInverse_Max_Speed = 1.0f / Param_Cfg_Data.str.max_speed;        //最高转速的倒数
}

/*********************************************************************
 * 功能描述：20ms转速计算
 * 输入参数：角度值
 * 输出参数：20ms转速
 ********************************************************************/
__RAM_FUNC void Speed_Calc_20ms(void)
// void Speed_Calc_20ms(void)
{
    float Mc_Speed_Old = 0;
    float Mc_Speed_New = 0;

    if (pwmprdchg.PwmStep == STEP_4)
    {
        speed_calc.Count_4ms           = 0;
        speed_calc.Rotate_Delt_Add_4ms = 0;
    }

    speed_calc.Count_4ms++;
    speed_calc.Rotate_Delt_Add_4ms += rotate_gvar.PosDelt;
    if (speed_calc.Count_4ms >= pwmprdchg.U16_Cont_4ms)
    {
        Mc_Speed_New                   = ((speed_calc.Rotate_Delt_Add_4ms * pwmprdchg.SpdCoffe_4ms) * pwmprdchg.Cont_Rate_4ms);
        speed_calc.Count_4ms           = 0;
        speed_calc.Rotate_Delt_Add_4ms = 0;

        Mc_Speed_Old          = speed_calc.Speed_20ms;
        speed_calc.Speed_20ms = (Mc_Speed_Old * (0.9f)) + (Mc_Speed_New * (0.1f));

        if ((speed_calc.Speed_20ms < (0.1f)) && (speed_calc.Speed_20ms > (-0.1f)))
        {
            speed_calc.Speed_20ms = 0;
        }
        // speed_calc.Speed_20ms = 500;
        speed_calc.Speed_20ms_ABS = ABS(speed_calc.Speed_20ms);
    }
}

/*********************************************************************
 * 功能描述：2ms转速计算
 * 输入参数：角度值
 * 输出参数：2ms转速
 ********************************************************************/
void Speed_Calc_2ms(void)
{
    Uint16 i            = 0;
    Uint16 j            = 0;
    Uint16 ArrayCnt     = 0;
    float  Mc_Speed_Old = 0;
    float  Mc_Speed_New = 0;

    ArrayCnt = rotate_gvar.PosDeltArrayCnt;

    if (ArrayCnt == 0)
    {
        ArrayCnt = 39;
    }
    else
    {
        ArrayCnt--;
    }

    for (i = 0; i < pwmprdchg.U16_Cont_2ms; i++)
    {
        if (i <= ArrayCnt)
        {
            j = ArrayCnt - i;
        }
        else
        {
            j = ArrayCnt + 40 - i;
        }
        speed_calc.Rotate_Delt_Add_2ms += rotate_gvar.PosDeltFilterArray[j];
    }

    Mc_Speed_New = ((speed_calc.Rotate_Delt_Add_2ms * pwmprdchg.SpdCoffe_2ms) * pwmprdchg.Cont_Rate_2ms);
    // Mc_Speed_New = (Mc_Speed_New * speed_calc.mInverse_Max_Speed);
    speed_calc.Rotate_Delt_Add_2ms = 0;

    Mc_Speed_Old             = speed_calc.Speed_2ms;
    speed_calc.Speed_2ms     = (Mc_Speed_Old * (0.9f)) + (Mc_Speed_New * (0.1f));
    speed_calc.Speed_2ms_ABS = ABS(speed_calc.Speed_2ms);
}

/*********************************************************************
 * 功能描述：零扭矩开关判断
 * 输入参数：20ms转速值
 * 输出参数：零扭矩开管标志
 ********************************************************************/
void Speed_Zero_Calc(void)
{
    if (speed_calc.Speed_20ms_ABS >= (Param_Cfg_Data.str.zero_torque_work_speed))        // 100rpm
    {
        speed_calc.u16_High_Spd_Zero_Trq_Flag = 1;
    }
    else if (speed_calc.Speed_20ms_ABS < (Param_Cfg_Data.str.zero_torque_nowork_speed))        // 80rpm
    {
        speed_calc.u16_High_Spd_Zero_Trq_Flag = 0;
    }
}

#endif /*APP_SPEEDCALC_C*/
