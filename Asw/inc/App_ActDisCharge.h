#ifndef APP_ACTDISCHARGE_H
#define APP_ACTDISCHARGE_H

#ifdef __cplusplus
extern "C" {

#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct {
    Uint16 ActDischgCmd; //主动放电命令
    Uint16 ActDischgStd; //主动放电状态
    Uint16 RelayState; //主继电器状态
    Uint16 DischgTim; //主动放电时间
    Uint16 OverTimFlag; //放电超时标志
    float DischgCur; //主动放电电流
} ACTDISCHARGE;

#ifdef APP_ACTDISCHARGE_C
#define APP_ACTDISCHARGE_EXTERN
#else
#define APP_ACTDISCHARGE_EXTERN  extern
#endif

APP_ACTDISCHARGE_EXTERN ACTDISCHARGE actdischarge;

/*===== 函数定义 =======================*/
APP_ACTDISCHARGE_EXTERN void ActDischarge_Init(ACTDISCHARGE *actdischarge_handle);

APP_ACTDISCHARGE_EXTERN void ActDisChgTimCnt(void);

APP_ACTDISCHARGE_EXTERN void ActDischarge_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif
