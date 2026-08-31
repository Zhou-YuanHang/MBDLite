#ifndef APP_TORQUE_CTRL_H
#define APP_TORQUE_CTRL_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef volatile struct
{
    float f32_External_Char_Torque;
    float f32_Fault_Limit_Coeff;
    float f32_Power_Limit_Torque;
    float f32_Torque_Limit_Value;
    float f32_Torque_Cmd_Limit;
    float f32_Torque_Cmd_SpeedLoop;
    float f32_Torque_Cmd_Filter;

    float f32_Torque_FeedBack;

    Uint16  u16_Torque_Dir;

    float filter_coeff;
    float mTr_ge_Filter;
    float mTr_el_Filter;
} TORQUE_CTRL_STRUCT;


#ifdef  APP_TORQUE_CTRL_C
#define APP_TORQUE_CTRL_EXTERN
#else
#define APP_TORQUE_CTRL_EXTERN  extern
#endif

APP_TORQUE_CTRL_EXTERN TORQUE_CTRL_STRUCT   torque_ctrl;             //扭矩结构体

/*===== 函数定义 =======================*/
APP_TORQUE_CTRL_EXTERN void Torque_Ctrl_Init(TORQUE_CTRL_STRUCT * mc_trq_handle);
APP_TORQUE_CTRL_EXTERN void External_Char_Calc(void);
APP_TORQUE_CTRL_EXTERN void Fault_Limit_Calc(void);
APP_TORQUE_CTRL_EXTERN void Power_Limit_Calc(void);
APP_TORQUE_CTRL_EXTERN void Max_Torque_Limit(void);
APP_TORQUE_CTRL_EXTERN void Torque_Filter_Calc(void);
APP_TORQUE_CTRL_EXTERN void Torque_Direction_Calc(void);
APP_TORQUE_CTRL_EXTERN void Torque_Feedback(void);
APP_TORQUE_CTRL_EXTERN void Torque_Skid_Limit(void);

#ifdef __cplusplus
}
#endif /* extern "C" */


#endif
