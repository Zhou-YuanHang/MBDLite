#ifndef APP_SENSORLESS_FLUX_OBSERVE_H
#define APP_SENSORLESS_FLUX_OBSERVE_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/



/*===== 变量定义 =======================*/
typedef volatile struct
{
     float Ld;
     float Lq;
     float Rs;
}FLUX_EX_STRUCT;

typedef volatile struct
{
    float  Valpha;    // Input: Stationary alfa-axis stator voltage
    float  Vbeta;     // Input: Stationary beta-axis stator voltage
    float  Ialpha;    // Input: Stationary alfa-axis stator current
    float  Ibeta;         // Input: Stationary beta-axis stator current
    float  Id;
    float  Iq;
    float  Phi_D;
    float  Phi_Q;
    float  Phi_Alfa;
    float  Phi_Beta;
    float  Phi_Alfa_Est;
    float  Phi_Beta_Est;
    float  Zalpha;        // Variable: Stationary alfa-axis back EMF
    float  Zbeta;             // Variable: Stationary beta-axis back EMF

    float  Sin_Val;
    float  Cos_Val;

    float  Theta_Raw;
    float  Theta;
    float  Theta_Est;
    float  PLL_Theta;
    float  Theta_Sub;

    float  Ts;            // Ts = BASE_FREQ * T ,for lib
    float  we;            // Output: running electrical speed of motor
    float  we2;
    float  we_min;
    float  theta_integral;
    float  Id_pu;
    float  Iq_pu;
    float  Ialpha_pu;
    float  Ibeta_pu;
    float  Valpha_pu;
    float  Vbeta_pu;
    float  CurrPuBase;  //Lg
    float  VoltPuBase;

    float  theta_estPU;

    float  WePuBase;

    float  lpf_M;
    float  KOb;
    FLUX_EX_STRUCT ex;

}SENSORLESS_FLUX_STRUCT;


#ifdef  APP_SENSORLESS_FLUX_OBSERVE_C
#define APP_SENSORLESS_FLUX_OBSERVE_EXTERN
#else
#define APP_SENSORLESS_FLUX_OBSERVE_EXTERN  extern
#endif

APP_SENSORLESS_FLUX_OBSERVE_EXTERN SENSORLESS_FLUX_STRUCT  		sensorless_flux;

/*===== 函数定义 =======================*/
APP_SENSORLESS_FLUX_OBSERVE_EXTERN void Sensorless_Flux_Init(SENSORLESS_FLUX_STRUCT * sensorless_flux_handle);
APP_SENSORLESS_FLUX_OBSERVE_EXTERN void Sensorless_Flux_Calc(SENSORLESS_FLUX_STRUCT * v);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*SPEED_CONTROL_H_*/
