#ifndef APP_SENSORLESS_SMO_H
#define APP_SENSORLESS_SMO_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
//                        SATLINS(Est_Ialpha_Err, v->Ksat, v->invKsat)
#define SATLINS(x, K, invK)     ( ((x) >= (K)) ? ((1.0)) : ( ((x) <= -(K)) ? ((-1.0)) : ((x * invK)) ) )


/*===== 变量定义 =======================*/
typedef volatile struct
{
     float Ld;
     float Lq;
     float Lav;
     float Ldiff;
     float Rs;
     float k1;
     float k2;
     float k3;
}SMO_EX_STRUCT;

typedef volatile struct
{
    float  Valpha;    // Input: Stationary alfa-axis stator voltage
    float  Ialpha;    // Input: Stationary alfa-axis stator current
    float  Vbeta;     // Input: Stationary beta-axis stator voltage
    float  Ibeta;         // Input: Stationary beta-axis stator current
    float EstEalphaRaw;   //Variable: Stationary alfa-axis back EMF raw before LPF
    float EstEbetaRaw;    //Variable: Stationary beta-axis back EMF raw before LPF
    float  EstEalpha;     // Variable: Stationary alfa-axis back EMF
    float  EstEbeta;          // Variable: Stationary beta-axis back EMF
    float  EstIalpha;     // Variable: Estimated stationary alfa-axis stator current
    float  EstIbeta;      // Variable: Estimated stationary beta-axis stator current
    float  Zalpha;        // Variable: Stationary alfa-axis back EMF
    float  Zbeta;             // Variable: Stationary beta-axis back EMF
    float  Kslide;            // Parameter: Sliding control gain
    float  Ksat;              // Parameter: Satlins Function gain  在某区间为kx，超过后为 固定
    float  invKsat;           // 1/Ksat
    Uint16  KsmoFreq;  // smo filter frequency
    float  lpf_M;
    float  smoShift;    // phase shift due to smo filter
    float  Ts;            // Ts = BASE_FREQ * T ,for lib
    float  we;            // Output: running electrical speed of motor
    float  we2;
    float  we_min;
    float  we_to_rpm;
    float  speed;
    float  theta;
    float  theta_Is;
    float  gama;
    float  theta_integral;
    float  Id_pu;
    float  Iq_pu;
    float  Ialpha_pu;
    float  Ibeta_pu;
    float  Valpha_pu;
    float  Vbeta_pu;
    float  CurrPuBase;  //Lg
    float  VoltPuBase;
    float  lemf;

    float  theta_est;
    float  theta_estPU;

    float  WePuBase;
    SMO_EX_STRUCT ex;

}SENSORLESS_SMO_STRUCT;


#ifdef  APP_SENSORLESS_SMO_C
#define APP_SENSORLESS_SMO_EXTERN
#else
#define APP_SENSORLESS_SMO_EXTERN  extern
#endif

APP_SENSORLESS_SMO_EXTERN SENSORLESS_SMO_STRUCT  		sensorless_smo;

/*===== 函数定义 =======================*/
APP_SENSORLESS_SMO_EXTERN void Sensorless_Smo_Init(SENSORLESS_SMO_STRUCT * sensorless_smo_handle);
APP_SENSORLESS_SMO_EXTERN void Sensorless_Smo_Calc(SENSORLESS_SMO_STRUCT * v);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*SPEED_CONTROL_H_*/
