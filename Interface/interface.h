#ifndef _INTERFACE_H_
#define _INTERFACE_H_
#include "main.h"


#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/



#ifdef  INTERFACE_DEFINE
    #define INTERFACE_EXTERN
#else
    #define INTERFACE_EXTERN  extern
#endif

		
		
/*===== 变量定义 =======================*/

		
		
/*===== 函数定义 =======================*/
INTERFACE_EXTERN en_pin_state_t GPIOInput_DGI_SG1_b(void);
INTERFACE_EXTERN en_pin_state_t GPIOInput_DGI_DP_b(void);
INTERFACE_EXTERN en_pin_state_t GPIOInput_DGI_BKL_b(void);
INTERFACE_EXTERN uint16_t GPIOInput_DGI_OverCurrent_EMB_b(void);
INTERFACE_EXTERN en_pin_state_t GPIOInput_DGI_FD_b(void);
INTERFACE_EXTERN en_pin_state_t GPIOInput_DGI_XH_b(void);
INTERFACE_EXTERN en_pin_state_t GPIOInput_DGI_ABS_b(void);
INTERFACE_EXTERN en_pin_state_t GPIOInput_DGI_SG2_b(void);
INTERFACE_EXTERN en_pin_state_t GPIOInput_DGI_DC_b(void);
INTERFACE_EXTERN en_pin_state_t GPIOInput_DGI_DW_b(void);

//INTERFACE_EXTERN void GPIOOutput_DGO_PD_b(en_pin_state_t PState);		
INTERFACE_EXTERN void GPIOOutput_DGO_YXT_b(en_pin_state_t YXTState);
INTERFACE_EXTERN void GPIOOutput_DGO_ECPSC_b(en_pin_state_t PState);
INTERFACE_EXTERN void GPIOOutput_DGO_R_DE_b(en_pin_state_t PState);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif

