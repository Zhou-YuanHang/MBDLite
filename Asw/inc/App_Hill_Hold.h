#ifndef APP_HILL_HOLD_H
#define APP_HILL_HOLD_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct 
{  
	Uint16 Enable_Flag;		//使能标志
	Uint16 Hill_Hold_D_En;	//D档驻坡使能
	Uint16 Hill_Hold_R_En;	//R档驻坡使能
	Uint16 Hill_Hold_D_Flag;	//D档驻坡标志
  Uint16 Hill_Hold_R_Flag;	//R档驻坡标志
	Uint16 Gear_State;		//档位信息
	Uint16 Break_State;		//刹车信息
	Uint16 Hill_Hold_Tim;		//防溜坡时间
	Uint16 OverTimFlag;		//防溜坡超时标志
	Uint16 Vehicle_Stable;	//车辆静止状态
	float Speed;		//计算速度
	float Torque_Cmd;	//扭矩指令
	float Torque_Fdb;	//扭矩反馈
	
} HILL_HOLD_T;

#ifdef APP_HILL_HOLD_C
	#define APP_HILL_HOLD_EXTERN
#else
	#define APP_HILL_HOLD_EXTERN  extern
#endif

APP_HILL_HOLD_EXTERN   HILL_HOLD_T hill_hold;

/*===== 函数定义 =======================*/
APP_HILL_HOLD_EXTERN   void Hill_Hold_Init(HILL_HOLD_T * hill_hold_handle);
APP_HILL_HOLD_EXTERN   void Hill_Hold_TimCnt(void);
APP_HILL_HOLD_EXTERN   void Hill_Hold_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif 



