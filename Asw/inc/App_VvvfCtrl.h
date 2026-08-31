#ifndef APP_VVVFCTRL_H
#define APP_VVVFCTRL_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct   //id预励磁模块
{
    float  Freq_Base;
    float  Freq_Max;
    float  Freq_Min;
    float  Freq_Cmd;

    float  VF_U_Max;
    float  VF_U_Min;

    float  K_VF_Factor;
    float  IQ_VF_U_Min;
    float  IQ_VF_F_Min;

    float  Vsd;
    float  Vsq;

    Uint16 Cnt;

}VVVF_CTRL_T;


#ifdef APP_VVVFCTRL_C
    #define  APP_VVVFCTRL_EXTERN
#else
    #define  APP_VVVFCTRL_EXTERN   extern
#endif

APP_VVVFCTRL_EXTERN   VVVF_CTRL_T    vvvf_ctrl;

/*===== 函数定义 =======================*/
APP_VVVFCTRL_EXTERN   void Vvvf_Ctrl_Init(VVVF_CTRL_T * vvvf_ctrl_handle);
APP_VVVFCTRL_EXTERN   void Vvvf_Ctrl(void);


#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /* APP_VVVFCTRL_H */
