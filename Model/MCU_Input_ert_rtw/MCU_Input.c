/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MCU_Input.c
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

#include "MCU_Input.h"
#include "rtwtypes.h"
#include "MCU_Input_private.h"
#include <math.h>
#include "rt_nonfinite.h"
#include "rt_defines.h"
#include "MCU_ParamCfg_Params.h"
#include "MCU_PublicParameter.h"
#include "MCU_Input_Paras.h"
#include "MCU_PWMPrdChg_OutPorts.h"
#include "MCU_Input_OutPorts.h"
#include "MCU_Input_Signals.h"
#include "MCU_BSW_OutPorts.h"
#include "MCU_Stateflow_OutPorts.h"
#include "MCU_SpeedCal_OutPorts.h"
#include "MCU_FOC_OutPorts.h"

/* Named constants for Chart: '<S7>/EncCalibCal' */
#define COMPENSATE                     ((uint16_T)2U)
#define NORMALIZE                      ((uint16_T)1U)

/* Named constants for Chart: '<S20>/GetRotatePos' */
#define ACE_CACL_DELAY                 ((uint8_T)5U)
#define GET_DATA                       ((uint8_T)2U)
#define START_SET                      ((uint8_T)1U)

/* Block signals (default storage) */
B_MCU_Input_T MCU_Input_B;

/* Block states (default storage) */
DW_MCU_Input_T MCU_Input_DW;

/* Real-time model */
static RT_MODEL_MCU_Input_T MCU_Input_M_;
RT_MODEL_MCU_Input_T *const MCU_Input_M = &MCU_Input_M_;

real32_T rt_atan2f_snf(real32_T u0, real32_T u1) {
    real32_T y;
    if (rtIsNaNF(u0) || rtIsNaNF(u1)) {
        y = (rtNaNF);
    } else if (rtIsInfF(u0) && rtIsInfF(u1)) {
        int32_T tmp;
        int32_T tmp_0;
        if (u0 > 0.0F) {
            tmp = 1;
        } else {
            tmp = -1;
        }

        if (u1 > 0.0F) {
            tmp_0 = 1;
        } else {
            tmp_0 = -1;
        }

        y = atan2f((real32_T) tmp, (real32_T) tmp_0);
    } else if (u1 == 0.0F) {
        if (u0 > 0.0F) {
            y = RT_PIF / 2.0F;
        } else if (u0 < 0.0F) {
            y = -(RT_PIF / 2.0F);
        } else {
            y = 0.0F;
        }
    } else {
        y = atan2f(u0, u1);
    }

    return y;
}

/* Output and update for atomic system: '<S7>/EncAngleCal' */
void MCU_Input_EncAngleCal(void) {
    real_T tmp;
    real32_T Up;
    real32_T rtb_CurrentAnglePu;
    real32_T rtb_Fix;
    real32_T rtb_Switch3;
    real32_T rtb_arm_sin_f32;

    /* Sum: '<S8>/Add' incorporates:
     *  Constant: '<S8>/Constant5'
     *  Constant: '<S8>/Constant6'
     */
    rtb_Fix = (real32_T) ParamCfg_MaxSpeed_i16 + 1000.0F;

    /* Chart: '<S8>/Chart1' incorporates:
     *  UnitDelay: '<S8>/Unit Delay1'
     */
    if (MCU_Input_DW.FirstCalOver == 0) {
        rtb_CurrentAnglePu = rt_atan2f_snf(MCU_Input_B.SinValue,
                                           MCU_Input_B.CosValue) / pi;
        MCU_Input_DW.FirstCalOver = 1U;
    } else {
        rtb_CurrentAnglePu = MCU_Input_DW.UnitDelay1_DSTATE;
    }

    /* End of Chart: '<S8>/Chart1' */

    /* Gain: '<S8>/Gain3' */
    rtb_Switch3 = 6.28318501F * rtb_CurrentAnglePu;

    /* CCaller: '<S8>/arm_sin_f32' */
    rtb_arm_sin_f32 = arm_sin_f32(rtb_Switch3);

    /* CCaller: '<S8>/arm_cos_f32' */
    rtb_Switch3 = arm_cos_f32(rtb_Switch3);

    /* Switch: '<S8>/Switch1' incorporates:
     *  Constant: '<S8>/Constant'
     *  Product: '<S15>/Product'
     *  Product: '<S15>/Product1'
     *  Product: '<S16>/Product'
     *  Product: '<S16>/Product1'
     *  Sum: '<S15>/Minus'
     *  Sum: '<S16>/Minus'
     */
    if (C_Input_EncErr_u8 != 0) {
        rtb_arm_sin_f32 = rtb_arm_sin_f32 * MCU_Input_B.SinValue - rtb_Switch3 *
                          MCU_Input_B.CosValue;
    } else {
        rtb_arm_sin_f32 = rtb_arm_sin_f32 * MCU_Input_B.CosValue -
                          MCU_Input_B.SinValue * rtb_Switch3;
    }

    /* End of Switch: '<S8>/Switch1' */

    /* Product: '<S8>/Product' incorporates:
     *  Constant: '<S8>/Constant1'
     *  Constant: '<S8>/Constant3'
     *  Inport: '<Root>/PWMPrdChg_Pwm_freq'
     *  Product: '<S8>/Divide'
     */
    rtb_Switch3 = 1.0F / (real32_T) PWMPrdChg_Pwm_freq * (real32_T)
                  ParamCfg_SmoPllKi_i16;

    /* Product: '<S8>/Divide1' incorporates:
     *  Constant: '<S8>/Constant5'
     */
    rtb_Fix /= (real32_T) ParamCfg_MaxSpeed_i16;

    /* Gain: '<S8>/Gain' incorporates:
     *  Constant: '<S8>/Constant2'
     *  Constant: '<S8>/Constant4'
     */
    Up = 0.001F * (real32_T) ParamCfg_SmoPllKp_i16 * (0.0F - rtb_arm_sin_f32);

    /* Gain: '<S8>/Gain1' incorporates:
     *  Constant: '<S8>/Constant4'
     */
    if ((MCU_Input_DW.OutPreSat <= rtb_Fix) && (MCU_Input_DW.OutPreSat >= -rtb_Fix)) {
        MCU_Input_DW.Ui += rtb_Switch3 * Up;
    } else if (MCU_Input_DW.OutPreSat > rtb_Fix) {
        if (0.0F - rtb_arm_sin_f32 < 0.0F) {
            MCU_Input_DW.Ui += rtb_Switch3 * Up;
        }
    } else if ((MCU_Input_DW.OutPreSat < -rtb_Fix) && (0.0F - rtb_arm_sin_f32 >
                                                       0.0F)) {
        MCU_Input_DW.Ui += rtb_Switch3 * Up;
    }

    MCU_Input_DW.OutPreSat = Up + MCU_Input_DW.Ui;

    /* Chart: '<S8>/Chart' incorporates:
     *  SubSystem: '<S10>/Limitation'
     */
    /* Switch: '<S17>/Switch' incorporates:
     *  Gain: '<S8>/Gain1'
     *  RelationalOperator: '<S17>/Relational Operator'
     *  RelationalOperator: '<S17>/Relational Operator1'
     *  Switch: '<S17>/Switch1'
     */
    if (MCU_Input_DW.OutPreSat > rtb_Fix) {
        tmp = rtb_Fix;
    } else if (MCU_Input_DW.OutPreSat < -rtb_Fix) {
        /* Switch: '<S17>/Switch1' incorporates:
         *  Gain: '<S8>/Gain1'
         */
        tmp = -rtb_Fix;
    } else {
        tmp = MCU_Input_DW.OutPreSat;
    }

    /* Sum: '<S8>/Add1' incorporates:
     *  Constant: '<S8>/Constant7'
     *  Constant: '<S8>/Constant8'
     *  Constant: '<S8>/Constant9'
     *  Inport: '<Root>/PWMPrdChg_Pwm_freq'
     *  Product: '<S8>/Divide2'
     *  Product: '<S8>/Divide3'
     *  Product: '<S8>/Product1'
     *  Switch: '<S17>/Switch'
     */
    rtb_Switch3 = (real32_T) ParamCfg_MaxSpeed_i16 * (real32_T) ParamCfg_MotorNp_i16
                  / 60.0F / (real32_T) PWMPrdChg_Pwm_freq * (real32_T) tmp + rtb_CurrentAnglePu;

    /* Sum: '<S8>/Minus1' incorporates:
     *  Rounding: '<S8>/Fix'
     */
    MCU_Input_DW.UnitDelay1_DSTATE = rtb_Switch3 - truncf(rtb_Switch3);

    /* Switch: '<S8>/Switch3' incorporates:
     *  Constant: '<S12>/Constant'
     *  Constant: '<S13>/Constant'
     *  Constant: '<S8>/Constant11'
     *  RelationalOperator: '<S12>/Compare'
     *  RelationalOperator: '<S13>/Compare'
     *  Sum: '<S8>/Minus'
     *  Switch: '<S8>/Switch4'
     */
    if (rtb_CurrentAnglePu > 1.0F) {
        rtb_CurrentAnglePu--;
    } else if (rtb_CurrentAnglePu < 0.0F) {
        /* Switch: '<S8>/Switch4' incorporates:
         *  Constant: '<S8>/Constant12'
         *  Sum: '<S8>/Add3'
         */
        rtb_CurrentAnglePu++;
    }

    /* Gain: '<S8>/Gain2' incorporates:
     *  Switch: '<S8>/Switch3'
     */
    rtb_CurrentAnglePu = floorf(4095.0F * rtb_CurrentAnglePu);
    if (rtIsNaNF(rtb_CurrentAnglePu) || rtIsInfF(rtb_CurrentAnglePu)) {
        rtb_CurrentAnglePu = 0.0F;
    } else {
        rtb_CurrentAnglePu = fmodf(rtb_CurrentAnglePu, 65536.0F);
    }

    /* Outport: '<Root>/EncCal_Angle' incorporates:
     *  Gain: '<S8>/Gain2'
     */
    EncCal_Angle = (uint16_T) (rtb_CurrentAnglePu < 0.0F
                                   ? (int32_T) (uint16_T)
                                   -(int16_T) (uint16_T) -rtb_CurrentAnglePu
                                   : (int32_T) (uint16_T)
                                   rtb_CurrentAnglePu);

    /* Switch: '<S8>/Switch2' incorporates:
     *  Constant: '<S14>/Constant'
     *  RelationalOperator: '<S14>/Compare'
     */
    if (MCU_Input_DW.UnitDelay1_DSTATE < 0.0F) {
        /* Sum: '<S8>/Minus1' incorporates:
         *  Constant: '<S8>/Constant10'
         *  Sum: '<S8>/Add2'
         *  UnitDelay: '<S8>/Unit Delay1'
         */
        MCU_Input_DW.UnitDelay1_DSTATE++;
    }

    /* End of Switch: '<S8>/Switch2' */
}

/* System initialize for atomic system: '<S2>/Encoder_100us' */
void MCU_Input_Encoder_100us_Init(void) {
    /* Start for Sum: '<S19>/Minus' incorporates:
     *  DataStoreMemory: '<S7>/Data Store Memory'
     */
    MCU_Input_DW.SinMax = 2048U;

    /* Start for DataStoreMemory: '<S7>/Data Store Memory1' */
    SinAvg = ParamCfg_SinAvg_i16;

    /* Start for DataStoreMemory: '<S7>/Data Store Memory2' */
    SinAmp = ParamCfg_SinAmp_i16;

    /* Start for DataStoreMemory: '<S7>/Data Store Memory3' */
    CosAvg = ParamCfg_CosAvg_i16;

    /* Start for DataStoreMemory: '<S7>/Data Store Memory4' */
    CosAmp = ParamCfg_CosAmp_i16;

    /* Start for Sum: '<S18>/Minus' incorporates:
     *  DataStoreMemory: '<S7>/Data Store Memory5'
     */
    MCU_Input_DW.CosMax = 2048U;

    /* Start for Switch: '<S19>/Switch1' incorporates:
     *  DataStoreMemory: '<S7>/Data Store Memory6'
     */
    MCU_Input_DW.SinMin = 2048U;

    /* Start for Switch: '<S18>/Switch1' incorporates:
     *  DataStoreMemory: '<S7>/Data Store Memory7'
     */
    MCU_Input_DW.CosMin = 2048U;

    /* SystemInitialize for Chart: '<S7>/EncCalibCal' */
    MCU_Input_B.CosValue = 1.0F;
}

/* Output and update for atomic system: '<S2>/Encoder_100us' */
void MCU_Input_Encoder_100us(void) {
    /* Chart: '<S7>/EncCalibCal' incorporates:
     *  Constant: '<S4>/Constant'
     *  Constant: '<S4>/Constant1'
     *  DataTypeConversion: '<S7>/Data Type Conversion'
     *  DataTypeConversion: '<S7>/Data Type Conversion1'
     *  Gain: '<S18>/Gain'
     *  Gain: '<S19>/Gain'
     *  Inport: '<Root>/BSW_CosDigitalValue'
     *  Inport: '<Root>/BSW_SinDigitalValue'
     *  Sum: '<S18>/Minus'
     *  Sum: '<S19>/Minus'
     */
    if ((uint16_T) ParamCfg_Stage_i16 == NORMALIZE) {
        if (MCU_Input_DW.Cnt < (uint16_T) ParamCfg_AvgCnt_i16) {
            int32_T tmp;
            uint32_T qY;

            /* Outputs for Function Call SubSystem: '<S9>/AmpSin' */
            /* Switch: '<S19>/Switch' incorporates:
             *  DataStoreRead: '<S19>/Data Store Read1'
             *  RelationalOperator: '<S19>/Relational Operator'
             */
            if (BSW_SinDigitalValue > MCU_Input_DW.SinMax) {
                /* Sum: '<S19>/Minus' */
                MCU_Input_DW.SinMax = BSW_SinDigitalValue;
            }

            /* End of Switch: '<S19>/Switch' */

            /* Switch: '<S19>/Switch1' incorporates:
             *  DataStoreRead: '<S19>/Data Store Read'
             *  RelationalOperator: '<S19>/Relational Operator1'
             */
            if (BSW_SinDigitalValue < MCU_Input_DW.SinMin) {
                /* Switch: '<S19>/Switch1' */
                MCU_Input_DW.SinMin = BSW_SinDigitalValue;
            }

            /* End of Switch: '<S19>/Switch1' */
            MCU_Input_DW.SinAmplitude = (real32_T) (uint16_T) (MCU_Input_DW.SinMax -
                                                               MCU_Input_DW.SinMin) * 0.5F;

            /* End of Outputs for SubSystem: '<S9>/AmpSin' */

            /* Outputs for Function Call SubSystem: '<S9>/AmpCos' */
            /* Switch: '<S18>/Switch' incorporates:
             *  DataStoreRead: '<S18>/Data Store Read1'
             *  Gain: '<S19>/Gain'
             *  RelationalOperator: '<S18>/Relational Operator'
             *  Sum: '<S19>/Minus'
             */
            /* 求最大最小值和幅值 */
            if (BSW_CosDigitalValue > MCU_Input_DW.CosMax) {
                /* Sum: '<S18>/Minus' */
                MCU_Input_DW.CosMax = BSW_CosDigitalValue;
            }

            /* End of Switch: '<S18>/Switch' */

            /* Switch: '<S18>/Switch1' incorporates:
             *  DataStoreRead: '<S18>/Data Store Read'
             *  RelationalOperator: '<S18>/Relational Operator1'
             */
            if (BSW_CosDigitalValue < MCU_Input_DW.CosMin) {
                /* Switch: '<S18>/Switch1' */
                MCU_Input_DW.CosMin = BSW_CosDigitalValue;
            }

            /* End of Switch: '<S18>/Switch1' */
            MCU_Input_DW.CosAmplitude = (real32_T) (uint16_T) (MCU_Input_DW.CosMax -
                                                               MCU_Input_DW.CosMin) * 0.5F;

            /* End of Outputs for SubSystem: '<S9>/AmpCos' */
            /* SinAmp = SinAmplitude;
               CosAmp = CosAmplitude; */
            qY = MCU_Input_DW.SinSum + /*MW:OvSatOk*/ BSW_SinDigitalValue;
            if (qY < MCU_Input_DW.SinSum) {
                qY = MAX_uint32_T;
            }

            MCU_Input_DW.SinSum = qY;
            qY = MCU_Input_DW.CosSum + /*MW:OvSatOk*/ BSW_CosDigitalValue;
            if (qY < MCU_Input_DW.CosSum) {
                qY = MAX_uint32_T;
            }

            MCU_Input_DW.CosSum = qY;
            tmp = MCU_Input_DW.Cnt + 1;
            if (MCU_Input_DW.Cnt + 1 > 65535) {
                tmp = 65535;
            }

            MCU_Input_DW.Cnt = (uint16_T) tmp;
        } else if (MCU_Input_DW.Cnt == (uint16_T) ParamCfg_AvgCnt_i16) {
            int32_T tmp;
            real32_T tmp_0;
            uint32_T qY;

            /* 求均值 */
            if (MCU_Input_DW.Cnt == 0U) {
                qY = MAX_uint32_T;

                /* Divide by zero handler */
            } else {
                qY = MCU_Input_DW.SinSum / MCU_Input_DW.Cnt;
            }

            MCU_Input_DW.SinAverage = (real32_T) qY;
            if (MCU_Input_DW.Cnt == 0U) {
                qY = MAX_uint32_T;

                /* Divide by zero handler */
            } else {
                qY = MCU_Input_DW.CosSum / MCU_Input_DW.Cnt;
            }

            MCU_Input_DW.CosAverage = (real32_T) qY;

            /* 求幅值倒数 */
            MCU_Input_DW.SinAmplitudeInverse = 1.0F / MCU_Input_DW.SinAmplitude;
            MCU_Input_DW.CosAmplitudeInverse = 1.0F / MCU_Input_DW.CosAmplitude;

            /* 更新参数，放大十倍写回 */
            tmp_0 = MCU_Input_DW.SinAverage * 10.0F;
            if (tmp_0 < 32768.0F) {
                if (tmp_0 >= -32768.0F) {
                    SinAvg = (int16_T) tmp_0;
                } else {
                    SinAvg = MIN_int16_T;
                }
            } else {
                SinAvg = MAX_int16_T;
            }

            tmp_0 = MCU_Input_DW.CosAverage * 10.0F;
            if (tmp_0 < 32768.0F) {
                if (tmp_0 >= -32768.0F) {
                    CosAvg = (int16_T) tmp_0;
                } else {
                    CosAvg = MIN_int16_T;
                }
            } else {
                CosAvg = MAX_int16_T;
            }

            tmp_0 = MCU_Input_DW.SinAmplitude * 10.0F;
            if (tmp_0 < 32768.0F) {
                if (tmp_0 >= -32768.0F) {
                    SinAmp = (int16_T) tmp_0;
                } else {
                    SinAmp = MIN_int16_T;
                }
            } else {
                SinAmp = MAX_int16_T;
            }

            tmp_0 = MCU_Input_DW.CosAmplitude * 10.0F;
            if (tmp_0 < 32768.0F) {
                if (tmp_0 >= -32768.0F) {
                    CosAmp = (int16_T) tmp_0;
                } else {
                    CosAmp = MIN_int16_T;
                }
            } else {
                CosAmp = MAX_int16_T;
            }

            tmp = MCU_Input_DW.Cnt + 1;
            if (MCU_Input_DW.Cnt + 1 > 65535) {
                tmp = 65535;
            }

            MCU_Input_DW.Cnt = (uint16_T) tmp;
        }
    } else if ((uint16_T) ParamCfg_Stage_i16 == COMPENSATE) {
        MCU_Input_DW.SinAverage = (real32_T) ((real_T) SinAvg * 0.1);
        MCU_Input_DW.CosAverage = (real32_T) ((real_T) CosAvg * 0.1);
        MCU_Input_DW.SinAmplitudeInverse = (real32_T) (1.0 / ((real_T) SinAmp * 0.1));
        MCU_Input_DW.CosAmplitudeInverse = (real32_T) (1.0 / ((real_T) CosAmp * 0.1));
    } else {
        /* 结束 */
        MCU_Input_DW.Cnt = 0U;
        MCU_Input_DW.SinSum = 0U;
        MCU_Input_DW.CosSum = 0U;
        MCU_Input_DW.SinAverage = (real32_T) SinAvg * 0.1f;
        MCU_Input_DW.CosAverage = (real32_T) CosAvg * 0.1f;
        MCU_Input_DW.SinAmplitudeInverse = (real32_T) (1.0 / ((real_T) SinAmp * 0.1));
        MCU_Input_DW.CosAmplitudeInverse = (real32_T) (1.0 / ((real_T) CosAmp * 0.1));

        /* Sum: '<S19>/Minus' */
        MCU_Input_DW.SinMax = 2048U;

        /* Sum: '<S18>/Minus' */
        MCU_Input_DW.CosMax = 2048U;

        /* Switch: '<S19>/Switch1' */
        MCU_Input_DW.SinMin = 2048U;

        /* Switch: '<S18>/Switch1' */
        MCU_Input_DW.CosMin = 2048U;
    }

    MCU_Input_B.SinValue = ((real32_T) BSW_SinDigitalValue -
                            MCU_Input_DW.SinAverage) * MCU_Input_DW.SinAmplitudeInverse;
    MCU_Input_B.CosValue = ((real32_T) BSW_CosDigitalValue -
                            MCU_Input_DW.CosAverage) * MCU_Input_DW.CosAmplitudeInverse;

    /* End of Chart: '<S7>/EncCalibCal' */

    /* Outputs for Atomic SubSystem: '<S7>/EncAngleCal' */
    MCU_Input_EncAngleCal();

    /* End of Outputs for SubSystem: '<S7>/EncAngleCal' */
}

/* Output and update for function-call system: '<S21>/PosDirDispos' */
void MCU_Input_PosDirDispos(uint16_T rtu_dir, real_T rtu_pos, real_T rtu_max_pos,
                            real_T *rty_tmpPos) {
    /* Switch: '<S22>/Switch' incorporates:
     *  Sum: '<S22>/Minus'
     */
    if (rtu_dir != 0) {
        *rty_tmpPos = rtu_pos;
    } else {
        real_T tmp;

        /* Sum: '<S22>/Minus' */
        tmp = floor(rtu_max_pos - rtu_pos);
        if (rtIsNaN(tmp) || rtIsInf(tmp)) {
            tmp = 0.0;
        } else {
            tmp = fmod(tmp, 65536.0);
        }

        *rty_tmpPos = tmp < 0.0 ? (int32_T) (int16_T) -(int16_T) (uint16_T) -tmp : (int32_T) (int16_T) (uint16_T) tmp;
    }

    /* End of Switch: '<S22>/Switch' */
}

/* System initialize for atomic system: '<S2>/Rotate_100us' */
void MCU_Input_Rotate_100us_Init(void) {
    /* SystemInitialize for Outport: '<Root>/Rotate_Status' incorporates:
     *  Chart: '<S20>/GetRotatePos'
     */
    Rotate_Status = 1U;
}

