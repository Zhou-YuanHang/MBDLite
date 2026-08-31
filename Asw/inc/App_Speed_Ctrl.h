#ifndef APP_SPEED_CTRL_H
#define APP_SPEED_CTRL_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
//转速环控制相关数据
typedef volatile struct
{
    float  SpeedCmd;               // 有符号转速指令
    float  SpeedCmdFilter;          // 滤波后转速指令

    float  mInverse_Max_Speed;

    float  Speed_Step_S;
    float  Speed_Step_B;
    float  Speed_Step;
    float  Spd_Step_Chang;
}SPEED_CTRL_STRUCT;


#ifdef  APP_SPEED_CTRL_C
#define APP_SPEED_CTRL_EXTERN
#else
#define APP_SPEED_CTRL_EXTERN  extern
#endif

APP_SPEED_CTRL_EXTERN SPEED_CTRL_STRUCT  		speed_ctrl;

/*===== 函数定义 =======================*/
APP_SPEED_CTRL_EXTERN void Speed_Ctrl_Init(SPEED_CTRL_STRUCT * spd_ctrl_handle);
APP_SPEED_CTRL_EXTERN void Speed_Cmd_Filter(void);			//转速指令滤波
APP_SPEED_CTRL_EXTERN void Speed_Loop_Calc(void);			//转速闭环计算

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*SPEED_CONTROL_H_*/
