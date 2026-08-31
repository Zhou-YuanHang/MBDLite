#ifndef APP_LOWSPEED_H
#define APP_LOWSPEED_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
//#define  DEPOWER_GAIN                0.0000833//0.052
//#define  DEPOWER_ENTER_COFFE         0.4  //过载倍数之倒数   //0.4
#define  DEPOWER_FLAG       1
#define  DEPOWER_NO_FLAG    0

/*===== 变量定义 =======================*/
typedef struct 
{
	float   mLs_Speed_In   ; //实际输入转速
	float   mLs_Torqu_In   ; //实际输入转矩
	float   mLs_Is_In;			//实际输入电流幅值
	float   mLow_Spd_Set   ; //低转速设定

  float   mLs_Dep_T_Coeff   ; //堵转输出降功率系数
  float   mLs_Dep_I_Coeff   ; //堵转输出降功率系数
  Uint16  mLs_Dep_Flag    ; //堵转降功率标志
	Uint16  mLs_Fast_Flag    ; //堵转快速判断标志

  int32   mDelay_Max     ;
	int32   mDelay_Fast_Max ;//快速定时值
  int32   mDelay_count   ;//保护计数器
	int32   mDelay_Fast_count   ;//快速保护计数器

	float   mLs_Dep_Gain    ; //堵转降功率增益
  float   mLs_T_Norm_Coffe  ; //堵转转矩额定系数
  float   mLs_I_Norm_Coffe  ; //堵转转矩额定系数
  float   mLs_Torqu_Max   ; //堵转最大转矩
  float   mLs_Is_Max;		//堵转最大电流
	Uint16  mLs_MotorMode;      //运行模式

}LOW_SPEED_T ;


#ifdef  APP_LOWSPEED_C
    #define  APP_LOWSPEED_EXTERN
#else
    #define  APP_LOWSPEED_EXTERN    extern
#endif

APP_LOWSPEED_EXTERN    LOW_SPEED_T    low_speed ;

/*===== 函数定义 =======================*/
APP_LOWSPEED_EXTERN    void Low_Speed_Block_Protect_Init(LOW_SPEED_T *);
APP_LOWSPEED_EXTERN    void Low_Speed_Block_Protect_Calc(LOW_SPEED_T *);
APP_LOWSPEED_EXTERN    void Low_Speed_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif 
