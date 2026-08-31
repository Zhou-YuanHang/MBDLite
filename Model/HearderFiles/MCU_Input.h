/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MCU_Input.h
 *
 * Code generated for Simulink model 'MCU_Input'.
 *
 * Model version                  : 1.111
 * Simulink Coder version         : 9.8 (R2022b) 13-May-2022
 * C/C++ source code generated on : Thu Aug 27 15:53:40 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_MCU_Input_h_
#define RTW_HEADER_MCU_Input_h_
#ifndef MCU_Input_COMMON_INCLUDES_
#define MCU_Input_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* MCU_Input_COMMON_INCLUDES_ */

#include "MCU_Input_types.h"
#include "rtGetInf.h"
#include "rt_nonfinite.h"

/* Includes for objects with custom storage classes */
#include "MCU_Input_OutPorts.h"
#include "MCU_Input_Paras.h"
#include "MCU_Input_Signals.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<S42>/Debounce' */
typedef struct {
  uint8_T Cnt;                         /* '<S42>/Debounce' */
} DW_Debounce_MCU_Input_T;

/* Block signals (default storage) */
typedef struct {
  real32_T CosValue;                   /* '<S7>/EncCalibCal' */
  real32_T SinValue;                   /* '<S7>/EncCalibCal' */
  uint8_T IcOffsetEffectiveFlag;       /* '<S28>/IcOffsetCal' */
  uint8_T IcOffsetCalOverFlag;         /* '<S28>/IcOffsetCal' */
  uint8_T PowerOnIcRunOnceFlag;        /* '<S28>/IcOffsetCal' */
  uint8_T IbOffsetEffectiveFlag;       /* '<S28>/IbOffsetCal' */
  uint8_T IbOffsetCalOverFlag;         /* '<S28>/IbOffsetCal' */
  uint8_T PowerOnIbRunOnceFlag;        /* '<S28>/IbOffsetCal' */
  uint8_T IaOffsetEffectiveFlag;       /* '<S28>/IaOffsetCal' */
  uint8_T IaOffsetCalOverFlag;         /* '<S28>/IaOffsetCal' */
  uint8_T PowerOnIaRunOnceFlag;        /* '<S28>/IaOffsetCal' */
} B_MCU_Input_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real32_T UnitDelay1_DSTATE;          /* '<S8>/Unit Delay1' */
  real32_T SinAverage;                 /* '<S7>/EncCalibCal' */
  real32_T CosAverage;                 /* '<S7>/EncCalibCal' */
  real32_T CosAmplitudeInverse;        /* '<S7>/EncCalibCal' */
  real32_T SinAmplitudeInverse;        /* '<S7>/EncCalibCal' */
  real32_T CosAmplitude;               /* '<S7>/EncCalibCal' */
  real32_T SinAmplitude;               /* '<S7>/EncCalibCal' */
  real32_T OutPreSat;                  /* '<S8>/Chart' */
  real32_T Ui;                         /* '<S8>/Chart' */
  uint32_T IcSum;                      /* '<S28>/IcOffsetCal' */
  uint32_T IbSum;                      /* '<S28>/IbOffsetCal' */
  uint32_T IaSum;                      /* '<S28>/IaOffsetCal' */
  uint32_T CosSum;                     /* '<S7>/EncCalibCal' */
  uint32_T SinSum;                     /* '<S7>/EncCalibCal' */
  uint16_T UnitDelay_DSTATE;           /* '<S42>/Unit Delay' */
  uint16_T UnitDelay1_DSTATE_a;        /* '<S42>/Unit Delay1' */
  uint16_T UnitDelay2_DSTATE;          /* '<S42>/Unit Delay2' */
  uint16_T UnitDelay3_DSTATE;          /* '<S42>/Unit Delay3' */
  uint16_T UnitDelay4_DSTATE;          /* '<S42>/Unit Delay4' */
  uint16_T UnitDelay5_DSTATE;          /* '<S42>/Unit Delay5' */
  uint16_T UnitDelay6_DSTATE;          /* '<S42>/Unit Delay6' */
  uint16_T UnitDelay7_DSTATE;          /* '<S42>/Unit Delay7' */
  uint16_T UnitDelay8_DSTATE;          /* '<S42>/Unit Delay8' */
  uint16_T IcDelayCnt;                 /* '<S28>/IcOffsetCal' */
  uint16_T IcAvgCnt;                   /* '<S28>/IcOffsetCal' */
  uint16_T IbDelayCnt;                 /* '<S28>/IbOffsetCal' */
  uint16_T IbAvgCnt;                   /* '<S28>/IbOffsetCal' */
  uint16_T IaDelayCnt;                 /* '<S28>/IaOffsetCal' */
  uint16_T IaAvgCnt;                   /* '<S28>/IaOffsetCal' */
  uint16_T SinMax;                     /* '<S7>/Data Store Memory' */
  uint16_T CosMax;                     /* '<S7>/Data Store Memory5' */
  uint16_T SinMin;                     /* '<S7>/Data Store Memory6' */
  uint16_T CosMin;                     /* '<S7>/Data Store Memory7' */
  uint16_T Cnt;                        /* '<S7>/EncCalibCal' */
  uint8_T AceCalc;                     /* '<S20>/GetRotatePos' */
  uint8_T FirstCalOver;                /* '<S8>/Chart1' */
  DW_Debounce_MCU_Input_T sf_Debounce8;/* '<S42>/Debounce8' */
  DW_Debounce_MCU_Input_T sf_Debounce7;/* '<S42>/Debounce7' */
  DW_Debounce_MCU_Input_T sf_Debounce6;/* '<S42>/Debounce6' */
  DW_Debounce_MCU_Input_T sf_Debounce5;/* '<S42>/Debounce5' */
  DW_Debounce_MCU_Input_T sf_Debounce4;/* '<S42>/Debounce4' */
  DW_Debounce_MCU_Input_T sf_Debounce3;/* '<S42>/Debounce3' */
  DW_Debounce_MCU_Input_T sf_Debounce2;/* '<S42>/Debounce2' */
  DW_Debounce_MCU_Input_T sf_Debounce1;/* '<S42>/Debounce1' */
  DW_Debounce_MCU_Input_T sf_Debounce; /* '<S42>/Debounce' */
} DW_MCU_Input_T;

