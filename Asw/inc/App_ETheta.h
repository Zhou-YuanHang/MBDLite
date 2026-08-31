#ifndef APP_ETHETA_H
#define APP_ETHETA_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define CURRENTLIMIT   0.28f    //PU   最大电流输出限制----基准值是额定电流  %28
#define GivenCurrent_Q24 (CURRENTLIMIT)       //Q24  Max Current

#define CURRENTADDER   0.16f//0.00016f   //PU   电流步长(4.8khz时的电流补偿)
#define WAITTIME       5.0f         //  每个中断周期   5s---------------------------
#define EANGLEADDER    0.2f     //  IF模式转动电气频率 0.6hz

//#define ONE_IQ24       16777216        //Q24(1)
#define DIV_ONE_IQ24   1
//(float)1/16777216        //1/Q24(1)


/*===== 变量定义 =======================*/
typedef struct
{
	float   idn;//额定励磁电流
	Uint16  SysState;
	Uint16  OverFlag;
	Uint16  SendFlag;
	float  EAngle;
	float  CurrentOutput;
	float  CurAdder;  
	float  WaitTimer;
	float  WaitTimeOut;
	float  EAngleAdder;
	float  EAngleAdderFast;
	float  EAngleAdderSlow;
	float  ZeroP;
	int  PosDelt;
	float  PosInput;
	float CurOut;
	Uint16 TimCnt;
	Uint16 EthetaErrFlag;//编码器方向故障
	Uint16 ActFrq;//执行频率
	float PosDeltAdd;
}ETHETA_T ;

#ifdef	APP_ETHETA_C
    #define APP_ETHETA_EXTERN
#else
    #define APP_ETHETA_EXTERN  extern
#endif

APP_ETHETA_EXTERN ETHETA_T  etheta;

/*===== 函数定义 =======================*/
APP_ETHETA_EXTERN void EncMode_Init(ETHETA_T * );
APP_ETHETA_EXTERN void EncMode_Calc(ETHETA_T * );
APP_ETHETA_EXTERN void EncMode_Clr(ETHETA_T * );

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif
