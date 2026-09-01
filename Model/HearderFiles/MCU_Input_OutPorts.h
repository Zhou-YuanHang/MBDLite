/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MCU_Input_OutPorts.h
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

#ifndef RTW_HEADER_MCU_Input_OutPorts_h_
#define RTW_HEADER_MCU_Input_OutPorts_h_
#include "rtwtypes.h"
#include "MCU_Input_types.h"

/* Exported data declaration */

/* Declaration for custom storage class: ExportToFile */
extern uint16_T EncCal_Angle;          /* '<Root>/EncCal_Angle' */
extern real32_T Input_Acc1Value;       /* '<Root>/Input_Acc1Value' */
extern real32_T Input_DecoupleUdc;     /* '<Root>/Input_DecoupleUdc' */
extern uint16_T Input_GpioABSSignal;   /* '<Root>/Input_Gpio_ABSSignal' */
extern uint16_T Input_GpioAntiTheftSignal;/* '<Root>/Input_Gpio_AntiTheftSignal' */
extern uint16_T Input_GpioBackSignal;  /* '<Root>/Input_Gpio_BackSignal' */
extern uint16_T Input_GpioBrakeSignal; /* '<Root>/Input_Gpio_BrakeSignal' */
extern uint16_T Input_GpioCCSSignal;   /* '<Root>/Input_Gpio_CCSSignal' */
extern uint16_T Input_GpioHDCSignal;   /* '<Root>/Input_Gpio_HDCSignal' */
extern uint16_T Input_GpioKGearSignal; /* '<Root>/Input_Gpio_KGearSignal' */
extern uint16_T Input_GpioRepairSignal;/* '<Root>/Input_Gpio_RepairSignal' */
extern uint16_T Input_GpioSportSignal; /* '<Root>/Input_Gpio_SportSignal' */
extern int16_T Input_IGBTTempValue;    /* '<Root>/Input_IGBTTempValue' */
extern int16_T Input_MotorTemp1Value;  /* '<Root>/Input_MotorTemp1Value' */
extern real32_T Input_SMOUdcPuBase;    /* '<Root>/Input_SMOUdcPuBase' */
extern int16_T Input_TempHS;           /* '<Root>/Input_TempHS' */
extern real32_T Input_UdcValue;        /* '<Root>/Input_UdcValue' */
extern int16_T Rotate_PosAce;          /* '<Root>/Rotate_PosAce' */
extern int16_T Rotate_PosDelt;         /* '<Root>/Rotate_PosDelt' */
extern int32_T Rotate_PosNew;          /* '<Root>/Rotate_PosNew' */
extern int32_T Rotate_PosStart;        /* '<Root>/Rotate_PosStart' */
extern uint8_T Rotate_Status;          /* '<Root>/Rotate_Status' */
extern real32_T SelfCheck_IaOffset;    /* '<Root>/SelfCheck_IaOffset' */
extern uint8_T SelfCheck_IaPhaseCurrOffsetFaultFlag;
                             /* '<Root>/SelfCheck_IaPhaseCurrOffsetFaultFlag' */
extern real32_T SelfCheck_IbOffset;    /* '<Root>/SelfCheck_IbOffset' */
extern uint8_T SelfCheck_IbPhaseCurrOffsetFaultFlag;
                             /* '<Root>/SelfCheck_IbPhaseCurrOffsetFaultFlag' */
extern real32_T SelfCheck_IcOffset;    /* '<Root>/SelfCheck_IcOffset' */
extern uint8_T SelfCheck_IcPhaseCurrOffsetFaultFlag;
                             /* '<Root>/SelfCheck_IcPhaseCurrOffsetFaultFlag' */
extern uint8_T SelfCheck_OffsetCalOverFlag;
                                      /* '<Root>/SelfCheck_OffsetCalOverFlag' */
extern uint8_T SelfCheck_PhaseCurrOffsetFaultFlag;
                               /* '<Root>/SelfCheck_PhaseCurrOffsetFaultFlag' */

#endif                                 /* RTW_HEADER_MCU_Input_OutPorts_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