/* Invariant block signals (default storage) */
typedef struct {
  const uint16_T Rotate_Max_Pos;       /* '<S20>/Shift Arithmetic' */
  const uint16_T ShiftArithmetic1;     /* '<S20>/Shift Arithmetic1' */
  const int16_T Constant7;             /* '<S34>/Constant7' */
  const int16_T Rotate_Max_Border;     /* '<S20>/Data Type Conversion' */
} ConstB_MCU_Input_T;

/* Real-time Model Data Structure */
struct tag_RTM_MCU_Input_T {
  const char_T * volatile errorStatus;
};

/* Block signals (default storage) */
extern B_MCU_Input_T MCU_Input_B;

/* Block states (default storage) */
extern DW_MCU_Input_T MCU_Input_DW;
extern const ConstB_MCU_Input_T MCU_Input_ConstB;/* constant block i/o */

/* Model entry point functions */
extern void MCU_Input_initialize(void);
extern void MCU_Input_step(void);
extern void MCU_Input_terminate(void);

/* Real-time Model object */
extern RT_MODEL_MCU_Input_T *const MCU_Input_M;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'MCU_Input'
 * '<S1>'   : 'MCU_Input/Input'
 * '<S2>'   : 'MCU_Input/Input/Input_100us'
 * '<S3>'   : 'MCU_Input/Input/Input_10ms'
 * '<S4>'   : 'MCU_Input/Input/Input_100us/Encoder_100us'
 * '<S5>'   : 'MCU_Input/Input/Input_100us/Rotate_100us'
 * '<S6>'   : 'MCU_Input/Input/Input_100us/SelfCheck_100us'
 * '<S7>'   : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us'
 * '<S8>'   : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncAngleCal'
 * '<S9>'   : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncCalibCal'
 * '<S10>'  : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncAngleCal/Chart'
 * '<S11>'  : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncAngleCal/Chart1'
 * '<S12>'  : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncAngleCal/Compare To Constant'
 * '<S13>'  : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncAngleCal/Compare To Constant1'
 * '<S14>'  : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncAngleCal/Compare To Zero'
 * '<S15>'  : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncAngleCal/ErrOne'
 * '<S16>'  : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncAngleCal/ErrTwo'
 * '<S17>'  : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncAngleCal/Chart/Limitation'
 * '<S18>'  : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncCalibCal/AmpCos'
 * '<S19>'  : 'MCU_Input/Input/Input_100us/Encoder_100us/Encoder_100us/EncCalibCal/AmpSin'
 * '<S20>'  : 'MCU_Input/Input/Input_100us/Rotate_100us/RotateCalc'
 * '<S21>'  : 'MCU_Input/Input/Input_100us/Rotate_100us/RotateCalc/GetRotatePos'
 * '<S22>'  : 'MCU_Input/Input/Input_100us/Rotate_100us/RotateCalc/GetRotatePos/PosDirDispos'
 * '<S23>'  : 'MCU_Input/Input/Input_100us/Rotate_100us/RotateCalc/GetRotatePos/PosLimit'
 * '<S24>'  : 'MCU_Input/Input/Input_100us/Rotate_100us/RotateCalc/GetRotatePos/PosLimit/LimitChart'
 * '<S25>'  : 'MCU_Input/Input/Input_100us/SelfCheck_100us/Compare To Constant'
 * '<S26>'  : 'MCU_Input/Input/Input_100us/SelfCheck_100us/Compare To Constant2'
 * '<S27>'  : 'MCU_Input/Input/Input_100us/SelfCheck_100us/EnCal'
 * '<S28>'  : 'MCU_Input/Input/Input_100us/SelfCheck_100us/Subsystem'
 * '<S29>'  : 'MCU_Input/Input/Input_100us/SelfCheck_100us/EnCal/Compare To Constant1'
 * '<S30>'  : 'MCU_Input/Input/Input_100us/SelfCheck_100us/EnCal/Compare To Zero'
 * '<S31>'  : 'MCU_Input/Input/Input_100us/SelfCheck_100us/Subsystem/IaOffsetCal'
 * '<S32>'  : 'MCU_Input/Input/Input_100us/SelfCheck_100us/Subsystem/IbOffsetCal'
 * '<S33>'  : 'MCU_Input/Input/Input_100us/SelfCheck_100us/Subsystem/IcOffsetCal'
 * '<S34>'  : 'MCU_Input/Input/Input_10ms/ADC_10ms'
 * '<S35>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms'
 * '<S36>'  : 'MCU_Input/Input/Input_10ms/ADC_10ms/Compare To Constant'
 * '<S37>'  : 'MCU_Input/Input/Input_10ms/ADC_10ms/Compare To Constant1'
 * '<S38>'  : 'MCU_Input/Input/Input_10ms/ADC_10ms/GainInit'
 * '<S39>'  : 'MCU_Input/Input/Input_10ms/ADC_10ms/OffsetInit'
 * '<S40>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Compare To Constant'
 * '<S41>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read'
 * '<S42>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read/GPIO_Signal_filter'
 * '<S43>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read/GPIO_Signal_filter/Debounce'
 * '<S44>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read/GPIO_Signal_filter/Debounce1'
 * '<S45>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read/GPIO_Signal_filter/Debounce2'
 * '<S46>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read/GPIO_Signal_filter/Debounce3'
 * '<S47>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read/GPIO_Signal_filter/Debounce4'
 * '<S48>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read/GPIO_Signal_filter/Debounce5'
 * '<S49>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read/GPIO_Signal_filter/Debounce6'
 * '<S50>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read/GPIO_Signal_filter/Debounce7'
 * '<S51>'  : 'MCU_Input/Input/Input_10ms/GPIO_Get_10ms/Read/GPIO_Signal_filter/Debounce8'
 */
#endif                                 /* RTW_HEADER_MCU_Input_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
