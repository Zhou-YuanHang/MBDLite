#ifndef  APP_SENSORLESS_SMO_C
#define  APP_SENSORLESS_SMO_C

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
void Sensorless_Smo_Init(SENSORLESS_SMO_STRUCT * sensorless_smo_handle)
{
    // float Fsmopos = 0;
    // float Gsmopos = 0;

    sensorless_smo_handle->Valpha = 0;    // Input: Stationary alfa-axis stator voltage
    sensorless_smo_handle->Ialpha = 0;    // Input: Stationary alfa-axis stator current
    sensorless_smo_handle->Vbeta = 0;     // Input: Stationary beta-axis stator voltage
    sensorless_smo_handle->Ibeta = 0;         // Input: Stationary beta-axis stator current
    sensorless_smo_handle->EstEalphaRaw = 0;   //Variable: Stationary alfa-axis back EMF raw before LPF
    sensorless_smo_handle->EstEbetaRaw = 0;    //Variable: Stationary beta-axis back EMF raw before LPF
    sensorless_smo_handle->EstEalpha = 0;     // Variable: Stationary alfa-axis back EMF
    sensorless_smo_handle->EstEbeta = 0;          // Variable: Stationary beta-axis back EMF
    sensorless_smo_handle->EstIalpha = 0;     // Variable: Estimated stationary alfa-axis stator current
    sensorless_smo_handle->EstIbeta = 0;      // Variable: Estimated stationary beta-axis stator current
    sensorless_smo_handle->Zalpha = 0;        // Variable: Stationary alfa-axis back EMF
    sensorless_smo_handle->Zbeta = 0;             // Variable: Stationary beta-axis back EMF
    sensorless_smo_handle->Kslide = (180);            // Parameter: Sliding control gain
    sensorless_smo_handle->Ksat = (0.1f);              // Parameter: Satlins Function gain  在某区间为kx，超过后为 固定
    sensorless_smo_handle->invKsat = ((1.0f) / sensorless_smo_handle->Ksat);           // 1/Ksat
    sensorless_smo_handle->KsmoFreq = 0;  // smo filter frequency
    sensorless_smo_handle->lpf_M = (0.75f);
    sensorless_smo_handle->smoShift = _IQ20atan(sensorless_smo_handle->lpf_M);    // phase shift due to smo filter
    sensorless_smo_handle->Ts = 1.0f/Pwm_freq;            // Ts = BASE_FREQ * T ,for lib
    sensorless_smo_handle->we = 0;            // Output: running electrical speed of motor
    sensorless_smo_handle->we2 = 0;
    sensorless_smo_handle->we_min = (300.0 / Param_Cfg_Data.str.max_speed);
    sensorless_smo_handle->speed = 0;
    sensorless_smo_handle->theta = 0;
    sensorless_smo_handle->theta_Is = 0;
    sensorless_smo_handle->gama = 0;
    sensorless_smo_handle->theta_integral = 0;
    sensorless_smo_handle->Id_pu = 0;
    sensorless_smo_handle->Iq_pu = 0;
    sensorless_smo_handle->Ialpha_pu = 0;
    sensorless_smo_handle->Ibeta_pu = 0;
    sensorless_smo_handle->Valpha_pu = 0;
    sensorless_smo_handle->Vbeta_pu = 0;
    sensorless_smo_handle->CurrPuBase = (Param_Cfg_Data.str.Is_Max);  //Lg
    sensorless_smo_handle->VoltPuBase = ((float32)Param_Cfg_Data.str.base_udc / 1.73205080757f) ;
    sensorless_smo_handle->lemf = 0;

    sensorless_smo_handle->theta_est = 0;
    sensorless_smo_handle->theta_estPU = 0;

    sensorless_smo_handle->WePuBase = ((float32)Param_Cfg_Data.str.max_speed * 3.141592653f * Param_Cfg_Data.str.motor_np / 30);
    sensorless_smo_handle->we_to_rpm = (30.0f / 3.141592653f / Param_Cfg_Data.str.motor_np);

#if 0
    sensorless_smo_handle->ex.Ld = (0.0001f * 1849);
    sensorless_smo_handle->ex.Lq = (0.0001f * 337);
#else
    sensorless_smo_handle->ex.Ld = (0.0001f * Param_Cfg_Data.str.motor_lsd);
    sensorless_smo_handle->ex.Lq = (0.0001f * Param_Cfg_Data.str.motor_ulsq);
#endif
    sensorless_smo_handle->ex.Lav = (sensorless_smo_handle->ex.Ld + sensorless_smo_handle->ex.Lq) * 0.5f;
    sensorless_smo_handle->ex.Ldiff = sensorless_smo_handle->ex.Ld - sensorless_smo_handle->ex.Lq;
    if(sensorless_smo_handle->ex.Ldiff < 0)
    {
        sensorless_smo_handle->ex.Ldiff = 0;
    }
    sensorless_smo_handle->ex.Rs = (0.01f * Param_Cfg_Data.str.res_stator);
    sensorless_smo_handle->ex.k1 = (sensorless_smo_handle->Ts / sensorless_smo_handle->ex.Lav);                            // Ts/Ls
    sensorless_smo_handle->ex.k2 = (1.0f)- (sensorless_smo_handle->ex.Rs * sensorless_smo_handle->ex.k1);                // 1-Ts*Rs/Ls
    sensorless_smo_handle->ex.k3 = (sensorless_smo_handle->Ts * (sensorless_smo_handle->ex.Ldiff / sensorless_smo_handle->ex.Ld));

//    sensorless_smo_handle->ex.k2 = _IQ20exp(_IQ20mpy((_IQ20div((-sensorless_smo_handle->ex.Rs),sensorless_smo_handle->ex.Lav)),sensorless_smo_handle->Ts));
//    sensorless_smo_handle->ex.k1 = _IQ20mpy((_IQ20div(_IQ20(1),sensorless_smo_handle->ex.Rs)),(_IQ20(1) - sensorless_smo_handle->ex.k2));

    vLPF_init(&FOFEalpha,Pwm_freq,sensorless_smo_handle->lpf_M);
    vLPF_init(&FOFEbeta ,Pwm_freq,sensorless_smo_handle->lpf_M);
    vLPF_init(&FOFwe ,Pwm_freq,sensorless_smo_handle->lpf_M);

    //PLL_PID控制初始化
    pid_pll.Kp = (0.001f * Param_Cfg_Data.str.smo_pll_kp);
    pid_pll.Ki = sensorless_smo_handle->Ts * Param_Cfg_Data.str.smo_pll_ki;
    pid_pll.Kd = 0;
    pid_pll.Kc = 0;
    pid_pll.OutMax = sensorless_smo_handle->WePuBase;
    pid_pll.OutMin = -(pid_pll.OutMax);
    Pid_Ctrl_Init(&pid_pll);
}

/*********************************************************************
 * 功能描述：滑膜计算
 * 输入参数：相电压、相电流
 * 输出参数：角度值
 ********************************************************************/
__RAM_FUNC void Sensorless_Smo_Calc(SENSORLESS_SMO_STRUCT * v)
//void Sensorless_Smo_Calc(SENSORLESS_SMO_STRUCT * v)
{
    float we = 0;
    float we_raw = 0;
    float Est_Ialpha_Err = 0;
    float Est_Ibeta_Err = 0;
    float angle;
    float Sine,Cosine;
    float temp=0;
    we = (v->we >= 0) ? (v->we) : (-v->we);
    if(we < v->we_min)
    {
        we = v->we_min;
    }

    /*Calc Ialpha & Ibeta*/
    angle  = v->theta;
    Sine   = _IQ20sinPU(angle);
    Cosine = _IQ20cosPU(angle);

    /*In Park*/ //实际值
    v->Ialpha_pu =  (v->Id_pu * Cosine) - (v->Iq_pu * Sine);
    v->Ibeta_pu  =  (v->Id_pu * Sine)   + (v->Iq_pu * Cosine);

    //v->Ialpha_pu = (park.Alpha);
    //v->Ibeta_pu = (park.Beta);
    v->Ialpha =(v->Ialpha_pu);
    v->Ibeta  =(v->Ibeta_pu);

    if(v->Ialpha == 0)
    {
        if(v->Ibeta > 0)
            v->theta_Is = PI_HALF;
        else
            v->theta_Is = -PI_HALF;
    }
    else if(v->Ialpha > 0)
    {
        v->theta_Is = _IQ20atan((v->Ibeta / v->Ialpha));
    }
    else
    {
        v->theta_Is = _IQ20atan(v->Ibeta / v->Ialpha) + PI;
    }

    v->theta_Is = RadSignedPI(v->theta_Is);   //limit in [-pi,pi]


    //v->Valpha_pu = (volt.VAlpha);
    //v->Vbeta_pu = (volt.VBeta);
    v->Valpha_pu = (ipark.Alpha);
    v->Vbeta_pu = (ipark.Beta);
    v->Valpha =(v->Valpha_pu * v->VoltPuBase);
    v->Vbeta  =(v->Vbeta_pu * v->VoltPuBase);

    /*
     * EstEalphaRaw 滑模控制函数Zs
     * Valpha,Vbeta 输入的alpha,beta轴电压
     * Zalpha,Zbeta为差值
     */
    v->Zalpha = v->Valpha - v->EstEalphaRaw - (v->EstEalpha * v->lemf);  //ualpha-ealpha*
    v->Zbeta  = v->Vbeta  - v->EstEbetaRaw - (v->EstEbeta * v->lemf);  //ubeta-ebeta*

    /*IPMSM扩展反电势模型 电流状态方程*/
    v->EstIalpha = (v->ex.k2 * v->EstIalpha) + (v->ex.k1 * v->Zalpha); //- (((we * v->ex.k3)) * v->EstIbeta);
    v->EstIbeta  = (v->ex.k2 * v->EstIbeta ) + (v->ex.k1 * v->Zbeta ); //+ (((we * v->ex.k3)) * v->EstIalpha);

    Est_Ialpha_Err = v->EstIalpha - v->Ialpha;
    Est_Ibeta_Err  = v->EstIbeta  - v->Ibeta;

    //Est_Ialpha_Err不在正负Ksat之间为正负1，在其间为Est_Ialpha_Err*invKsat
    v->EstEalphaRaw = (v->Kslide * SATLINS(Est_Ialpha_Err, v->Ksat, v->invKsat));
    //e*= Kslide*sat(ierr) 未滤波EstEalpha
    v->EstEbetaRaw  = (v->Kslide * SATLINS(Est_Ibeta_Err , v->Ksat, v->invKsat));

    v->EstEalpha = vLPF_calc(&FOFEalpha,v->EstEalphaRaw, we);
    v->EstEbeta  = vLPF_calc(&FOFEbeta ,v->EstEbetaRaw , we);

    /*---------PLL----------- */
    float pll_in1,pll_in2;
    float pll_theta;
    int16 sign_we;

    sign_we = (v->we >= 0)? 1:0;

//    if(sign_we)
//        pll_theta = v->theta_integral - v->smoShift ;
//    else
//        pll_theta = v->theta_integral + v->smoShift ;
//
//    pll_theta = RadSignedPI(pll_theta); //limit in [-pi,pi]
//
//    pll_in1   = (-v->EstEalpha * _IQ20cos(pll_theta));
//    pll_in2   = ( v->EstEbeta * _IQ20sin(pll_theta));

    pll_in1   = (-v->EstEalpha * _IQ20cos(v->theta_integral));
    pll_in2   = ( v->EstEbeta * _IQ20sin(v->theta_integral));

    pid_pll.Ref = 0;

    if(sign_we)
    {
        pid_pll.Fdb = (pll_in2 - pll_in1) ;
    }
    else
    {
        pid_pll.Fdb = (pll_in1 - pll_in2) ;
    }
    pid_pll.Ki = sensorless_smo.Ts * Param_Cfg_Data.str.smo_pll_ki;

    //PLL的闭环PI调节
    PID_CALC(pid_pll);
    we_raw = pid_pll.Out;

    v->theta_integral += ((we_raw * v->Ts));
    v->theta_integral = RadSignedPI(v->theta_integral);   //limit in [-pi,pi]

    if(sign_we)
    {
        pll_theta = v->theta_integral + v->smoShift ;
    }
    else
    {
        pll_theta = v->theta_integral - v->smoShift ;
    }
    pll_theta = RadSignedPI(pll_theta);   //limit in [-pi,pi]

    v->gama = v->theta_Is - pll_theta;
    v->gama = RadSignedPI(v->gama);   //limit in [-pi,pi]
    v->gama = v->gama * 0.5f;

    v->theta_est = pll_theta + v->gama;
    v->theta_est = RadSigned2PI(v->theta_est);            //limit in [0,2pi]

//    v->theta_estPU = RadSignedPU(((v->theta_est / PI2) - int16((v->theta_est / PI2))));  //标幺[0,2pi]至对应[0,1];
		temp = (v->theta_est / PI2) - (int)(v->theta_est / PI2);
		 v->theta_estPU = RadSignedPU(temp);  //标幺[0,2pi]至对应[0,1];
    v->we2 = vLPF_calc(&FOFwe,(we_raw / v->WePuBase), we);
}

#endif
//===========================================================================
// End of file.
//===========================================================================

