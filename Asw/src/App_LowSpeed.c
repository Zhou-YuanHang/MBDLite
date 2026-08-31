#ifndef APP_LOWSPEED_C
#define APP_LOWSPEED_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：堵转检测数据类型初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Low_Speed_Block_Protect_Init(LOW_SPEED_T* ptr)
{
    //可配置量
    ptr->mLow_Spd_Set     = (Param_Cfg_Data.str.speed_low_limit);        // SPEED_LOW_LIMIT ;  //设定的低速50rpm
    ptr->mDelay_Max       = Param_Cfg_Data.str.low_speed_delay;          //大于20s，认为是堵转
    ptr->mDelay_Fast_Max  = ptr->mDelay_Max / 10;
    ptr->mLs_Dep_Gain     = (0.0001f * Param_Cfg_Data.str.low_speed_gain);        // DEPOWER_GAIN        ;  //0.052
    ptr->mLs_T_Norm_Coffe = (0.001f * Param_Cfg_Data.str.low_speed_coeff);        // DEPOWER_ENTER_COFFE ;   //转矩额定系数 0.4
    ptr->mLs_I_Norm_Coffe = (0.001f * Param_Cfg_Data.str.low_speed_coeff);        // DEPOWER_ENTER_COFFE ;   //转矩额定系数 0.4
    ptr->mLs_Torqu_Max    = (Param_Cfg_Data.str.max_torque * 0.1);                //最大转矩2500Nm
    ptr->mLs_Is_Max       = Param_Cfg_Data.str.Is_Max;                            //最大电流限幅

    //输入变量
    ptr->mLs_Speed_In  = 0;
    ptr->mLs_Torqu_In  = 0;
    ptr->mLs_Is_In     = 0;
    ptr->mLs_MotorMode = 0;

    //输出变量
    ptr->mLs_Dep_T_Coeff = 1.0f;        //堵转输出降功率系数
    ptr->mLs_Dep_I_Coeff = 1.0f;        //堵转输出降功率系数
    ptr->mLs_Dep_Flag    = DEPOWER_NO_FLAG;
    ptr->mLs_Fast_Flag   = FALSE;

    //中间变量
    ptr->mDelay_count      = 0;        //保护计数器
    ptr->mDelay_Fast_count = 0;        //快速保护计数器
}

/*********************************************************************
 * 功能描述：计算堵转下的较小转矩
 * 输入参数：转速、斜坡后转矩
 * 输出参数：堵转后的较小转矩
 ********************************************************************/
__RAM_FUNC void Low_Speed_Block_Protect_Calc(LOW_SPEED_T* ptr)
// void Low_Speed_Block_Protect_Calc(LOW_SPEED_T *ptr)
{
    Uint16 Ls_Dep_Flag    = 0;
    Uint16 Ls_Fast_Flag   = 0;
    float  Ls_Dep_Coeff   = 1;
    float  Ls_Torqu_Limit = 0;
    float  Ls_Is_Limit    = 0;

    Ls_Dep_Flag = ptr->mLs_Dep_Flag;

    Ls_Torqu_Limit = ((ptr->mLs_Dep_T_Coeff * ptr->mLs_Torqu_Max) * ptr->mLs_T_Norm_Coffe);
    Ls_Is_Limit    = ((ptr->mLs_Dep_I_Coeff * ptr->mLs_Is_Max) * ptr->mLs_I_Norm_Coffe);

    if ((ABS(ptr->mLs_Speed_In) < ptr->mLow_Spd_Set) && ((ABS(ptr->mLs_Torqu_In) > Ls_Torqu_Limit) || (ABS(ptr->mLs_Is_In) > Ls_Is_Limit)))
    {
        ptr->mDelay_count++;
        ptr->mDelay_Fast_count++;
        if (ptr->mDelay_count > ptr->mDelay_Max)        //大于1.5s，认为是堵转
        {
            if ((Ls_Torqu_Limit > 0.001f) || (Ls_Is_Limit > 0.001f))
            {
                Ls_Dep_Flag = DEPOWER_FLAG;
            }
            else
            {
                ptr->mDelay_count--;
            }
        }

        if (ptr->mDelay_Fast_count > ptr->mDelay_Fast_Max)
        {
            Ls_Fast_Flag           = DEPOWER_FLAG;
            ptr->mDelay_Fast_count = ptr->mDelay_Fast_Max;
        }
    }
    else
    {
        if (CtrlCmd.TGFlag == 0)        //松油门则退出堵转
        {
#if 0        //此限扭方式不适合电动三轮车，故屏蔽
            if(ptr->mDelay_count>0)
            {
                ptr->mDelay_count--;
            }
            else
            {
                Ls_Dep_Flag = DEPOWER_NO_FLAG;
            }

            if(ptr->mDelay_Fast_count>0)
            {
                ptr->mDelay_Fast_count--;
            }
            else
            {
                Ls_Fast_Flag = DEPOWER_NO_FLAG;
            }
#else
            if (Ls_Dep_Flag == DEPOWER_FLAG)
            {
                CtrlCmd.Torque_Cmd                   = 0;
                work_cmd_analog.Torque_Cmd           = 0;
                work_cmd_source.Torque_Cmd           = 0;        // 1
                work_cmd.Torque_Cmd                  = 0;
                work_cmd_task.Torque_Cmd             = 0;
                torque_ctrl.f32_Torque_Cmd_Limit     = 0;
                torque_ctrl.f32_Torque_Cmd_SpeedLoop = 0;
                torque_ctrl.f32_Torque_Cmd_Filter    = 0;
            }

            ptr->mDelay_count = 0;
            Ls_Dep_Flag       = DEPOWER_NO_FLAG;

            ptr->mDelay_Fast_count = 0;
            Ls_Fast_Flag           = DEPOWER_NO_FLAG;
#endif
        }
    }

    if (Ls_Dep_Flag == DEPOWER_FLAG)
    {
        //*******堵转限功率下的降功率系数
        Ls_Dep_Coeff = 1.0f - ptr->mLs_Dep_Gain * (ptr->mDelay_count - ptr->mDelay_Max);        //大于35s则扭矩降为0

        if (Ls_Dep_Coeff < (0.001f))
        {
            Ls_Dep_Coeff = 0;
        }
        else if (Ls_Dep_Coeff > 1.0f)
        {
            Ls_Dep_Coeff = 1.0f;
        }
    }
    else
    {
        Ls_Dep_Coeff = 1.0f;
    }

    ptr->mLs_Dep_T_Coeff = Ls_Dep_Coeff;
    ptr->mLs_Dep_Flag    = Ls_Dep_Flag;
    ptr->mLs_Fast_Flag   = Ls_Fast_Flag;
}

/*********************************************************************
 * 功能描述：堵转计算
 * 输入参数：转速、斜坡后转矩
 * 输出参数：堵转后的较小转矩
 ********************************************************************/
void Low_Speed_Calc(void)
{
    low_speed.mLs_Speed_In = speed_calc.Speed_20ms;
    low_speed.mLs_Torqu_In = torque_ctrl.f32_Torque_Cmd_Filter;
    low_speed.mLs_Is_In    = sqrtf(pid_id.Ref * pid_id.Ref + pid_iq.Ref * pid_iq.Ref);

    if ((0 == hill_hold.Hill_Hold_D_Flag) && (0 == hill_hold.Hill_Hold_R_Flag))        //避免和防溜坡冲突
    {
        Low_Speed_Block_Protect_Calc(&low_speed);
    }
}


#endif
