#ifndef APP_PRECHARGEJUDGE_H
#define APP_PRECHARGEJUDGE_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define PRECHARGE_JUDE_TIME 5   //10MS 
//#define TORQU_FRAMENUM  65290L
#define PRECHARGE_PWMDUTY  4250  //预充控制等于cmp时，输出低电平，零点为高电平。
#define PRE_JUDGE  50   //100Ms判断预充是否到达额定的15%，正负接错后，母线电压为0

/*===== 变量定义 =======================*/
typedef struct
{
    float  vdcrms;     		//输入母线电压
    float  vdcrms_last;     //上次输入母线电压
    Uint16  pre_time_count; //预充计数器

    Uint16 precharge_over_flag;  //上电完成标志
	Uint16 charge_enable;//预充是否使能标志
}PRECHARGE_PROCESS;


#ifdef	APP_PRECHARGEJUDGE_C
	#define APP_PRECHARGEJUDGE_EXTERN
#else
	#define APP_PRECHARGEJUDGE_EXTERN extern
#endif

APP_PRECHARGEJUDGE_EXTERN PRECHARGE_PROCESS Precharge_Data ;

/*===== 函数定义 =======================*/
APP_PRECHARGEJUDGE_EXTERN void Precharge_Over_Init(PRECHARGE_PROCESS *);
APP_PRECHARGEJUDGE_EXTERN void Precharge_Over_Judge(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif



















