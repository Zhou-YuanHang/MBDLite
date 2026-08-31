#ifndef APP_DCCURRENT_H
#define APP_DCCURRENT_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct 
{  
    float  BMSCur; //BMS下发电流，作为输出限幅使用
    float  Ialpha;//alpha轴电流
    float  Ibeta;//beta轴电流
    float  Ualpha;//alpha轴电压
    float  Ubeta;//beta轴电压
    float  DrvCoeff;//电动调节系数
    float  GenCoeff;//发电调节系数
    float  CurOut;//输出直流母线电流
} DCCURRENT;
				 
#ifdef APP_DCCURRENT_C
	#define  APP_DCCURRENT_EXTERN
#else
	#define APP_DCCURRENT_EXTERN  extern
#endif

APP_DCCURRENT_EXTERN  DCCURRENT dccurrent;

/*===== 函数定义 =======================*/
APP_DCCURRENT_EXTERN  void DcCurrent_Init(DCCURRENT * dccurrent_handle);
APP_DCCURRENT_EXTERN  void DcCurrent_Calc(void);
APP_DCCURRENT_EXTERN  void DcCurrent_con_set(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif 


