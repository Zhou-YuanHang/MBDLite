#ifndef APP_CTRL_TACTIC_H
#define APP_CTRL_TACTIC_H

#ifdef __cplusplus
extern "C"{
#endif

/*===== 宏定义 =======================*/
#define RUN 	1
#define STOP 	0

/*===== 变量定义 =======================*/
typedef enum
{
	POWER_ON = 0,
	STANDBY = 1,
	WORKING = 2,
	FAULT = 3,
	SHUTDOWN = 4
} MODE;

typedef enum
{
	cTorqueLoopMode   = 1 ,			//转矩闭环模式
	cSpeedLoopMode    = 2 ,			//转速闭环模式
	cCurrentLoopMode  = 3 ,			//电流闭环模式
	cVvvfOpenMode     = 4 , 		//开环VVVF模式
	cParaRecogMode    = 5 ,  		//参数辨识模式
	cSingleBoardMode  = 6 ,		//单板模式
	cAgeingMode       = 7 ,		//老化模式
	cNoneMode = 0
}WORK_MODE;

typedef volatile struct
{
    Uint16 u16_Work_State;    //当前模式
    Uint16 u16_Work_State_Before;
	Uint16 u16_Mode_Select;
	Uint16 u16_Mode_Select_Before;
    Uint16 u16_Igbt_Work_Flag;
    Uint16 u16_Core_Reset_Flag;
    Uint16 u16_Speed_Enable;
    Uint16 u16_Torque_Enable;
    Uint16 u16_CurrentEnable;
    Uint16 u16_TestBed_Work_Enable;
} WORK_STATE_STRUCT;

	typedef volatile struct
	{
		Uint16 runComd : 1;		 // 1:运行       其他:停机
		Uint16 disChargeCmd : 1; // 1:主动放电   其他:无主动放电
		Uint16 dirMode : 2;		 // 1:正转       2:反转
		Uint16 driveMode : 2;	 // 1:电动       2:发电
		Uint16 rsvd : 10;
		Uint16 Mode_Cmd;
		float Torque_Cmd; // 整车给定目标转矩，单位1Nm
		float Speed_Cmd;  // 一般CAN协议，整车转速指令均有有符号型，故此处作更改，单位Rpm
		float Current_Cmd;
		float Theta_Cmd;
		float Isd_Cmd;
		float Isq_Cmd;
		float Freq_Cmd;
	} WORK_CMD_STRUCT;


#ifdef  APP_CTRL_TACTIC_C
#define APP_CTRL_TACTIC_EXTERN
#else
#define APP_CTRL_TACTIC_EXTERN  extern
#endif


APP_CTRL_TACTIC_EXTERN WORK_STATE_STRUCT work_state;
APP_CTRL_TACTIC_EXTERN WORK_CMD_STRUCT work_cmd_vehicle;
APP_CTRL_TACTIC_EXTERN WORK_CMD_STRUCT work_cmd_testbed;
APP_CTRL_TACTIC_EXTERN WORK_CMD_STRUCT work_cmd_analog;
APP_CTRL_TACTIC_EXTERN WORK_CMD_STRUCT work_cmd_source;
APP_CTRL_TACTIC_EXTERN WORK_CMD_STRUCT work_cmd;
APP_CTRL_TACTIC_EXTERN WORK_CMD_STRUCT work_cmd_task;
APP_CTRL_TACTIC_EXTERN WORK_CMD_STRUCT work_cmd_core;

/*===== 函数定义 =======================*/
APP_CTRL_TACTIC_EXTERN void Work_State_Init(WORK_STATE_STRUCT * work_state_handle);
APP_CTRL_TACTIC_EXTERN void Work_Cmd_Init(WORK_CMD_STRUCT * work_cmd_handle);
APP_CTRL_TACTIC_EXTERN void Work_Cmd_Judge(void);
APP_CTRL_TACTIC_EXTERN void PowerOn_Manage(void);
APP_CTRL_TACTIC_EXTERN void StandBy_Manage(void);
APP_CTRL_TACTIC_EXTERN void Working_Manage(void);
APP_CTRL_TACTIC_EXTERN void Fault_Manage(void);
APP_CTRL_TACTIC_EXTERN void ShutDown_Manage(void);

#ifdef __cplusplus
}
#endif /* extern "C" */


#endif
