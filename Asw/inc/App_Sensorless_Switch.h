#ifndef APP_SENSORLESS_SWITCH_H
#define APP_SENSORLESS_SWITCH_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define PIby30           ((0.10471975511965977461542144610932))
#define Rpm2We(rpm, p)   (((rpm) * PIby30) * (p))
//#define hfi_cutoff_FRQ   (Rpm2We(1100, 2))
//#define hfi_cuton_FRQ   (Rpm2We(1000, 2))
#define hfi_cutoff_FRQ   (Rpm2We(1833, 2))
#define hfi_cuton_FRQ   (Rpm2We(1667, 2))

#define SMO_LOW_SPD_ERR_CHECK 1

#define SWITCH_ERR_CNT       (Uint16)1000
#define HFI2SMO_CNT          (Uint16)600
#define SMO2HFI_CNT          (Uint16)10
#define HFI_REINJECT_DELAY   (Uint16)300

/*
enum RSM_EST_STATE_ {
    EST_HFI_RUN = 1,
    EST_HFI_PLUS_SMO_RUN = 2,
    EST_SMO_RUN = 3

};*/

enum RSM_EST_TYPE_ {
    EST_HFI_TYPE = 1,
    EST_SMO_TYPE = 2

};

typedef enum
{
#if 0
    EST_HFI_RUN = 0,
    EST_HFI_PLUS_SMO_RUN = 1,
    EST_SMO_RUN_HFI_OFF = 2,
    EST_SMO_RUN_HFI_ON= 3,
    EST_SMO_RUN_HFI_EST = 4,
    EST_FAULT = 5,
#endif
    EST_HFI_RUN         = 0,
    EST_HFI_PLUS_SMO    = 1,
    EST_SMO_RUN_HFI_OFF = 2,
    EST_SMO_RUN_HFI_ON  = 3,
    EST_SMO_RUN_HFI_EST = 4
}RSM_EST_ENUM;


typedef enum
{
    S_REMAIN,
    S_NEXT,
    S_RETURN,
    S_ERROR
}SwRetVal;

typedef enum
{
    HFI_ONLY,
    HFI_PLUS_SMO_SINGLE,
    HFI_PLUS_SMO_CYCLIC
}SWITCH_MODE_ENUM;

typedef struct
{
  float  Ts;
  float  w_hfi;
  float  w_smo;
  float  w_r;           //复合观测器输出 w
  float  w_r_old;
  float  w_lpf;        //低通滤波后
  float  theta_enc;
  float  theta_hfi;
  float  theta_smo;
  float  theta_r;       //复合观测器输出 theta
  float  theta_integral;//积分
  float  delta_theta;
  float  delta_th;      //
  float  delta_th2;      //
  float  w_l;           //加权下限
  float  w_h;           //加权上限
  float  wl_upper;      //wl最大值
  float  wh_upper;      //wh最大值
  float  w_range;       //加权区间长度
  float  w_hfi_off;     //Hfi关闭点
  float  w_hfi_on;      //Hfi打开点
  float  w0;            //
  float  w1;            //
  float  w2;            //
  Uint16 cnt;           //计数值
  Uint16 cnt2;           //计数值
  Uint16 cnt3;           //计数值
  Uint16 cnt4;           //计数值
  Uint16 err_cnt;
  Uint16 weight_flg;    //加权标志
  float  weight_alpha;  //加权系数
  Uint16 en;
  Uint16 hfi_flg;       //高频开启/关闭标志
  Uint16 hfiReOpenDelay;       //高频开启后延迟
  Uint16 smo_flg;       //smo开启/关闭标志
  Uint16 smo_valid_flg;
  Uint16 smo_valid_cnt;
  Uint16 switchTime;
  Uint16 start_wait_cnt;
  Uint16 start_flg;
  Uint16 start_w_range;
  RSM_EST_ENUM  state;  //状态
  SWITCH_MODE_ENUM mode;

}COMP_OBSERVER_STRUCT;


#ifdef  APP_SENSORLESS_SWITCH_C
#define APP_SENSORLESS_SWITCH_EXTERN
#else
#define APP_SENSORLESS_SWITCH_EXTERN  extern
#endif

APP_SENSORLESS_SWITCH_EXTERN COMP_OBSERVER_STRUCT   hfi_smo_switch;


APP_SENSORLESS_SWITCH_EXTERN void  CompObsInit(COMP_OBSERVER_STRUCT *v);
APP_SENSORLESS_SWITCH_EXTERN void Sensorless_Switch_Init(void);
APP_SENSORLESS_SWITCH_EXTERN SwRetVal CompObsCalc(COMP_OBSERVER_STRUCT *v);
APP_SENSORLESS_SWITCH_EXTERN void Sensorless_Switch_Calc(void);
APP_SENSORLESS_SWITCH_EXTERN void Sensorless_Switch_Deal(Uint16 sw);


#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_SENSORLESS_SWITCH_H*/
