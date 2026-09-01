/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MCU_Input_Paras.h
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

#ifndef RTW_HEADER_MCU_Input_Paras_h_
#define RTW_HEADER_MCU_Input_Paras_h_
#include "rtwtypes.h"
#include "MCU_Input_types.h"

/* Exported data declaration */

// #pragram section "mcu_signal" 7200 257

/* Declaration for custom storage class: YS_SelectRAMPara */
extern const volatile uint16_T C_ADC_Acc1Offset_u16;/* Referenced by: '<S39>/Constant1' */
extern const volatile int16_T C_ADC_IGBTTable_i16[1024];
                         /* Referenced by: '<S34>/Direct Lookup Table (n-D)1' */
extern const volatile real32_T C_ADC_IGBTTempGain_f32;/* Referenced by: '<S38>/Constant9' */
extern const volatile uint16_T C_ADC_IGBTTempOffset_u16;/* Referenced by: '<S39>/Constant6' */
extern const volatile real32_T C_ADC_MotorTemp1Gain_f32;/* Referenced by: '<S38>/Constant8' */
extern const volatile uint16_T C_ADC_MotorTemp1Offset_u16;/* Referenced by: '<S39>/Constant2' */
extern const volatile int16_T C_ADC_MotorTempTable_i16[1024];
                         /* Referenced by: '<S34>/Direct Lookup Table (n-D)2' */
extern const volatile uint8_T C_Input_EncErr_u8;/* Referenced by: '<S8>/Constant' */
extern const volatile uint8_T C_Rotate_SetAngleFlg_u8;/* Referenced by: '<S20>/GetRotatePos' */
extern const volatile uint16_T C_Rotate_SetAngle_u16;/* Referenced by: '<S20>/GetRotatePos' */
extern const volatile uint16_T C_SelfCheck_AvgCntSet_u16;/* Referenced by: '<S6>/Constant1' */

/* 累加次数 */
extern const volatile uint16_T C_SelfCheck_DelayTimeSet_u16;/* Referenced by: '<S6>/Constant' */

/* 延迟DelayTimeSet个tick再做累加 */

// #pragram section
#endif                                 /* RTW_HEADER_MCU_Input_Paras_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
