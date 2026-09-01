/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MCU_Input_private.h
 *
 * Code generated for Simulink model 'MCU_Input'.
 *
 * Model version                  : 1.117
 * Simulink Coder version         : 9.8 (R2022b) 13-May-2022
 * C/C++ source code generated on : Tue Sep  1 10:08:14 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_MCU_Input_private_h_
#define RTW_HEADER_MCU_Input_private_h_
#include "rtwtypes.h"
#include "MCU_Input.h"
#include "MCU_Input_types.h"

/* Includes for objects with custom storage classes */
#include "MCU_BSW_OutPorts.h"
#include "MCU_FOC_OutPorts.h"
#include "MCU_PWMPrdChg_OutPorts.h"
#include "MCU_SpeedCal_OutPorts.h"
#include "MCU_Stateflow_OutPorts.h"
#include "MCU_ParamCfg_Params.h"
#include "MCU_PublicParameter.h"

extern real32_T rt_atan2f_snf(real32_T u0, real32_T u1);
extern void MCU_Input_PosDirDispos(uint16_T rtu_dir, real_T rtu_pos, real_T
  rtu_max_pos, real_T *rty_tmpPos);
extern void MCU_Input_Debounce_Init(uint16_T *rty_Signal);
extern void MCU_Input_Debounce(boolean_T rtu_XORresult, uint16_T
  rtu_OriginalSignal, uint16_T *rty_Signal, DW_Debounce_MCU_Input_T *localDW);
extern void MCU_Input_EncAngleCal(void);
extern void MCU_Input_Encoder_100us_Init(void);
extern void MCU_Input_Encoder_100us(void);
extern void MCU_Input_Rotate_100us_Init(void);
extern void MCU_Input_Rotate_100us(void);
extern void MCU_Input_SelfCheck_100us(void);
extern void MCU_Input_ADC_10ms(void);
extern void MCU_Input_GPIO_Get_10ms_Init(void);
extern void MCU_Input_GPIO_Get_10ms(void);

#endif                                 /* RTW_HEADER_MCU_Input_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