/* Output and update for atomic system: '<S2>/Rotate_100us' */
void MCU_Input_Rotate_100us(void) {
    real_T Switch;

    /* Chart: '<S20>/GetRotatePos' incorporates:
     *  Outport: '<Root>/EncCal_Angle'
     *  Outport: '<Root>/Rotate_PosDelt'
     *  Outport: '<Root>/Rotate_PosNew'
     *  Outport: '<Root>/Rotate_Status'
     *  Outport: '<Root>/SelfCheck_OffsetCalOverFlg'
     */
    if (SelfCheck_OffsetCalOverFlg != 1) {
        /* Outport: '<Root>/Rotate_PosDelt' */
        Rotate_PosDelt = 0;

        /* Outport: '<Root>/Rotate_PosAce' */
        Rotate_PosAce = 0;

        /* Outport: '<Root>/Rotate_Status' */
        Rotate_Status = START_SET;
    } else if (Rotate_Status == START_SET) {
        int16_T PosDeltOld;
        PosDeltOld = ParamCfg_RotateDir_i16;
        if (ParamCfg_RotateDir_i16 < 0) {
            PosDeltOld = 0;
        }

        /* Outputs for Function Call SubSystem: '<S21>/PosDirDispos' */
        MCU_Input_PosDirDispos((uint16_T) PosDeltOld, (real_T) EncCal_Angle, (real_T)
                               MCU_Input_ConstB.Rotate_Max_Pos, &Switch);

        /* End of Outputs for SubSystem: '<S21>/PosDirDispos' */
        if (Switch < 2.147483648E+9) {
            if (Switch >= -2.147483648E+9) {
                /* Outport: '<Root>/Rotate_PosStart' */
                Rotate_PosStart = (int32_T) Switch;
            } else {
                /* Outport: '<Root>/Rotate_PosStart' */
                Rotate_PosStart = MIN_int32_T;
            }
        } else {
            /* Outport: '<Root>/Rotate_PosStart' */
            Rotate_PosStart = MAX_int32_T;
        }

        /* Outport: '<Root>/Rotate_PosNew' incorporates:
         *  Outport: '<Root>/EncCal_Angle'
         *  Outport: '<Root>/Rotate_PosStart'
         */
        Rotate_PosNew = Rotate_PosStart;

        /* Outport: '<Root>/Rotate_Status' */
        Rotate_Status = GET_DATA;
    } else if (Rotate_Status == GET_DATA) {
        int32_T PosOld;
        int16_T PosDeltOld;
        PosOld = Rotate_PosNew;
        PosDeltOld = ParamCfg_RotateDir_i16;
        if (ParamCfg_RotateDir_i16 < 0) {
            PosDeltOld = 0;
        }

        /* Outputs for Function Call SubSystem: '<S21>/PosDirDispos' */
        MCU_Input_PosDirDispos((uint16_T) PosDeltOld, (real_T) EncCal_Angle, (real_T)
                               MCU_Input_ConstB.Rotate_Max_Pos, &Switch);

        /* End of Outputs for SubSystem: '<S21>/PosDirDispos' */
        if (Switch < 2.147483648E+9) {
            if (Switch >= -2.147483648E+9) {
                Rotate_PosNew = (int32_T) Switch;
            } else {
                Rotate_PosNew = MIN_int32_T;
            }
        } else {
            Rotate_PosNew = MAX_int32_T;
        }

        if (Rotate_PosNew > 32767) {
            Rotate_PosNew = 32767;
        } else if (Rotate_PosNew < -32768) {
            Rotate_PosNew = -32768;
        }

        /* Outputs for Function Call SubSystem: '<S21>/PosLimit' */
        /* Chart: '<S23>/LimitChart' incorporates:
         *  Outport: '<Root>/EncCal_Angle'
         *  Outport: '<Root>/Rotate_PosNew'
         */
        if ((int16_T) Rotate_PosNew > MCU_Input_ConstB.Rotate_Max_Pos) {
            Rotate_PosNew = (int16_T) Rotate_PosNew - MCU_Input_ConstB.Rotate_Max_Pos;
            if (Rotate_PosNew < -32768) {
                Rotate_PosNew = -32768;
            }
        } else if ((int16_T) Rotate_PosNew < 0) {
            Rotate_PosNew = (int16_T) Rotate_PosNew + MCU_Input_ConstB.Rotate_Max_Pos;
            if (Rotate_PosNew > 32767) {
                Rotate_PosNew = 32767;
            }
        } else {
            Rotate_PosNew = (int16_T) Rotate_PosNew;
        }

        /* End of Chart: '<S23>/LimitChart' */
        /* End of Outputs for SubSystem: '<S21>/PosLimit' */
        PosDeltOld = Rotate_PosDelt;
        if ((Rotate_PosNew >= 0) && (PosOld < Rotate_PosNew - MAX_int32_T)) {
            PosOld = MAX_int32_T;
        } else if ((Rotate_PosNew < 0) && (PosOld > Rotate_PosNew - MIN_int32_T)) {
            PosOld = MIN_int32_T;
        } else {
            PosOld = Rotate_PosNew - PosOld;
        }

        if (PosOld > 32767) {
            PosOld = 32767;
        } else if (PosOld < -32768) {
            PosOld = -32768;
        }

        /* Outport: '<Root>/Rotate_PosDelt' incorporates:
         *  Outport: '<Root>/Rotate_PosNew'
         */
        Rotate_PosDelt = (int16_T) PosOld;
        if (Rotate_PosDelt > MCU_Input_ConstB.Rotate_Max_Border) {
            PosOld = Rotate_PosDelt - MCU_Input_ConstB.Rotate_Max_Pos;
            if (PosOld < -32768) {
                PosOld = -32768;
            }

            Rotate_PosDelt = (int16_T) PosOld;
        } else if (Rotate_PosDelt < -MCU_Input_ConstB.Rotate_Max_Border) {
            PosOld = Rotate_PosDelt + MCU_Input_ConstB.Rotate_Max_Pos;
            if (PosOld > 32767) {
                PosOld = 32767;
            }

            Rotate_PosDelt = (int16_T) PosOld;
        }

        if (MCU_Input_DW.AceCalc < ACE_CACL_DELAY) {
            MCU_Input_DW.AceCalc++;
        } else {
            PosOld = Rotate_PosDelt - PosDeltOld;
            if (PosOld > 32767) {
                PosOld = 32767;
            } else if (PosOld < -32768) {
                PosOld = -32768;
            }

            /* Outport: '<Root>/Rotate_PosAce' */
            Rotate_PosAce = (int16_T) PosOld;
        }
    } else {
        /* Outport: '<Root>/Rotate_Status' */
        Rotate_Status = START_SET;
    }

    /* End of Chart: '<S20>/GetRotatePos' */
}

/* Output and update for atomic system: '<S2>/SelfCheck_100us' */
void MCU_Input_SelfCheck_100us(void) {
    uint32_T qY;
    uint8_T rtb_Compare_e;
    uint8_T rtb_Compare_fv;
    boolean_T guard1;
    boolean_T guard2;
    boolean_T rtb_LogicalOperator;

    /* RelationalOperator: '<S25>/Compare' incorporates:
     *  Constant: '<S25>/Constant'
     *  Inport: '<Root>/Stateflow_WorkState'
     */
    rtb_Compare_e = (uint8_T) (Stateflow_WorkState == POWER_ON);

    /* RelationalOperator: '<S26>/Compare' incorporates:
     *  Constant: '<S26>/Constant'
     *  Inport: '<Root>/Stateflow_WorkState'
     */
    rtb_Compare_fv = (uint8_T) (Stateflow_WorkState == STANDBY);

    /* RelationalOperator: '<S29>/Compare' incorporates:
     *  Constant: '<S29>/Constant'
     *  Inport: '<Root>/SpeedCal_Speed20msABS'
     */
    M_Selfcheck_SpeedEnFlg_u8 = (uint8_T) (SpeedCal_Speed20msABS < 50.0F);

    /* RelationalOperator: '<S30>/Compare' incorporates:
     *  Constant: '<S30>/Constant'
     *  Inport: '<Root>/FOC_IgbtWorkFlag'
     */
    M_Selfcheck_IgbtWorkEnFlg_u8 = (uint8_T) (FOC_IgbtWorkFlag == 0);

    /* Logic: '<S27>/Logical Operator' */
    rtb_LogicalOperator = ((M_Selfcheck_SpeedEnFlg_u8 != 0) &&
                           (M_Selfcheck_IgbtWorkEnFlg_u8 != 0));

    /* Chart: '<S28>/IaOffsetCal' incorporates:
     *  Constant: '<S6>/Constant1'
     *  Constant: '<S6>/Constant2'
     *  Constant: '<S6>/Constant3'
     *  Inport: '<Root>/BSW_IaDigitalValue'
     *  Outport: '<Root>/SelfCheck_IaOffset'
     */
    if (ParamCfg_SampleMode_i16 != BC_SAMPLE) {
        guard1 = false;
        guard2 = false;
        if ((rtb_Compare_e == 1) && (MCU_Input_B.PowerOnIaRunOnceFlag == 0)) {
            if (MCU_Input_DW.IaDelayCnt < C_SelfCheck_DelayTimeSet_u16) {
                MCU_Input_DW.IaDelayCnt++;
                guard1 = true;
            } else {
                guard2 = true;
            }
        } else if ((rtb_Compare_fv == 1) && rtb_LogicalOperator) {
            guard2 = true;
        }

        if (guard2) {
            if (MCU_Input_DW.IaAvgCnt < C_SelfCheck_AvgCntSet_u16) {
                MCU_Input_DW.IaAvgCnt++;
                qY = MCU_Input_DW.IaSum + /*MW:OvSatOk*/ BSW_IaDigitalValue;
                if (qY < MCU_Input_DW.IaSum) {
                    qY = MAX_uint32_T;
                }

                MCU_Input_DW.IaSum = qY;
            } else {
                if (C_SelfCheck_AvgCntSet_u16 == 0U) {
                    qY = MAX_uint32_T;

                    /* Divide by zero handler */
                } else {
                    qY = MCU_Input_DW.IaSum / C_SelfCheck_AvgCntSet_u16;
                }

                /* Outport: '<Root>/SelfCheck_IaOffset' incorporates:
                 *  Constant: '<S6>/Constant1'
                 */
                SelfCheck_IaOffset = (real32_T) qY;
                if ((SelfCheck_IaOffset > ParamCfg_IaUpLimt_i16) || (SelfCheck_IaOffset <
                                                                     ParamCfg_IaDownLimt_i16)) {
                    MCU_Input_B.IaOffsetEffectiveFlag = 0U;
                    MCU_Input_B.IaOffsetCalOverFlag = 1U;
                    if (rtb_Compare_e == 1) {
                        MCU_Input_B.PowerOnIaRunOnceFlag = 1U;
                    }
                } else {
                    MCU_Input_B.IaOffsetEffectiveFlag = 1U;
                    MCU_Input_B.IaOffsetCalOverFlag = 1U;
                    if (rtb_Compare_e == 1) {
                        MCU_Input_B.PowerOnIaRunOnceFlag = 1U;
                    }
                }

                guard1 = true;
            }
        }

        if (guard1) {
            MCU_Input_DW.IaAvgCnt = 0U;
            MCU_Input_DW.IaSum = 0U;
        }
    } else {
        MCU_Input_B.IaOffsetCalOverFlag = 2U;

        /* 2表示跳过此相零漂检测 */
        MCU_Input_B.IaOffsetEffectiveFlag = 1U;
        MCU_Input_B.PowerOnIaRunOnceFlag = 1U;
        MCU_Input_DW.IaSum = 0U;
        MCU_Input_DW.IaAvgCnt = 0U;
    }

    /* End of Chart: '<S28>/IaOffsetCal' */

    /* Chart: '<S28>/IbOffsetCal' incorporates:
     *  Constant: '<S6>/Constant1'
     *  Constant: '<S6>/Constant5'
     *  Constant: '<S6>/Constant6'
     *  Inport: '<Root>/BSW_IbDigitalValue'
     *  Outport: '<Root>/SelfCheck_IbOffset'
     */
    if (ParamCfg_SampleMode_i16 != AC_SAMPLE) {
        guard1 = false;
        guard2 = false;
        if ((rtb_Compare_e == 1) && (MCU_Input_B.PowerOnIbRunOnceFlag == 0)) {
            if (MCU_Input_DW.IbDelayCnt < C_SelfCheck_DelayTimeSet_u16) {
                MCU_Input_DW.IbDelayCnt++;
                guard1 = true;
            } else {
                guard2 = true;
            }
        } else if ((rtb_Compare_fv == 1) && rtb_LogicalOperator) {
            guard2 = true;
        }

        if (guard2) {
            if (MCU_Input_DW.IbAvgCnt < C_SelfCheck_AvgCntSet_u16) {
                MCU_Input_DW.IbAvgCnt++;
                qY = MCU_Input_DW.IbSum + /*MW:OvSatOk*/ BSW_IbDigitalValue;
                if (qY < MCU_Input_DW.IbSum) {
                    qY = MAX_uint32_T;
                }

                MCU_Input_DW.IbSum = qY;
            } else {
                if (C_SelfCheck_AvgCntSet_u16 == 0U) {
                    qY = MAX_uint32_T;

                    /* Divide by zero handler */
                } else {
                    qY = MCU_Input_DW.IbSum / C_SelfCheck_AvgCntSet_u16;
                }

                /* Outport: '<Root>/SelfCheck_IbOffset' incorporates:
                 *  Constant: '<S6>/Constant1'
                 */
                SelfCheck_IbOffset = (real32_T) qY;
                if ((SelfCheck_IbOffset > ParamCfg_IbUpLimt_i16) || (SelfCheck_IbOffset <
                                                                     ParamCfg_IbDownLimt_i16)) {
                    MCU_Input_B.IbOffsetEffectiveFlag = 0U;
                    MCU_Input_B.IbOffsetCalOverFlag = 1U;
                    if (rtb_Compare_e == 1) {
                        MCU_Input_B.PowerOnIbRunOnceFlag = 1U;
                    }
                } else {
                    MCU_Input_B.IbOffsetEffectiveFlag = 1U;
                    MCU_Input_B.IbOffsetCalOverFlag = 1U;
                    if (rtb_Compare_e == 1) {
                        MCU_Input_B.PowerOnIbRunOnceFlag = 1U;
                    }
                }

                guard1 = true;
            }
        }

        if (guard1) {
            MCU_Input_DW.IbAvgCnt = 0U;
            MCU_Input_DW.IbSum = 0U;
        }
    } else {
        MCU_Input_B.IbOffsetCalOverFlag = 2U;

        /* 2表示跳过此相零漂检测 */
        MCU_Input_B.IbOffsetEffectiveFlag = 1U;
        MCU_Input_B.PowerOnIbRunOnceFlag = 1U;
        MCU_Input_DW.IbSum = 0U;
        MCU_Input_DW.IbAvgCnt = 0U;
    }

    /* End of Chart: '<S28>/IbOffsetCal' */

    /* Chart: '<S28>/IcOffsetCal' incorporates:
     *  Constant: '<S6>/Constant1'
     *  Constant: '<S6>/Constant7'
     *  Constant: '<S6>/Constant8'
     *  Inport: '<Root>/BSW_IcDigitalValue'
     *  Outport: '<Root>/SelfCheck_IcOffset'
     */
    if (ParamCfg_SampleMode_i16 != AB_SAMPLE) {
        guard1 = false;
        guard2 = false;
        if ((rtb_Compare_e == 1) && (MCU_Input_B.PowerOnIcRunOnceFlag == 0)) {
            if (MCU_Input_DW.IcDelayCnt < C_SelfCheck_DelayTimeSet_u16) {
                MCU_Input_DW.IcDelayCnt++;
                guard1 = true;
            } else {
                guard2 = true;
            }
        } else if ((rtb_Compare_fv == 1) && rtb_LogicalOperator) {
            guard2 = true;
        }

        if (guard2) {
            if (MCU_Input_DW.IcAvgCnt < C_SelfCheck_AvgCntSet_u16) {
                MCU_Input_DW.IcAvgCnt++;
                qY = MCU_Input_DW.IcSum + /*MW:OvSatOk*/ BSW_IcDigitalValue;
                if (qY < MCU_Input_DW.IcSum) {
                    qY = MAX_uint32_T;
                }

                MCU_Input_DW.IcSum = qY;
            } else {
                if (C_SelfCheck_AvgCntSet_u16 == 0U) {
                    qY = MAX_uint32_T;

                    /* Divide by zero handler */
                } else {
                    qY = MCU_Input_DW.IcSum / C_SelfCheck_AvgCntSet_u16;
                }

                /* Outport: '<Root>/SelfCheck_IcOffset' incorporates:
                 *  Constant: '<S6>/Constant1'
                 */
                SelfCheck_IcOffset = (real32_T) qY;
                if ((SelfCheck_IcOffset > ParamCfg_IcUpLimt_i16) || (SelfCheck_IcOffset <
                                                                     ParamCfg_IcDownLimt_i16)) {
                    MCU_Input_B.IcOffsetEffectiveFlag = 0U;
                    MCU_Input_B.IcOffsetCalOverFlag = 1U;
                    if (rtb_Compare_e == 1) {
                        MCU_Input_B.PowerOnIcRunOnceFlag = 1U;
                    }
                } else {
                    MCU_Input_B.IcOffsetEffectiveFlag = 1U;
                    MCU_Input_B.IcOffsetCalOverFlag = 1U;
                    if (rtb_Compare_e == 1) {
                        MCU_Input_B.PowerOnIcRunOnceFlag = 1U;
                    }
                }

                guard1 = true;
            }
        }

        if (guard1) {
            MCU_Input_DW.IcAvgCnt = 0U;
            MCU_Input_DW.IcSum = 0U;
        }
    } else {
        MCU_Input_B.IcOffsetCalOverFlag = 2U;

        /* 2表示跳过此相零漂检测 */
        MCU_Input_B.IcOffsetEffectiveFlag = 1U;
        MCU_Input_B.PowerOnIcRunOnceFlag = 1U;
        MCU_Input_DW.IcSum = 0U;
        MCU_Input_DW.IcAvgCnt = 0U;
    }

    /* End of Chart: '<S28>/IcOffsetCal' */

    /* DataTypeConversion: '<S28>/Data Type Conversion' incorporates:
     *  Logic: '<S28>/Logical Operator3'
     *  Outport: '<Root>/SelfCheck_OffsetCalOverFlg'
     */
    SelfCheck_OffsetCalOverFlg = (uint8_T) ((MCU_Input_B.IaOffsetCalOverFlag != 0) &&
                                            (MCU_Input_B.IbOffsetCalOverFlag != 0) && (MCU_Input_B.IcOffsetCalOverFlag
                                                != 0));

    /* Outport: '<Root>/SelfCheck_IaPhaseCurrOffsetFault' incorporates:
     *  DataTypeConversion: '<S28>/Data Type Conversion1'
     *  Logic: '<S28>/Logical Operator'
     */
    SelfCheck_IaPhaseCurrOffsetFault = (uint8_T) (MCU_Input_B.IaOffsetEffectiveFlag
                                                  == 0);

    /* Outport: '<Root>/SelfCheck_IbPhaseCurrOffsetFault' incorporates:
     *  DataTypeConversion: '<S28>/Data Type Conversion2'
     *  Logic: '<S28>/Logical Operator1'
     */
    SelfCheck_IbPhaseCurrOffsetFault = (uint8_T) (MCU_Input_B.IbOffsetEffectiveFlag
                                                  == 0);

    /* Outport: '<Root>/SelfCheck_IcPhaseCurrOffsetFault' incorporates:
     *  DataTypeConversion: '<S28>/Data Type Conversion3'
     *  Logic: '<S28>/Logical Operator2'
     */
    SelfCheck_IcPhaseCurrOffsetFault = (uint8_T) (MCU_Input_B.IcOffsetEffectiveFlag
                                                  == 0);

    /* Outport: '<Root>/SelfCheck_PhaseCurrOffsetFault' incorporates:
     *  DataTypeConversion: '<S28>/Data Type Conversion4'
     *  Logic: '<S28>/Logical Operator4'
     *  Outport: '<Root>/SelfCheck_IaPhaseCurrOffsetFault'
     *  Outport: '<Root>/SelfCheck_IbPhaseCurrOffsetFault'
     *  Outport: '<Root>/SelfCheck_IcPhaseCurrOffsetFault'
     */
    SelfCheck_PhaseCurrOffsetFault = (uint8_T) ((SelfCheck_IaPhaseCurrOffsetFault
                                                 != 0) || (SelfCheck_IbPhaseCurrOffsetFault != 0) ||
                                                (SelfCheck_IcPhaseCurrOffsetFault != 0));
}

