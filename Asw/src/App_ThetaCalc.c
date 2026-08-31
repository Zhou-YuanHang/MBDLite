#ifndef APP_THETACALC_C
#define APP_THETACALC_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Theta_Calc,"ramfuncs");
//#pragma CODE_SECTION(Current_Theta_Calc,"ramfuncs");
//#pragma CODE_SECTION(Voltage_Theta_Calc,"ramfuncs");

// 内部函数定义
//============================================
int16 theta_i16     = 0;
int16 Currtheta_i16 = 0;
int16 Voltheta_i16  = 0;
/*********************************************************************
 * 功能描述：角度计算数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Theta_Calc_Init(THETA_CALC_T* theta_handle)
{
    //可配置量
    theta_handle->mCm_Pos_Max       = (rotate_gvar.rotate_resolution.Rotate_Max_Pos);
    theta_handle->mCm_Pos_Max_count = (1.0f / (rotate_gvar.rotate_resolution.Rotate_Max_Pos));

    theta_handle->mCm_Pos_Start = 0;

    theta_handle->mCm_Max_Spd = (Param_Cfg_Data.str.max_speed);        //最大转速

    theta_handle->mTheta_Offset_Gain         = ((float)Param_Cfg_Data.str.theta_gain * 0.001f);        //角度补偿比例
    theta_handle->mTheta_Offset_Coffe        = 1;                                                      //角度延迟补偿系数
    theta_handle->mTheta_Offset_Coffe_total  = (((theta_handle->mTheta_Offset_Coffe) * (theta_handle->mTheta_Offset_Gain)) / (theta_handle->mCm_Max_Spd));
    theta_handle->mTheta_Offset              = 0;                                                       //补偿量
    theta_handle->mTheta_Offset_Max          = ((float)Param_Cfg_Data.str.theta_gain * 0.001f);         //角度补偿最大值
    theta_handle->mTheta_Offset_Min          = (-1.0f * Param_Cfg_Data.str.theta_gain * 0.001f);        //角度补偿最小值
    theta_handle->motor_rotate_np_gain       = ((float)(Param_Cfg_Data.str.motor_np) / Param_Cfg_Data.str.rotate_np);
    theta_handle->motor_rotate_np_gain_count = ((float)(Param_Cfg_Data.str.rotate_np) / Param_Cfg_Data.str.motor_np);

    //输入变量
    theta_handle->mCm_K     = 0;        // Ts
    theta_handle->mCm_Kr    = 0;        // id的滤波系数---Ts/Tr
    theta_handle->mCm_Kt    = 0;
    theta_handle->mIQs      = 0;
    theta_handle->mIDs      = 0;
    theta_handle->mCm_Speed = 0;

    theta_handle->mCm_Pos_Sum  = 0;
    theta_handle->mCm_Pos_Delt = 0;

    //输出变量
    theta_handle->mIMDs       = (Param_Cfg_Data.str.weak_id_min);
    theta_handle->mTheta_Ws   = 0;        //滑差产生的角度
    theta_handle->mTheta_Wr   = 0;        //转子轴产生的角度
    theta_handle->mTheta_Delt = 0;        //角度补偿输出角度
    theta_handle->mTheta      = 0;
    theta_handle->mTheta_Cur  = 0;
    theta_handle->mTheta_Vol  = 0;
    theta_handle->mWslip      = 0;        //滑差角频率
    theta_handle->theta_num   = 0;

    theta_handle->change_rpm = Param_Cfg_Data.str.change_rpm;        // pos_delt切换速度点

    theta_handle->pos_init = Param_Cfg_Data.str.pos_init;
}

/*********************************************************************
 * 功能描述：角度值计算
 * 输入参数：位置值
 * 输出参数：角度值
 ********************************************************************/
__RAM_FUNC void Theta_Calc(void)
// void Theta_Calc(void)
{
    float POSThate             = 0;
    float pos_compensate       = 0;
    float PerAngle             = 0;
    int16 motor_rotate_np_gain = 1;

    if (Param_Cfg_Data.str.sensor_speed == 1)
    {
        theta_calc.mTheta_Offset_Gain = ((float)Param_Cfg_Data.str.theta_gain * (-0.001f));        //角度补偿比例
        theta_calc.mCm_Pos_Delt       = rotate_gvar.PosDelt;                                       //读取位置增量
        theta_calc.mCm_Pos_Start      = rotate_gvar.PosStart;                                      //读取位置初始值

        theta_calc.mCm_Pos_Sum = theta_calc.mCm_Pos_Sum + theta_calc.mCm_Pos_Delt;
        if (theta_calc.mCm_Pos_Sum < 0)
        {
            theta_calc.mCm_Pos_Sum = theta_calc.mCm_Pos_Sum + theta_calc.mCm_Pos_Max;
        }
        else if (theta_calc.mCm_Pos_Sum >= theta_calc.mCm_Pos_Max)
        {
            theta_calc.mCm_Pos_Sum = theta_calc.mCm_Pos_Sum - theta_calc.mCm_Pos_Max;
        }

        //初始角度--------------------------------------------------------------------------------------

        theta_calc.pos_init = Param_Cfg_Data.str.pos_init;

        pos_compensate = (theta_calc.mTheta_Offset_Gain * speed_calc.Speed_20ms);

        POSThate = theta_calc.mCm_Pos_Sum + (theta_calc.mCm_Pos_Start - theta_calc.pos_init - pos_compensate);
        if (POSThate < 0)
        {
            POSThate = POSThate + theta_calc.mCm_Pos_Max;
        }
        else if (POSThate >= theta_calc.mCm_Pos_Max)
        {
            POSThate = POSThate - theta_calc.mCm_Pos_Max;
        }
    }

    if (work_cmd_core.Mode_Cmd == cAgeingMode)
    {
        PerAngle          = (pwmprdchg.PwmPrd * vvvf_ctrl.Freq_Cmd);
        theta_calc.mTheta = theta_calc.mTheta + PerAngle;
        //    	theta_calc.mTheta = vvvf_ctrl.Freq_Cmd * 0.001f;

        if (theta_calc.mTheta > 1)
        {
            theta_calc.mTheta -= 1;
        }
        else if (theta_calc.mTheta < 0)
        {
            theta_calc.mTheta += 1;
        }
    }
    else if (work_cmd_core.Mode_Cmd == cVvvfOpenMode)
    {
        PerAngle          = (pwmprdchg.PwmPrd * vvvf_ctrl.Freq_Cmd);
        theta_calc.mTheta = theta_calc.mTheta + PerAngle;

        if (theta_calc.mTheta > 1)
        {
            theta_calc.mTheta -= 1;
        }
        else if (theta_calc.mTheta < 0)
        {
            theta_calc.mTheta += 1;
        }
    }
    else
    {
        if (Param_Cfg_Data.str.sensor_speed == 1)
        {
            theta_calc.mTheta = ((POSThate * theta_calc.mCm_Pos_Max_count) * theta_calc.motor_rotate_np_gain);

            motor_rotate_np_gain = (int16)theta_calc.motor_rotate_np_gain;
            for (theta_calc.theta_num = 0; theta_calc.theta_num < motor_rotate_np_gain; theta_calc.theta_num++)
            {
                if (theta_calc.mTheta > 1)
                {
                    theta_calc.mTheta -= 1;
                }
                else if (theta_calc.mTheta < 0)
                {
                    theta_calc.mTheta += 1;
                }
            }
        }
        else
        {
            theta_calc.mTheta = (hfi_smo_switch.theta_r);
        }
    }

    if ((theta_calc.mTheta > 1) || (theta_calc.mTheta < 0))
    {
        theta_calc.mTheta = 0;
    }

    theta_i16 = (int16)(theta_calc.mTheta * 4096.0f);
}

/*********************************************************************
 * 功能描述：电流变换角度值计算
 * 输入参数：角度值
 * 输出参数：电流角度值
 ********************************************************************/
__RAM_FUNC void Current_Theta_Calc(void)
// void Current_Theta_Calc(void)
{
    if (work_cmd_core.Mode_Cmd == cParaRecogMode)        //同步机自学习模式
    {
        theta_calc.mTheta_Cur = etheta.EAngle;        //磁链位置角
        //角度限幅----------------------------------------
        if (theta_calc.mTheta_Cur > 1)
        {
            theta_calc.mTheta_Cur -= 1;
        }
        if (theta_calc.mTheta_Cur < 0)
        {
            theta_calc.mTheta_Cur += 1;
        }
    }
    else if (((work_cmd_core.Mode_Cmd == cAgeingMode) || (work_cmd_core.Mode_Cmd == cVvvfOpenMode)) || (Param_Cfg_Data.str.sensor_speed == 0))
    {
        theta_calc.mTheta_Cur = theta_calc.mTheta;
    }
    else
    {
        theta_calc.mTheta_Cur = theta_calc.mTheta;
    }
    Currtheta_i16 = (int16)(theta_calc.mTheta_Cur * 4096.0f);
}

/*********************************************************************
 * 功能描述：电压变换角度值计算
 * 输入参数：电流角度值
 * 输出参数：电压角度值
 ********************************************************************/
__RAM_FUNC void Voltage_Theta_Calc(void)
// void Voltage_Theta_Calc(void)
{
    if (work_cmd_core.Mode_Cmd == cParaRecogMode)
    {
        theta_calc.mTheta_Vol = etheta.EAngle;        //磁链位置角
    }
    else if (((work_cmd_core.Mode_Cmd == cAgeingMode) || (work_cmd_core.Mode_Cmd == cVvvfOpenMode)) || (Param_Cfg_Data.str.sensor_speed == 0))
    {
        theta_calc.mTheta_Vol = theta_calc.mTheta;
    }
    else
    {
        theta_calc.mTheta_Vol = theta_calc.mTheta + ((theta_calc.mTheta_Offset_Coffe * rotate_gvar.PosDelt * theta_calc.mCm_Pos_Max_count) * theta_calc.motor_rotate_np_gain);        //角度延迟补偿
    }

    //角度值限幅---------------------------------------
    if (theta_calc.mTheta_Vol > 1)
    {
        theta_calc.mTheta_Vol -= 1;
    }
    if (theta_calc.mTheta_Vol < 0)
    {
        theta_calc.mTheta_Vol += 1;
    }

    Voltheta_i16 = (int16)(theta_calc.mTheta_Vol * 4096.0f);
}

#endif /*_APP_THETACALC_C*/
