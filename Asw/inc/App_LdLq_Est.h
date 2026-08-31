#ifndef APP_LDLQ_EST_H
#define APP_LDLQ_EST_H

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
}LDLQ_EX_STRUCT;

typedef volatile struct
{
    float  Valpha;    // Input: Stationary alfa-axis stator voltage
    float  Vbeta;     // Input: Stationary beta-axis stator voltage
    float  Ialpha;    // Input: Stationary alfa-axis stator current
    float  Ibeta;         // Input: Stationary beta-axis stator current
    float  Id;
    float  Iq;
    float  Vd;
    float  Vq;
    float  Id_est;
    float  Iq_est;

    float  K_Ld_est;
    float  K_Lq_est;
    float  Id_est_raw;
    float  Iq_est_raw;
    float  Id_err;
    float  Iq_err;

    float  Ld_est;
    float  Lq_est;

    float  Theta;

    float  Ts;            // Ts = BASE_FREQ * T ,for lib
    float  we;            // Output: running electrical speed of motor
    float  we_min;
    float  Id_pu;
    float  Iq_pu;
    float  Ialpha_pu;
    float  Ibeta_pu;
    float  Valpha_pu;
    float  Vbeta_pu;
    float  CurrPuBase;  //Lg
    float  VoltPuBase;

    LDLQ_EX_STRUCT ex;

}LDLQ_EST_STRUCT;


#ifdef  APP_LDLQ_EST_C
#define APP_LDLQ_EST_EXTERN
#else
#define APP_LDLQ_EST_EXTERN  extern
#endif

APP_LDLQ_EST_EXTERN LDLQ_EST_STRUCT  		ldlq_est;

/*===== 函数定义 =======================*/
APP_LDLQ_EST_EXTERN void LdLq_Est_Init(LDLQ_EST_STRUCT * v);
APP_LDLQ_EST_EXTERN void LdLq_Est_Calc(LDLQ_EST_STRUCT * v);
APP_LDLQ_EST_EXTERN void LdLq_Est_Calc_1(LDLQ_EST_STRUCT * v);
#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*SPEED_CONTROL_H_*/