/* Output and update for atomic system: '<S3>/ADC_10ms' */
void MCU_Input_ADC_10ms(void) {
    real32_T tmp;
    uint16_T u0;

    /* Product: '<S34>/Product' incorporates:
     *  Constant: '<S38>/Constant6'
     *  Constant: '<S38>/Constant7'
     *  Constant: '<S39>/Constant'
     *  Inport: '<Root>/BSW_UdcADCDigitalValue'
     *  Product: '<S38>/Product3'
     *  Sum: '<S34>/Minus'
     */
    Input_UdcValue = (BSW_UdcADCDigitalValue - (real32_T) ParamCfg_UdcDefValue_i16)
                     * ((real32_T) ParamCfg_AdUdcK_i16 * 1.0E-5F);

    /* Product: '<S34>/Product3' incorporates:
     *  Constant: '<S38>/Constant14'
     *  Constant: '<S38>/Constant19'
     *  Constant: '<S39>/Constant1'
     *  Inport: '<Root>/BSW_Acc1DigitalValue'
     *  Product: '<S38>/Product8'
     *  Sum: '<S34>/Minus3'
     */
    Input_Acc1Value = (BSW_Acc1DigitalValue - (real32_T) C_ADC_Acc1Offset_u16) *
                      ((real32_T) ParamCfg_AdAcc1K_i16 * 1.0E-6F);

    /* LookupNDDirect: '<S34>/Direct Lookup Table (n-D)1' incorporates:
     *  Constant: '<S34>/Constant6'
     *  Constant: '<S38>/Constant9'
     *  Constant: '<S39>/Constant6'
     *  DataTypeConversion: '<S34>/Data Type Conversion1'
     *  Inport: '<Root>/BSW_IGBTTempDigitalValue'
     *  Product: '<S34>/Product2'
     *  Product: '<S38>/Product9'
     *  Sum: '<S34>/Add'
     *  Sum: '<S34>/Minus2'
     *
     * About '<S34>/Direct Lookup Table (n-D)1':
     *  1-dimensional Direct Look-Up returning a Scalar,
     *
     *     Remove protection against out-of-range input in generated code: 'off'
     */
    tmp = floorf((BSW_IGBTTempDigitalValue - ((real32_T) C_ADC_IGBTTempOffset_u16 +
                                              80.0F)) * C_ADC_IGBTTempGain_f32);
    if (rtIsNaNF(tmp) || rtIsInfF(tmp)) {
        tmp = 0.0F;
    } else {
        tmp = fmodf(tmp, 65536.0F);
    }

    u0 = (uint16_T) (tmp < 0.0F ? (int32_T) (uint16_T) -(int16_T) (uint16_T) -tmp : (int32_T) (uint16_T) tmp);
    if (u0 > 1023) {
        u0 = 1023U;
    }

    /* Outport: '<Root>/Input_IGBTTempValue' incorporates:
     *  LookupNDDirect: '<S34>/Direct Lookup Table (n-D)1'
     *
     * About '<S34>/Direct Lookup Table (n-D)1':
     *  1-dimensional Direct Look-Up returning a Scalar,
     *
     *     Remove protection against out-of-range input in generated code: 'off'
     */
    Input_IGBTTempValue = C_ADC_IGBTTable_i16[u0];

    /* Switch: '<S34>/Switch' incorporates:
     *  Constant: '<S36>/Constant'
     *  RelationalOperator: '<S36>/Compare'
     */
    if (Input_UdcValue <= 0.0F) {
        /* Product: '<S34>/Product' incorporates:
         *  Constant: '<S34>/Constant'
         *  Outport: '<Root>/Input_UdcValue'
         */
        Input_UdcValue = 1.0F;
    }

    /* End of Switch: '<S34>/Switch' */

    /* Outport: '<Root>/Input_DecoupleUdc' incorporates:
     *  Constant: '<S34>/Constant1'
     *  Outport: '<Root>/Input_UdcValue'
     *  Product: '<S34>/Divide'
     */
    Input_DecoupleUdc = 1.0F / Input_UdcValue * 1.73205078F;

    /* Outport: '<Root>/Input_SMOUdcPuBase' incorporates:
     *  Constant: '<S34>/Constant2'
     *  Outport: '<Root>/Input_UdcValue'
     *  Product: '<S34>/Product4'
     */
    Input_SMOUdcPuBase = Input_UdcValue * 0.577350259F;

    /* Switch: '<S34>/Switch1' incorporates:
     *  Constant: '<S34>/Constant3'
     */
    if (ParamCfg_SensorMotor1_i16 != 0) {
        /* LookupNDDirect: '<S34>/Direct Lookup Table (n-D)2' incorporates:
         *  Constant: '<S38>/Constant8'
         *  Constant: '<S39>/Constant2'
         *  DataTypeConversion: '<S34>/Data Type Conversion2'
         *  Inport: '<Root>/BSW_MotorTemp1DigitalValue'
         *  Product: '<S34>/Product1'
         *  Product: '<S38>/Product4'
         *  Sum: '<S34>/Minus1'
         *
         * About '<S34>/Direct Lookup Table (n-D)2':
         *  1-dimensional Direct Look-Up returning a Scalar,
         *
         *     Remove protection against out-of-range input in generated code: 'off'
         */
        tmp = floorf((BSW_MotorTemp1DigitalValue - (real32_T)
                      C_ADC_MotorTemp1Offset_u16) * C_ADC_MotorTemp1Gain_f32);
        if (rtIsNaNF(tmp) || rtIsInfF(tmp)) {
            tmp = 0.0F;
        } else {
            tmp = fmodf(tmp, 65536.0F);
        }

        u0 = (uint16_T) (tmp < 0.0F ? (int32_T) (uint16_T) -(int16_T) (uint16_T) -tmp : (int32_T) (uint16_T) tmp);
        if (u0 > 1023) {
            u0 = 1023U;
        }

        /* Outport: '<Root>/Input_MotorTemp1Value' incorporates:
         *  LookupNDDirect: '<S34>/Direct Lookup Table (n-D)2'
         *
         * About '<S34>/Direct Lookup Table (n-D)2':
         *  1-dimensional Direct Look-Up returning a Scalar,
         *
         *     Remove protection against out-of-range input in generated code: 'off'
         */
        Input_MotorTemp1Value = C_ADC_MotorTempTable_i16[u0];
    } else {
        /* Outport: '<Root>/Input_MotorTemp1Value' incorporates:
         *  Constant: '<S34>/Constant4'
         */
        Input_MotorTemp1Value = 25;
    }

    /* End of Switch: '<S34>/Switch1' */

    /* Switch: '<S34>/Switch2' incorporates:
     *  Constant: '<S37>/Constant'
     *  RelationalOperator: '<S37>/Compare'
     */
    if (Input_Acc1Value > 1.0F) {
        /* Product: '<S34>/Product3' incorporates:
         *  Constant: '<S34>/Constant5'
         *  Outport: '<Root>/Input_Acc1Value'
         */
        Input_Acc1Value = 1.0F;
    }

    /* End of Switch: '<S34>/Switch2' */
}

/*
 * System initialize for atomic system:
 *    '<S42>/Debounce'
 *    '<S42>/Debounce1'
 *    '<S42>/Debounce2'
 *    '<S42>/Debounce3'
 *    '<S42>/Debounce4'
 *    '<S42>/Debounce5'
 *    '<S42>/Debounce6'
 *    '<S42>/Debounce7'
 *    '<S42>/Debounce8'
 */
void MCU_Input_Debounce_Init(uint16_T *rty_Signal) {
    *rty_Signal = 0U;
}

/*
 * Output and update for atomic system:
 *    '<S42>/Debounce'
 *    '<S42>/Debounce1'
 *    '<S42>/Debounce2'
 *    '<S42>/Debounce3'
 *    '<S42>/Debounce4'
 *    '<S42>/Debounce5'
 *    '<S42>/Debounce6'
 *    '<S42>/Debounce7'
 *    '<S42>/Debounce8'
 */
void MCU_Input_Debounce(boolean_T rtu_XORresult, uint16_T rtu_OriginalSignal,
                        uint16_T *rty_Signal, DW_Debounce_MCU_Input_T *localDW) {
    /* Chart: '<S42>/Debounce' */
    if (rtu_XORresult) {
        int32_T tmp;
        tmp = localDW->Cnt + 1;
        if (localDW->Cnt + 1 > 255) {
            tmp = 255;
        }

        localDW->Cnt = (uint8_T) tmp;
        if (localDW->Cnt >= 10) {
            *rty_Signal = rtu_OriginalSignal;
            localDW->Cnt = 0U;
        }
    } else {
        localDW->Cnt = 0U;
    }

    /* End of Chart: '<S42>/Debounce' */
}

/* System initialize for atomic system: '<S3>/GPIO_Get_10ms' */
void MCU_Input_GPIO_Get_10ms_Init(void) {
    /* SystemInitialize for Enabled SubSystem: '<S35>/Read' */

    /* SystemInitialize for Chart: '<S42>/Debounce' incorporates:
     *  Outport: '<Root>/Input_Gpio_AntiTheftSignal'
     */
    MCU_Input_Debounce_Init(&Input_GpioAntiTheftSignal);

    /* SystemInitialize for Chart: '<S42>/Debounce1' incorporates:
     *  Outport: '<Root>/Input_Gpio_RepairSignal'
     */
    MCU_Input_Debounce_Init(&Input_GpioRepairSignal);

    /* SystemInitialize for Chart: '<S42>/Debounce2' incorporates:
     *  Outport: '<Root>/Input_Gpio_ABSSignal'
     */
    MCU_Input_Debounce_Init(&Input_GpioABSSignal);

    /* SystemInitialize for Chart: '<S42>/Debounce3' incorporates:
     *  Outport: '<Root>/Input_Gpio_HDCSignal'
     */
    MCU_Input_Debounce_Init(&Input_GpioHDCSignal);

    /* SystemInitialize for Chart: '<S42>/Debounce4' incorporates:
     *  Outport: '<Root>/Input_Gpio_BackSignal'
     */
    MCU_Input_Debounce_Init(&Input_GpioBackSignal);

    /* SystemInitialize for Chart: '<S42>/Debounce5' incorporates:
     *  Outport: '<Root>/Input_Gpio_CCSSignal'
     */
    MCU_Input_Debounce_Init(&Input_GpioCCSSignal);

    /* SystemInitialize for Chart: '<S42>/Debounce6' incorporates:
     *  Outport: '<Root>/Input_Gpio_SportSignal'
     */
    MCU_Input_Debounce_Init(&Input_GpioSportSignal);

    /* SystemInitialize for Chart: '<S42>/Debounce7' incorporates:
     *  Outport: '<Root>/Input_Gpio_KGearSignal'
     */
    MCU_Input_Debounce_Init(&Input_GpioKGearSignal);

    /* SystemInitialize for Chart: '<S42>/Debounce8' incorporates:
     *  Outport: '<Root>/Input_Gpio_BrakeSignal'
     */
    MCU_Input_Debounce_Init(&Input_GpioBrakeSignal);

    /* End of SystemInitialize for SubSystem: '<S35>/Read' */
}

/* Output and update for atomic system: '<S3>/GPIO_Get_10ms' */
void MCU_Input_GPIO_Get_10ms(void) {
    /* Outputs for Enabled SubSystem: '<S35>/Read' incorporates:
     *  EnablePort: '<S41>/Enable'
     */
    /* RelationalOperator: '<S40>/Compare' incorporates:
     *  Constant: '<S35>/Constant'
     *  Constant: '<S40>/Constant'
     *  DataTypeConversion: '<S35>/Data Type Conversion'
     */
    if ((uint16_T) ParamCfg_CommandSource_i16 == ANALOG) {
        uint16_T rtb_CCaller;
        uint16_T rtb_CCaller1;
        uint16_T rtb_CCaller2;
        uint16_T rtb_CCaller3;
        uint16_T rtb_CCaller4;
        uint16_T rtb_CCaller5;
        uint16_T rtb_CCaller6;
        uint16_T rtb_CCaller7;
        uint16_T rtb_CCaller8;

        /* CCaller: '<S41>/C Caller' */
        rtb_CCaller = GPIOInput_DGI_FD_b();

        /* CCaller: '<S41>/C Caller1' */
        rtb_CCaller1 = GPIOInput_DGI_XH_b();

        /* CCaller: '<S41>/C Caller2' */
        rtb_CCaller2 = GPIOInput_DGI_ABS_b();

        /* CCaller: '<S41>/C Caller3' */
        rtb_CCaller3 = GPIOInput_DGI_DP_b();

        /* CCaller: '<S41>/C Caller4' */
        rtb_CCaller4 = GPIOInput_DGI_DC_b();

        /* CCaller: '<S41>/C Caller5' */
        rtb_CCaller5 = GPIOInput_DGI_SG1_b();

        /* CCaller: '<S41>/C Caller6' */
        rtb_CCaller6 = GPIOInput_DGI_SG2_b();

        /* CCaller: '<S41>/C Caller7' */
        rtb_CCaller7 = GPIOInput_DGI_DW_b();

        /* CCaller: '<S41>/C Caller8' */
        rtb_CCaller8 = GPIOInput_DGI_BKL_b();

        /* Chart: '<S42>/Debounce' incorporates:
         *  Outport: '<Root>/Input_Gpio_AntiTheftSignal'
         *  RelationalOperator: '<S42>/Relational Operator'
         *  UnitDelay: '<S42>/Unit Delay'
         */
        MCU_Input_Debounce((rtb_CCaller != MCU_Input_DW.UnitDelay_DSTATE),
                           rtb_CCaller, &Input_GpioAntiTheftSignal,
                           &MCU_Input_DW.sf_Debounce);

        /* Chart: '<S42>/Debounce1' incorporates:
         *  Outport: '<Root>/Input_Gpio_RepairSignal'
         *  RelationalOperator: '<S42>/Relational Operator1'
         *  UnitDelay: '<S42>/Unit Delay1'
         */
        MCU_Input_Debounce((rtb_CCaller1 != MCU_Input_DW.UnitDelay1_DSTATE_a),
                           rtb_CCaller1, &Input_GpioRepairSignal,
                           &MCU_Input_DW.sf_Debounce1);

        /* Chart: '<S42>/Debounce2' incorporates:
         *  Outport: '<Root>/Input_Gpio_ABSSignal'
         *  RelationalOperator: '<S42>/Relational Operator2'
         *  UnitDelay: '<S42>/Unit Delay2'
         */
        MCU_Input_Debounce((rtb_CCaller2 != MCU_Input_DW.UnitDelay2_DSTATE),
                           rtb_CCaller2, &Input_GpioABSSignal,
                           &MCU_Input_DW.sf_Debounce2);

        /* Chart: '<S42>/Debounce3' incorporates:
         *  Outport: '<Root>/Input_Gpio_HDCSignal'
         *  RelationalOperator: '<S42>/Relational Operator3'
         *  UnitDelay: '<S42>/Unit Delay3'
         */
        MCU_Input_Debounce((rtb_CCaller3 != MCU_Input_DW.UnitDelay3_DSTATE),
                           rtb_CCaller3, &Input_GpioHDCSignal,
                           &MCU_Input_DW.sf_Debounce3);

        /* Chart: '<S42>/Debounce4' incorporates:
         *  Outport: '<Root>/Input_Gpio_BackSignal'
         *  RelationalOperator: '<S42>/Relational Operator4'
         *  UnitDelay: '<S42>/Unit Delay4'
         */
        MCU_Input_Debounce((rtb_CCaller4 != MCU_Input_DW.UnitDelay4_DSTATE),
                           rtb_CCaller4, &Input_GpioBackSignal,
                           &MCU_Input_DW.sf_Debounce4);

        /* Chart: '<S42>/Debounce5' incorporates:
         *  Outport: '<Root>/Input_Gpio_CCSSignal'
         *  RelationalOperator: '<S42>/Relational Operator5'
         *  UnitDelay: '<S42>/Unit Delay5'
         */
        MCU_Input_Debounce((rtb_CCaller5 != MCU_Input_DW.UnitDelay5_DSTATE),
                           rtb_CCaller5, &Input_GpioCCSSignal,
                           &MCU_Input_DW.sf_Debounce5);

        /* Chart: '<S42>/Debounce6' incorporates:
         *  Outport: '<Root>/Input_Gpio_SportSignal'
         *  RelationalOperator: '<S42>/Relational Operator6'
         *  UnitDelay: '<S42>/Unit Delay6'
         */
        MCU_Input_Debounce((rtb_CCaller6 != MCU_Input_DW.UnitDelay6_DSTATE),
                           rtb_CCaller6, &Input_GpioSportSignal,
                           &MCU_Input_DW.sf_Debounce6);

        /* Chart: '<S42>/Debounce7' incorporates:
         *  Outport: '<Root>/Input_Gpio_KGearSignal'
         *  RelationalOperator: '<S42>/Relational Operator7'
         *  UnitDelay: '<S42>/Unit Delay7'
         */
        MCU_Input_Debounce((rtb_CCaller7 != MCU_Input_DW.UnitDelay7_DSTATE),
                           rtb_CCaller7, &Input_GpioKGearSignal,
                           &MCU_Input_DW.sf_Debounce7);

        /* Chart: '<S42>/Debounce8' incorporates:
         *  Outport: '<Root>/Input_Gpio_BrakeSignal'
         *  RelationalOperator: '<S42>/Relational Operator8'
         *  UnitDelay: '<S42>/Unit Delay8'
         */
        MCU_Input_Debounce((rtb_CCaller8 != MCU_Input_DW.UnitDelay8_DSTATE),
                           rtb_CCaller8, &Input_GpioBrakeSignal,
                           &MCU_Input_DW.sf_Debounce8);

        /* Update for UnitDelay: '<S42>/Unit Delay' incorporates:
         *  Outport: '<Root>/Input_Gpio_AntiTheftSignal'
         */
        MCU_Input_DW.UnitDelay_DSTATE = Input_GpioAntiTheftSignal;

        /* Update for UnitDelay: '<S42>/Unit Delay1' incorporates:
         *  Outport: '<Root>/Input_Gpio_RepairSignal'
         */
        MCU_Input_DW.UnitDelay1_DSTATE_a = Input_GpioRepairSignal;

        /* Update for UnitDelay: '<S42>/Unit Delay2' incorporates:
         *  Outport: '<Root>/Input_Gpio_ABSSignal'
         */
        MCU_Input_DW.UnitDelay2_DSTATE = Input_GpioABSSignal;

        /* Update for UnitDelay: '<S42>/Unit Delay3' incorporates:
         *  Outport: '<Root>/Input_Gpio_HDCSignal'
         */
        MCU_Input_DW.UnitDelay3_DSTATE = Input_GpioHDCSignal;

        /* Update for UnitDelay: '<S42>/Unit Delay4' incorporates:
         *  Outport: '<Root>/Input_Gpio_BackSignal'
         */
        MCU_Input_DW.UnitDelay4_DSTATE = Input_GpioBackSignal;

        /* Update for UnitDelay: '<S42>/Unit Delay5' incorporates:
         *  Outport: '<Root>/Input_Gpio_CCSSignal'
         */
        MCU_Input_DW.UnitDelay5_DSTATE = Input_GpioCCSSignal;

        /* Update for UnitDelay: '<S42>/Unit Delay6' incorporates:
         *  Outport: '<Root>/Input_Gpio_SportSignal'
         */
        MCU_Input_DW.UnitDelay6_DSTATE = Input_GpioSportSignal;

        /* Update for UnitDelay: '<S42>/Unit Delay7' incorporates:
         *  Outport: '<Root>/Input_Gpio_KGearSignal'
         */
        MCU_Input_DW.UnitDelay7_DSTATE = Input_GpioKGearSignal;

        /* Update for UnitDelay: '<S42>/Unit Delay8' incorporates:
         *  Outport: '<Root>/Input_Gpio_BrakeSignal'
         */
        MCU_Input_DW.UnitDelay8_DSTATE = Input_GpioBrakeSignal;
    }

    /* End of RelationalOperator: '<S40>/Compare' */
    /* End of Outputs for SubSystem: '<S35>/Read' */
}

/* Model step function */
void MCU_Input_step(void) {
    /* Outputs for Atomic SubSystem: '<S3>/ADC_10ms' */
    MCU_Input_ADC_10ms();

    /* End of Outputs for SubSystem: '<S3>/ADC_10ms' */

    /* Outputs for Atomic SubSystem: '<S3>/GPIO_Get_10ms' */
    MCU_Input_GPIO_Get_10ms();

    /* End of Outputs for SubSystem: '<S3>/GPIO_Get_10ms' */

    /* Outputs for Atomic SubSystem: '<S1>/Input_100us' */
    /* Outputs for Atomic SubSystem: '<S2>/Encoder_100us' */
    MCU_Input_Encoder_100us();

    /* End of Outputs for SubSystem: '<S2>/Encoder_100us' */

    /* Outputs for Atomic SubSystem: '<S2>/SelfCheck_100us' */
    MCU_Input_SelfCheck_100us();

    /* End of Outputs for SubSystem: '<S2>/SelfCheck_100us' */

    /* Outputs for Atomic SubSystem: '<S2>/Rotate_100us' */
    MCU_Input_Rotate_100us();

    /* End of Outputs for SubSystem: '<S2>/Rotate_100us' */
    /* End of Outputs for SubSystem: '<S1>/Input_100us' */
}

/* Model initialize function */
void MCU_Input_initialize(void) {
    /* Registration code */

    /* initialize non-finites */
    rt_InitInfAndNaN(sizeof(real_T));

    /* SystemInitialize for Atomic SubSystem: '<S3>/GPIO_Get_10ms' */
    MCU_Input_GPIO_Get_10ms_Init();

    /* End of SystemInitialize for SubSystem: '<S3>/GPIO_Get_10ms' */

    /* SystemInitialize for Atomic SubSystem: '<S1>/Input_100us' */
    /* SystemInitialize for Atomic SubSystem: '<S2>/Encoder_100us' */
    MCU_Input_Encoder_100us_Init();

    /* End of SystemInitialize for SubSystem: '<S2>/Encoder_100us' */

    /* SystemInitialize for Atomic SubSystem: '<S2>/Rotate_100us' */
    MCU_Input_Rotate_100us_Init();

    /* End of SystemInitialize for SubSystem: '<S2>/Rotate_100us' */
    /* End of SystemInitialize for SubSystem: '<S1>/Input_100us' */

    /* ConstCode for Outport: '<Root>/Input_TempHS' */
    Input_TempHS = MCU_Input_ConstB.Constant7;
}

/* Model terminate function */
void MCU_Input_terminate(void) {
    /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
