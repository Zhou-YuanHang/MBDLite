#ifndef APP_VOLTLOOP_H
#define APP_VOLTLOOP_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define VOLTLOOP_EN 1	//0:使用电压1，3环;1:使用电压闭环

#define UDQ_LIMIT_ABS 1.2f		//udq<1.0为线性区
#define VOLTLOOP_KP 0.15f
#define VOLTLOOP_KI 1.0f			//1.0=1000*0.001;0.001为电压环采样周期

/*===== 变量定义 =======================*/
typedef struct 
{
    float VMAP;      //中间变量：  电压幅值
    float VMAPFilt;      //滤波后电压幅值
    float DeltId;      // Input ：  总Id电流输出
    float IdMin;	//最小弱磁电流
    float is_limit; //最大电流
    float iq_limit; //最大q电流
    float idf;		//特征电流

    float current_iq_ref;	//电流环iq

    float id_out;
    float iq_out;
} VOLTLOOP;
				 
#ifdef APP_VOLTLOOP_C
	#define  APP_VOLTLOOP_EXTERN
#else
	#define APP_VOLTLOOP_EXTERN  extern
#endif

APP_VOLTLOOP_EXTERN  VOLTLOOP  voltloop;

/*===== 函数定义 =======================*/
APP_VOLTLOOP_EXTERN void VoltLoop_Init(void);
APP_VOLTLOOP_EXTERN void VoltLoop_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_VOLTLOOP_H_*/



