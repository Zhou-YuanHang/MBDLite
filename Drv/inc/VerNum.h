#ifndef VERNUM_H
#define VERNUM_H

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define MDK_YEAR ((((__DATE__[7] - '0')*10 + __DATE__[8] - '0')*10 \
                 +(__DATE__[9] - '0'))*10+(__DATE__[10] - '0'))               
#define MDK_MONTH get_month()            
#define MDK_DAY   ((__DATE__[4]==' ' ? 0 : __DATE__[4]-'0')*10 \
                    +(__DATE__[5] - '0'))
#define MDK_HOUR  ((__TIME__[0]-'0')*10 + __TIME__[1]-'0')
#define MDK_MIN   ((__TIME__[3]-'0')*10 + __TIME__[4]-'0')
#define MDK_SEC   ((__TIME__[6]-'0')*10 + __TIME__[7]-'0')



#ifdef  VERNUM_H_DEFINE
    #define VERNUM_H_EXTERN
#else
    #define VERNUM_H_EXTERN  extern
#endif

/*===== 变量定义 =======================*/

/*===== 函数定义 =======================*/
VERNUM_H_EXTERN float32_t NumTimer[6]; 
VERNUM_H_EXTERN uint64_t VerNum_BuildTimer(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif









