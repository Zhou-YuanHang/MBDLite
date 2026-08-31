#ifndef APP_ETHETA_C
#define APP_ETHETA_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(EncMode_Calc,"ramfuncs");

// 内部变量定义
//============================================


// 内部函数定义
//============================================


/*********************************************************************
 * 功能描述：角度学习初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void EncMode_Init(ETHETA_T* v)
{
    v->idn             = ((float)Param_Cfg_Data.str.base_cur * (SQRT2));
    v->CurrentOutput   = 0;
    v->CurOut          = 0;
    v->WaitTimer       = 0;
    v->EAngle          = 0;
    v->SysState        = 0;
    v->OverFlag        = 0;
    v->SendFlag        = 0;
    v->ZeroP           = 0;
    v->PosInput        = 0;
    v->TimCnt          = 0;
    v->PosDelt         = 0;        //辨识过程中速度
    v->EthetaErrFlag   = FALSE;
    v->PosDelt         = 0;
    v->ActFrq          = Param_Cfg_Data.str.pwm_freq_low;
    v->WaitTimeOut     = WAITTIME * v->ActFrq;
    v->EAngleAdder     = ((EANGLEADDER) / v->ActFrq);
    v->EAngleAdderFast = v->EAngleAdder;
    v->EAngleAdderSlow = ((0.3f) * v->EAngleAdderFast);
    v->CurAdder        = (((CURRENTADDER)*4800) / v->ActFrq);
    v->PosDeltAdd      = 0;
}

/*********************************************************************
 * 功能描述：角度学习数据清除
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void EncMode_Clr(ETHETA_T* v)
{
    v->CurrentOutput = 0;
    v->WaitTimer     = 0;
    v->EAngle        = 0;
    v->SysState      = 0;
    //    v->ZeroP = 0;
    v->PosInput      = 0;
    v->TimCnt        = 0;
    v->PosDelt       = 0;        //辨识过程中速度
    v->PosDeltAdd    = 0;
    v->EthetaErrFlag = FALSE;
    v->OverFlag      = 0;
    v->SendFlag      = 0;
}

/*********************************************************************
 * 功能描述：角度初始位置读取
 * 输入参数：旋变读取码值（原始值）
 * 输出参数：虚拟电角度（PU Q24） Id给定（PU Q24）  ZeroP（旋变零点偏移量）
 ********************************************************************/
__RAM_FUNC void EncMode_Calc(ETHETA_T* v)
// void EncMode_Calc(ETHETA_T *v)
{
    // static Uint16 Cnt = 0;
    /*state flow-------------------------------------------------*/
    switch (v->SysState)
    {
    case 0:        // Current adder-----拉零位置
        v->EAngle = 0;

        if (v->CurrentOutput >= GivenCurrent_Q24)        //达到电流给定值
        {
            v->CurrentOutput = GivenCurrent_Q24;
            v->TimCnt += 1;
            if (v->TimCnt >= 20000)
            {
                v->TimCnt   = 0;
                v->SysState = 1;
            }
        }
        else
        {
            v->CurrentOutput += v->CurAdder;        // Q24 电流范围  0  -  IQ24(0.28)
        }
        break;

    case 1:        // Angle adder----------------------------------------------------
        /*if((ABS(rotate_gvar.rotate_resolution.Rotate_Max_Pos - v->PosInput) < (rotate_gvar.rotate_resolution.Rotate_Max_Pos >> 4))\
        || (v->PosInput < (rotate_gvar.rotate_resolution.Rotate_Max_Pos >> 4)))
        {
            v->EAngleAdder = v->EAngleAdderSlow;
        }
        else
        {
            v->EAngleAdder = v->EAngleAdderFast;
        }

        v->EAngle += v->EAngleAdder;   //角度范围0-1
        if(v->EAngle > ONE_IQ24)  //角度大于1
        {
            v->EAngle -= ONE_IQ24;
        }

        //故障判断,防止初始位置辨识时编码器方向设置错误
        v->PosDeltAdd = v->PosDeltAdd + v->PosDelt;
        //Find the encoder zero point---------------------
        if(v->PosInput >= (rotate_gvar.rotate_resolution.Rotate_Max_Pos - 1))
        {
            Cnt ++;
        }

        if((Cnt >= 3) )
        {
            v->WaitTimer = 0;
            v->SysState = 2;
            v->TimCnt = 0;
            Cnt = 0;
            if(v->PosDeltAdd < 0)
            {
                v->EthetaErrFlag = TRUE;
                v->SysState = 0;
                v->PosDeltAdd = 0;
            }
        }*/
        v->SysState = 2;
        break;

    case 2:        // Hold zero--------------------------------------------------------
        /*v->PosDeltAdd = 0;
        v->TimCnt += 1;
        if(v->TimCnt >= 5000)
        {
            v->TimCnt = 0;
            v->SysState = 3;
        }*/
        v->SysState = 3;
        break;

    case 3:        // Hold zero--------------------------------------------------------
        /*if( v->EAngle > 13421772L) // 0.8 * ONE_IQ24
        {
            v->EAngleAdder = v->EAngleAdderSlow;
        }
        else
        {
            v->EAngleAdder = v->EAngleAdderFast;
        }
        v->EAngle += v->EAngleAdder;
        if(v->EAngle >= ONE_IQ24)
        {
            v->WaitTimer=0;
            v->SysState = 4;
        }*/
        v->SysState = 4;
        break;

    case 4:                   // calc eTheta-------------------------------------------------------
        v->EAngle = 0;        // hold point

        if (v->WaitTimer < v->WaitTimeOut)
        {
            v->WaitTimer++;
        }
        else
        {
            if (ABS(v->PosDelt) <= 2)
            {                                      //零点上的脉冲计数
                v->ZeroP     = v->PosInput;        // output
                v->SysState  = 5;
                v->WaitTimer = 0;
                v->OverFlag  = 1;
            }
        }
        break;

    case 5:                                     // quit mode------------------------------------------
        v->CurrentOutput -= v->CurAdder;        // Q24

        if (v->CurrentOutput <= 0)
        {
            v->CurrentOutput = 0;
            v->SysState      = 6;
        }
        break;

    case 6:
        break;

    default:
        break;
    }

    v->CurOut = (float)v->CurrentOutput * v->idn * DIV_ONE_IQ24;        //应该用整车励磁电流
}


#endif
