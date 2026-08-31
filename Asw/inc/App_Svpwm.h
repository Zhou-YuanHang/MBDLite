#ifndef APP_SVPWM_H
#define APP_SVPWM_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
//#define CMPA_INIT_CNT     2000     //PWM初始值
//#define	PWM_PERIOD_H	3700    //窄脉冲上限
//#define	PWM_PERIOD_L	300		//窄脉冲下限, 300*2*12.5ns = 7.5us

//#define	PWM_NZTIME		0.0001	   //最小时间

#define DBFED_INIT_STATE1   192   // 192*16.67ns=3.2us  下降沿

/*===== 变量定义 =======================*/
typedef struct 	
{
  float  Ualpha; 			// Input: reference alpha-axis phase voltage
  float  Ubeta;			// Input: reference beta-axis phase voltage
  float  Ta;				// Output: reference phase-a switching function
  float  Tb;				// Output: reference phase-b switching function
  float  Tc;				// Output: reference phase-c switching function
  float  dead_time; 		// Input: 死区时间
	Uint16 DPWMFlag;
	Uint16 DPWMEN;
	float  DPWMChgSpd;
	float  TMin;//最小时间限制
} SVPWMGEN;


#ifdef APP_SVPWM_C
	#define APP_SVPWM_EXTERN
#else
	#define APP_SVPWM_EXTERN  extern
#endif

APP_SVPWM_EXTERN    SVPWMGEN svpwm;

/*===== 函数定义 =======================*/
APP_SVPWM_EXTERN    void Svpwm_Gener_Init(SVPWMGEN * svpwm_h);
APP_SVPWM_EXTERN	void SvpwmCtrl(SVPWMGEN *svpwm_t, PWMPRDCHG_T *pwmprdchg_t);
APP_SVPWM_EXTERN    void Svpwm_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_SVPWM_H*/
