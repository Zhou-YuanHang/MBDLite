#ifndef APP_CTRL_CMD_CALC_H
#define APP_CTRL_CMD_CALC_H

#ifdef __cplusplus
extern "C"
{
#endif

/*===== 宏定义 =======================*/
#define TWISTGRIP_HIGH 3.3f
#define TWISTGRIP_UP 1.1f
#define TWISTGRIP_VTH_HIGH 3.8f
#define TWISTGRIP_VTH_UP 0.5f

#define LSP_COEFF 0.60f
#define MSP_COEFF 0.80f
#define BACK_COEFF 0.30f

#define PTIME 500 // 5S

#define MOTORDIR 0   // 电机方向   1表示正装 0表示反装
#define UDC_SELECT 0 // 电压选择  0表示60v 1表示72v

    /*===== 变量定义 =======================*/

    typedef enum
    {
        R_GEAR = 0, ///< 倒档
        L_GEAR = 1, ///< 低速档
        M_GEAR = 2, ///< 中速档
        H_GEAR = 3, ///< 高速档
        P_GEAR = 4  ///< P档
    } USER_GEAR_STATE;
    typedef struct
    {
        Uint16 AntiTheftState;
        Uint16 RepairState;
        Uint16 ABSState;
        Uint16 HDCState;
        Uint16 CCSState;
        Uint16 SportState;
        Uint16 KGearState;
        Uint16 BackState;
        Uint16 BrakeState;
        float32 AdcSpeed; // 转把信号值，AD输入，0~4095
    } INPUT_STATE;

    typedef struct
    {

        Uint16 TGFlag;
        float32 Torque_Cmd;           // 请求扭矩
        float32 Gearwheel_TrqAdd;     // 靠齿扭矩
        Uint16 KGearFlag;             // 当前档位标志
        Uint16 AntiTheftFlag;
        Uint16 udc_lower_limit_start; // 欠压警告起始值
        Uint16 udc_lower_limit_stop;  // 欠压故障值
        Uint16 udc_up_limit_start;    // 过压警告起始值
        Uint16 udc_up_limit_stop;     // 过压故障值
        INPUT_STATE Input_State;
    } CTRL_CMD;

#ifdef  APP_CTRL_CMD_CALC_C
#define APP_CTRL_CMD_CALC_EXTERN
#else
#define APP_CTRL_CMD_CALC_EXTERN  extern
#endif

APP_CTRL_CMD_CALC_EXTERN CTRL_CMD CtrlCmd;

    /*===== 函数定义 =======================*/
    APP_CTRL_CMD_CALC_EXTERN void CtrlCmd_Init(CTRL_CMD *CtrlCmd_handle);
    APP_CTRL_CMD_CALC_EXTERN void CtrlCmd_Get_Input(void);
    APP_CTRL_CMD_CALC_EXTERN void CtrlCmd_Mode_Seclect(void);
    APP_CTRL_CMD_CALC_EXTERN void CtrlCmd_TwistGrip_Fault_Check(void);;
    APP_CTRL_CMD_CALC_EXTERN void CtrlCmd_Calc(void);
    APP_CTRL_CMD_CALC_EXTERN void CtrlCmd_Udc_Select(void);
    APP_CTRL_CMD_CALC_EXTERN void CtrlCmd_AntiTheft(void);
    APP_CTRL_CMD_CALC_EXTERN void CtrlCmd_HDC(void);
    APP_CTRL_CMD_CALC_EXTERN Uint16 CtrlCmd_Vehicle_Stable(Uint16 Speed);
    APP_CTRL_CMD_CALC_EXTERN void CtrlCmd_Trq_Calc(void);
    APP_CTRL_CMD_CALC_EXTERN Uint16 CtrlCmd_Button_Debouncing(Uint32 key);

#ifdef __cplusplus
}
#endif /* extern "C" */


#endif
