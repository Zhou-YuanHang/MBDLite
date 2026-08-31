#ifndef  APP_LDLQ_EST_C
#define  APP_LDLQ_EST_C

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
void LdLq_Est_Init(LDLQ_EST_STRUCT * v)
{
    v->Valpha = 0;    // Input: Stationary alfa-axis stator voltage
    v->Vbeta = 0;     // Input: Stationary beta-axis stator voltage
    v->Ialpha = 0;    // Input: Stationary alfa-axis stator current
    v->Ibeta = 0;         // Input: Stationary beta-axis stator current
    v->Id = 0;
    v->Iq = 0;

    v->Vd = 0;
    v->Vq = 0;
    v->Id_est = 0;
    v->Iq_est = 0;

    v->K_Ld_est = 0;
    v->K_Lq_est = 0;
    v->Id_est_raw = 0;
    v->Iq_est_raw = 0;
    v->Id_err = 0;
    v->Iq_err = 0;

    v->Ld_est = 0;
    v->Lq_est = 0;

    v->Theta = 0;
    v->we = 0;            // Output: running electrical speed of motor
    v->Id_pu = 0;
    v->Iq_pu = 0;
    v->Ialpha_pu = 0;
    v->Ibeta_pu = 0;
    v->Valpha_pu = 0;
    v->Vbeta_pu = 0;

    v->Ts = 1.0f/Pwm_freq;            // Ts = BASE_FREQ * T ,for lib

    v->we_min = (300.0f / Param_Cfg_Data.str.max_speed);

    v->CurrPuBase = (Param_Cfg_Data.str.Is_Max);
    v->VoltPuBase = ((float32)Param_Cfg_Data.str.base_udc / 1.73205080757f) ;

    v->ex.Ld = (0.0001f * Param_Cfg_Data.str.motor_lsd);
    v->ex.Lq = (0.0001f * Param_Cfg_Data.str.motor_ulsq);
    v->ex.Rs = (0.01f * Param_Cfg_Data.str.res_stator);
		
		v->K_Ld_est = 1/0.086f;
		v->K_Lq_est = 1/0.18f;

    //PLL_PID控制初始化
    pid_ld_est.Kp = (0.008f);
    pid_ld_est.Ki = v->Ts * 125;
    pid_ld_est.Kd = 0;
    pid_ld_est.Kc = 0;
    pid_ld_est.OutMax = (5);
    pid_ld_est.OutMin = (-0.4f);
    Pid_Ctrl_Init(&pid_ld_est);

    pid_lq_est.Kp = (0.002f);
    pid_lq_est.Ki = v->Ts * 125;
    pid_lq_est.Kd = 0;
    pid_lq_est.Kc = 0;
    pid_lq_est.OutMax = (5);
    pid_lq_est.OutMin = (-0.4f);
    Pid_Ctrl_Init(&pid_lq_est);
}

/*********************************************************************
 * 功能描述：磁链观测算法
 * 输入参数：相电压、相电流
 * 输出参数：角度值
 ********************************************************************/

uint16_t EstId=0;
uint16_t EstIq=0;
uint16_t FedBkId=0;
uint16_t FedBkIq=0;
void LdLq_Est_Calc(LDLQ_EST_STRUCT * v)
{
    float we = 0;
    //float we_raw = 0;
    float angle;
    float Sine,Cosine;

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
		FedBkId = (v->Id+100)*100;
		FedBkIq = (v->Iq+100)*100;
    v->Valpha_pu = (ipark.Alpha);
    v->Vbeta_pu = (ipark.Beta);
    v->Valpha =(v->Valpha_pu* v->VoltPuBase);
    v->Vbeta  =(v->Vbeta_pu * v->VoltPuBase);

    /*Park Trans*/ //实际值
    v->Vd =  (v->Valpha*Cosine) + (v->Vbeta*Sine);
    v->Vq =  (v->Vbeta*Cosine) - (v->Valpha*Sine);

    v->Id_est_raw = (v->Vd - (v->Id_est * v->ex.Rs) + (v->Iq_est * v->we / v->K_Lq_est)) * v->K_Ld_est;
    v->Iq_est_raw = (v->Vq - (v->Iq_est * v->ex.Rs) + (v->Id_est * v->we / v->K_Ld_est)) * v->K_Lq_est;

    v->Id_est = v->Id_est + v->Id_est_raw * v->Ts;
    v->Iq_est = v->Iq_est + v->Iq_est_raw * v->Ts;
		EstId = (v->Id_est+100)*100;
		EstIq = (v->Iq_est+100)*100;
//    v->Id_err = v->Id_est - v->Id;
//    v->Iq_err = v->Iq_est - v->Iq;

//    /*---------PLL----------- */

//    pid_ld_est.Ref = 0;
//    pid_ld_est.Fdb = v->Id_err * v->Vd;

//    //PLL的闭环PI调节
//    PID_CALC_Q20(pid_ld_est);

//    v->K_Ld_est = (pid_ld_est.Out + 1) / v->ex.Ld;
//    v->Ld_est = 1/v->K_Lq_est;

//    pid_lq_est.Ref = 0;
//    pid_lq_est.Fdb = v->Iq_est * v->Vq;

//    //PLL的闭环PI调节
//    PID_CALC_Q20(pid_lq_est);

//    v->K_Lq_est = (pid_lq_est.Out + 1) / v->ex.Lq;
//    v->Lq_est = 1/v->K_Lq_est;
}

#endif
//===========================================================================
// End of file.
//===========================================================================

