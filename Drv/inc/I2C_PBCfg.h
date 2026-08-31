#ifndef _I2C_PBCFG_H_
#define _I2C_PBCFG_H_
#include "main.h"


#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/



#ifdef  I2C_PBCFG_DEFINE
    #define I2C_PBCFG_EXTERN
#else
    #define I2C_PBCFG_EXTERN  extern
#endif

		
		
/*===== 变量定义 =======================*/

		
		
/*===== 函数定义 =======================*/

I2C_PBCFG_EXTERN void I2C_InitCfg(void);
		
I2C_PBCFG_EXTERN void ReadAllReg(void);
#ifdef __cplusplus
}
#endif /* extern "C" */

#endif

