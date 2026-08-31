#ifndef APP_PWMPRDCHG_H
#define APP_PWMPRDCHG_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define  SPDDELT    100   //速度滞环宽度

#define  STATE_LOW   0    //变频低速状态
#define  STATE_MID   1    //变频中间速状态
#define  STATE_HIGH  2    //变频高速状态
#define  STATE_LOCKROTOR  3    //变频堵转状态

//变开关频率阶段
#define  STEP_0      0
#define  STEP_1      1
#define  STEP_2      2
#define  STEP_3      3
#define  STEP_4      4   //变开关第4阶段，清零

#define PWM_YB_FREQ    15000	//转把频率2K

#define	PWM_PERIOD_L	700	                        //pwm锟斤拷锟斤拷值锟斤拷锟斤拷,300/15600*208=4u
#define	PWM_PERIOD_H	700//(PWM_PERIOD - 300)	//pwm锟斤拷锟斤拷值锟斤拷锟斤拷
#define	PWM_NZTIME		(0.0001f)						//T1,T2锟斤拷小值

#define  PWM_HIGH_LIMIT  14000  //pwm锟斤拷锟斤拷频锟斤拷锟斤拷锟斤拷
#define  PWM_LOW_LIMIT   1000   //pwm锟斤拷锟斤拷频锟斤拷锟斤拷锟斤拷
#define  PWM_DEF_LIMIT   6000   //默锟斤拷

/*===== 变量定义 =======================*/
typedef struct 
{ 
	Uint16 Flag;
	Uint16 PwmPrdEn;                  //是否使能变开关频率
	float32 Spd;                      //输入转速
	Uint16 PwmPrdReg;                 //PWM周期值
	Uint16 PwmPrdRegH;                //比较值高限幅值
	Uint16 PwmStep;                   //变开关频率阶段0：原始周期，1：新第一周期。2：新第二周期

	float32 VFAnglestep;              //VF角度给定步长
	float32 PwmPrdCoffe;              // 开关周期系数，大周期值/小周期值
	float32 PwmPrdchgCoffe;           // 开关周期系数，当前周期/切换前周期
	float32 Cont_2ms;                  //2ms定时数
	Uint16 U16_Cont_2ms;			  //2ms定时整数
	float32 Cont_Rate_2ms;			  //2ms定时比例
	float32 Cont_4ms;                 //4ms定时数
	Uint16 U16_Cont_4ms;			  //4ms定时整数
	float32 Cont_Rate_4ms;			  //4ms定时比例

	float32 SpdCoffe_2ms;             //2ms转速计算系数
	float32 SpdCoffe_4ms;            //4ms转速计算系数

	float32 CurKi_q;                  //q轴电流环Ki值
	float32 CurKi_d;                  //d轴电流环Ki值
	float32 PwmPrd;                   //PWM周期值

	Uint16 CurrPwmHz;                 //当前开关频率
	Uint16 OldPwmHz;                  //切换前开关频率
	Uint16 PwmState;                  //开关频率阶段，0：4.8k，1:6.6k，2:8.4k

	Uint16 Spd_low;                   //变开关低转速
	Uint16 Spd_high;                  //变开关高转速
	Uint16 LockRotorFlag;			  //堵转标志

	float32 Cont_2ms_low;              //2ms定时数低频
	float32 Cont_4ms_low;             //4ms定时数低频
	float32 Cont_2ms_mid;              //2ms定时数低频
	float32 Cont_4ms_mid;             //4ms定时数低频
	float32 Cont_2ms_high;             //2ms定时数高频
	float32 Cont_4ms_high;            //4ms定时数高频
	float32 Cont_2ms_LockRotor;        //2ms定时数堵转
	float32 Cont_4ms_LockRotor;		  //4ms定时数堵转

	Uint16 PWMLowHz;           //低开关频率
	Uint16 PWMMidHz;           //中间开关频率
	Uint16 PWMHighHz;          //高开关频率
	Uint16 PWMLockRotor;//堵转频率
}PWMPRDCHG_T;

#ifdef APP_PWMPRDCHG_C
	#define APP_PWMPRDCHG_EXTERN
#else
	#define APP_PWMPRDCHG_EXTERN  extern
#endif
APP_PWMPRDCHG_EXTERN Uint16  CmapA;
APP_PWMPRDCHG_EXTERN Uint16  CmapB;
APP_PWMPRDCHG_EXTERN Uint16  CmapC;

APP_PWMPRDCHG_EXTERN Uint16  CmapAPrd;
APP_PWMPRDCHG_EXTERN Uint16  CmapBPrd;
APP_PWMPRDCHG_EXTERN Uint16  CmapCPrd;
#define PWM_MODULE_NUMBER 3  //PWM锟斤拷锟斤拷
#define MODULE_NUMBER 6      //锟斤拷锟斤拷PWM锟斤拷锟斤拷

//----------------------------------------------- 锟戒开锟斤拷频锟斤拷

#define PWMA_LDMD    
#define PWMB_LDMD    
#define PWMC_LDMD    


APP_PWMPRDCHG_EXTERN   PWMPRDCHG_T  pwmprdchg;
APP_PWMPRDCHG_EXTERN   Uint16 Pwm_freq;
APP_PWMPRDCHG_EXTERN   float Pwm_Period;
APP_PWMPRDCHG_EXTERN   Uint16 Pwm_Period_reg;
/*===== 函数定义 =======================*/
APP_PWMPRDCHG_EXTERN   void PwmPrdChg_Init(PWMPRDCHG_T *pwmprdchgH);
APP_PWMPRDCHG_EXTERN   void PwmPrdChg_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif 
