#ifndef  APP_SENSORLESS_FLUX_OBSERVE_C
#define  APP_SENSORLESS_FLUX_OBSERVE_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================


/*********************************************************************
 * 功能描述：滑膜计算数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Sensorless_Flux_Init(SENSORLESS_FLUX_STRUCT * sensorless_flux_handle)
{
    sensorless_flux_handle->Valpha = 0;    // Input: Stationary alfa-axis stator voltage
    sensorless_flux_handle->Vbeta = 0;     // Input: Stationary beta-axis stator voltage
    sensorless_flux_handle->Ialpha = 0;    // Input: Stationary alfa-axis stator current
    sensorless_flux_handle->Ibeta = 0;         // Input: Stationary beta-axis stator current
    sensorless_flux_handle->Id = 0;
    sensorless_flux_handle->Iq = 0;
    sensorless_flux_handle->Phi_D = 0;
    sensorless_flux_handle->Phi_Q = 0;
    sensorless_flux_handle->Phi_Alfa = 0;
    sensorless_flux_handle->Phi_Beta = 0;
    sensorless_flux_handle->Phi_Alfa_Est = 0;
    sensorless_flux_handle->Phi_Beta_Est = 0;
    sensorless_flux_handle->Zalpha = 0;        // Variable: Stationary alfa-axis back EMF
    sensorless_flux_handle->Zbeta = 0;             // Variable: Stationary beta-axis back EMF

    sensorless_flux_handle->Sin_Val = 0;
    sensorless_flux_handle->Cos_Val = 0;

    sensorless_flux_handle->Theta_Raw = 0;
    sensorless_flux_handle->Theta = 0;
    sensorless_flux_handle->Theta_Est = 0;
    sensorless_flux_handle->PLL_Theta = 0;
    sensorless_flux_handle->Theta_Sub = 0;

    sensorless_flux_handle->Ts = 1.0f/Pwm_freq;            // Ts = BASE_FREQ * T ,for lib
    sensorless_flux_handle->we = 0;            // Output: running electrical speed of motor
    sensorless_flux_handle->we2 = 0;
    sensorless_flux_handle->we_min = (300.0 / Param_Cfg_Data.str.max_speed);
    sensorless_flux_handle->theta_integral = 0;
    sensorless_flux_handle->Id_pu = 0;
    sensorless_flux_handle->Iq_pu = 0;
    sensorless_flux_handle->Ialpha_pu = 0;
    sensorless_flux_handle->Ibeta_pu = 0;
    sensorless_flux_handle->Valpha_pu = 0;
    sensorless_flux_handle->Vbeta_pu = 0;
    sensorless_flux_handle->CurrPuBase = (Param_Cfg_Data.str.Is_Max);
    sensorless_flux_handle->VoltPuBase = ((float32)Param_Cfg_Data.str.base_udc / 1.73205080757f) ;

    sensorless_flux_handle->theta_estPU = 0;

    sensorless_flux_handle->WePuBase = ((float32)Param_Cfg_Data.str.max_speed * 3.141592653f * Param_Cfg_Data.str.motor_np / 30);

    sensorless_flux_handle->lpf_M =  (0.75f);
    sensorless_flux_handle->KOb = (1000);

    sensorless_flux_handle->ex.Ld = (0.0001f * Param_Cfg_Data.str.motor_lsd);
    sensorless_flux_handle->ex.Lq = (0.0001f * Param_Cfg_Data.str.motor_ulsq);
    sensorless_flux_handle->ex.Rs = (0.01f * Param_Cfg_Data.str.res_stator);

    vLPF_init(&FOFwe ,Pwm_freq,sensorless_flux_handle->lpf_M);

    //PLL_PID控制初始化
    pid_pll.Kp = 0.001f * Param_Cfg_Data.str.smo_pll_kp;
    pid_pll.Ki = sensorless_flux_handle->Ts * Param_Cfg_Data.str.smo_pll_ki;
    pid_pll.Kd = 0;
    pid_pll.Kc = 0;
    pid_pll.OutMax = sensorless_flux_handle->WePuBase;
    pid_pll.OutMin = -(pid_pll.OutMax);
    Pid_Ctrl_Init(&pid_pll);
}

/*********************************************************************
 * 功能描述：磁链观测算法
 * 输入参数：相电压、相电流
 * 输出参数：角度值
 ********************************************************************/
void Sensorless_Flux_Calc(SENSORLESS_FLUX_STRUCT * v)
{
    float32 we = 0;
    float32 we_raw = 0;
    float32 angle;
    float32 Sine,Cosine;

    we = (v->we >= 0) ? (v->we) : (-v->we);
    if(we < v->we_min)
    {
        we = v->we_min;
    }

    /*Calc Ialpha & Ibeta*/
    angle  = v->Theta;
    Sine   = _IQsinPU(angle);
    Cosine = _IQcosPU(angle);

    v->Ialpha_pu = (park.Alpha);
    v->Ibeta_pu = (park.Beta);

    v->Ialpha =(v->Ialpha_pu);
    v->Ibeta  =(v->Ibeta_pu);

    /*Park Trans*/ //实际值
    v->Id =  (v->Ialpha*Cosine) + (v->Ibeta*Sine);
    v->Iq =  (v->Ibeta*Cosine) - (v->Ialpha*Sine);

    v->Phi_D = (v->Id*v->ex.Ld);
    v->Phi_Q = (v->Iq*v->ex.Lq);

    v->Phi_Alfa = (v->Phi_D*Cosine) - (v->Phi_Q*Sine);
    v->Phi_Beta = (v->Phi_D*Sine)   + (v->Phi_Q*Cosine);

    v->Valpha_pu = (ipark.Alpha);
    v->Vbeta_pu = (ipark.Beta);
    v->Valpha =(v->Valpha_pu*v->VoltPuBase);
    v->Vbeta  =(v->Vbeta_pu * v->VoltPuBase);


    v->Zalpha = v->Valpha - (v->Ialpha*v->ex.Rs) - ((v->Phi_Alfa_Est - v->Phi_Alfa)*v->KOb);
    v->Zbeta  = v->Vbeta  - (v->Ibeta*v->ex.Rs) - ((v->Phi_Beta_Est - v->Phi_Beta)*v->KOb);

    v->Phi_Alfa_Est = v->Phi_Alfa_Est + v->Zalpha;
    v->Phi_Beta_Est = v->Phi_Beta_Est + v->Zbeta;

    v->Sin_Val = (v->Phi_D*v->Phi_Beta_Est) - (v->Phi_Q*v->Phi_Alfa_Est);
    v->Cos_Val = (v->Phi_D*v->Phi_Alfa_Est) + (v->Phi_Q*v->Phi_Beta_Est);

    if(ABS(v->Cos_Val) < (0.000001f))
    {
        v->Theta_Raw = 0;
        v->Theta_Est = 0;
    }
    else
    {
        v->Theta_Raw = _IQatan2(v->Sin_Val,v->Cos_Val);
        v->Theta_Raw = RadSignedPI(v->Theta_Raw);
        if(v->Cos_Val > 0)
        {
            v->Theta_Est = v->Theta_Raw;
        }
        else
        {
            if(v->Sin_Val >= 0)
            {
                v->Theta_Est = v->Theta_Raw + PI2;
            }
            else
            {
                v->Theta_Est = v->Theta_Raw - PI2;
            }
        }
        v->Theta_Est = RadSignedPI(v->Theta_Est);
    }

    /*---------PLL----------- */
    float pll_theta;

    v->Theta_Sub = v->PLL_Theta - v->Theta_Est;
    v->Theta_Sub = RadSignedPI(v->Theta_Sub);

    pid_pll.Ref = 0;
    pid_pll.Fdb = v->Theta_Sub;
    pid_pll.Ki = v->Ts * Param_Cfg_Data.str.smo_pll_ki;

    //PLL的闭环PI调节
    PID_CALC_Q20(pid_pll);
    we_raw = pid_pll.Out;

    v->theta_integral += ((we_raw*v->Ts));
    v->theta_integral = RadSignedPI(v->theta_integral);   //limit in [-pi,pi]

    v->PLL_Theta = v->theta_integral;
    v->PLL_Theta = RadSignedPI(v->PLL_Theta);   //limit in [-pi,pi]

    pll_theta = RadSigned2PI(v->PLL_Theta);            //limit in [0,2pi]

    v->theta_estPU = RadSignedPU((pll_theta/PI2) - (Uint16)(pll_theta/PI2));  //标幺[0,2pi]至对应[0,1];

    v->we2 = vLPF_calc(&FOFwe,(we_raw/v->WePuBase), we);

    v->Theta = v->theta_estPU;
    v->we = v->we2;
}

#endif
//===========================================================================
// End of file.
//===========================================================================

