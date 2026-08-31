#ifndef APP_SENSORLESS_HFI_H
#define APP_SENSORLESS_HFI_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
///
#define     HFI_PID_PARA_KP          (5000)
#define     HFI_PID_PARA_Ki          (0.0006f)


/**********
#define HFI_INJECT_VPK                     (50)
#define HFI_INJECT_VPK_MAX                (180)
#define HFI_INJECT_FREQ           ((Uint16)400)
**********/

#define HFI_WE_CLPF_FC            (20)  // * 10 Hz    will.p标记未知,需新增参数

#define HFI_THETA_EST_TH    1  // 收敛判断阈值 1°

/*===== 变量定义 =======================*/

typedef struct{
    float Iq0;
    float Iq1;
    float fs;
    float Ax;
}HFI_PI_ADJUST_STRUCT;


//高频注入模块结构体变量
typedef struct SENSORLESS_HFI_STRU_    {
    Uint16    InjectFreq;           //注入高频频率  in Hz
    volatile  float InjectVpk;  //注入高频频率幅值  in peak, V
    volatile  float InjectVpkRef;  //注入高频频率幅值  in peak, V
    Uint16    fs;               // sampling freq, Hz
    Uint16    fc_BSF;          //带阻滤波器中心频率
    Uint16    fbw_BSF;         //带宽
    Uint16    fc_BPF;          //带通滤波器中心频率
    Uint16    fbw_BPF;         //带宽
    Uint16    fc_LPF;          //低通滤波器截止频率
    float     Ts;              // sampling period, s
    float     we;              //
    float     theta;           //估算电角度     est electric theta
    float     theta_tmp;       //
    float     theta_offset;    //估算电角度矫正
    float     theta_hfi;       //高频注入频率角度    theta for high freq
    float     dtheta_hfi;      // dTheta_hfi in Tpwm

    int32     cnt;              // cnt
    Uint16    cvgFlag;          // convergence flag

    float     InjectUd;           //d轴注入电压  ud
    float     InjectUq;           //q轴注入电压  uq

    PARK         park;       //park 变换

    float          iq_bsf;     //经过带阻滤波后的iq反馈
    float          id_bsf;     //经过带阻滤波后的iq反馈
    float          InjectUalfa;//
    float          InjectUbeta;//
    float        comp_theta;
    float        comp_theta_tmp;
    float        iq_bpf;
    float        id_bpf;
    float        iq_lpf;
    float        id_lpf;
    float        Ud_limit;
    float        Uq_limit;
    float          id_obs;
    HFI_PI_ADJUST_STRUCT   PiAdj;
    Uint16        CrossSatCompCoef;

    float     crosat_we;
    float     crosat_theta;
    float     crosat_theta_tmp;
}SENSORLESS_HFI_STRU;


/*-------------------------高频参数结构体-------------------*/
typedef struct
{
    Uint16 id_Kp;
    Uint16 id_Ki;
    Uint16 iq_Kp;
    Uint16 iq_Ki;
    Uint16 iq_Kp1;
    Uint16 iq_Ki1;

    Uint16 InjectUAmp;    /*注入电压幅值*/
    Uint16 IdAmpLim;      /*Id限幅,防止饱和造成Ld减小*/
    Uint16 IdMin;         /*Id最小值*/
    Uint16 IqAmpLim;      /*Id限幅,防止饱和造成Ld减小*/
    Uint16 SpdLim;
    Uint16 InjectUfrq;    /*注入频率*/
    Uint16 UdAmpLim;      /*Ud限幅,防止饱和*/
    Uint16 UqAmpLim;      /*Uq限幅,防止饱和*/
    int16 ZeroSpdCali;   /*高频注入零速补偿*/
    Uint16 IdObs;        /*初始角度观测时给定D轴电流*/
}HfiPara_TypeDef;


#ifdef  APP_SENSORLESS_HFI_C
#define APP_SENSORLESS_HFI_EXTERN
#else
#define APP_SENSORLESS_HFI_EXTERN  extern
#endif

APP_SENSORLESS_HFI_EXTERN SENSORLESS_HFI_STRU         sensorless_hfi  ;//=   HFI_STRU_DEFAULTS;        //高频注入结构体

APP_SENSORLESS_HFI_EXTERN HfiPara_TypeDef     HfiPara ;      //高频注入的电压参数
APP_SENSORLESS_HFI_EXTERN float iqmod;
APP_SENSORLESS_HFI_EXTERN float crosat_temp12;
/*===== 函数定义 =======================*/
APP_SENSORLESS_HFI_EXTERN void SensorlessHfiParaInit(void);
APP_SENSORLESS_HFI_EXTERN void Sensorless_Hfi_Init(SENSORLESS_HFI_STRU * hfi_handle);
APP_SENSORLESS_HFI_EXTERN void Hfi_Generate(void);
APP_SENSORLESS_HFI_EXTERN void Hfi_ThetaCalc(Uint16 comp_en,Uint16 cvg_flg);
APP_SENSORLESS_HFI_EXTERN void HfiPiAdjust(HFI_PI_ADJUST_STRUCT *v);
APP_SENSORLESS_HFI_EXTERN float cross_sat_comp_coef(float iqr);



#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_SENSORLESS_HFI_H*/
