#ifndef ECUM_H
#define ECUM_H


#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/


#ifdef  ECUM_H_DEFINE
    #define ECUM_H_EXTERN
#else
    #define ECUM_H_EXTERN  extern
#endif

/*===== 变量定义 =======================*/

/*===== 函数定义 =======================*/
ECUM_H_EXTERN void ECUInit(void);
ECUM_H_EXTERN void WDT_PBCfgInit(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif

