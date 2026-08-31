#ifndef APP_SELF_CHECK_H
#define APP_SELF_CHECK_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef volatile struct
{
	Uint16 u16_Offset_Cnt;
	Uint16 u16_Check_Self_Ferq;

    Uint16 u16_Over_Flag;
    Uint16 u16_Check_Flag;

    Uint16 u16_Get_Offset_Flag;
} CHECK_SELF_T;

#ifdef  APP_SELF_CHECK_C
#define APP_SELF_CHECK_EXTERN
#else
#define APP_SELF_CHECK_EXTERN  extern
#endif

APP_SELF_CHECK_EXTERN CHECK_SELF_T      check_self;            //自检计数器结构体

/*===== 函数定义 =======================*/
APP_SELF_CHECK_EXTERN void Check_Self_Init(CHECK_SELF_T * check_handle);
APP_SELF_CHECK_EXTERN void Sensor_Self_Check(void);
APP_SELF_CHECK_EXTERN void Get_Sensor_Offset(ADC_Handle adcHandle);

#ifdef __cplusplus
}
#endif /* extern "C" */
#endif
