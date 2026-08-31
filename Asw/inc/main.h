/**
 *******************************************************************************
 * @file  template/source/main.h
 * @brief This file contains the including files of main routine.
 @verbatim
   Change Logs:
   Date             Author          Notes
   2022-12-31       CDT             First version
 @endverbatim
 *******************************************************************************
 * Copyright (C) 2022, Xiaohua Semiconductor Co., Ltd. All rights reserved.
 *
 * This software component is licensed by XHSC under BSD 3-Clause license
 * (the "License"); You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                    opensource.org/licenses/BSD-3-Clause
 *
 *******************************************************************************
 */
#ifndef __MAIN_H__
#define __MAIN_H__


#include "math.h"

#define float64_t ms_float64_t
#define float32_t ms_float32_t
#include "arm_math.h"
#undef float32_t
#undef float64_t


#include "rtwtypes.h"
#include "MCU_BSW_OutPorts.h"

#include "hc32_ll_def.h"
#include "hc32_ll.h"

// #include "fast_math_functions.h"
#include "stdint.h"
#include "stdio.h"

#include "APP_CommonDef.h"
#include "EEprom_Driver.h"
#include "interface.h"

#include "App_ActDisCharge.h"
#include "App_AdcAverage.h"
#include "App_Can_Cfg.h"
#include "App_Can_Timer.h"
#include "App_Clark.h"
#include "App_Ctrl_Cmd_Calc.h"
#include "App_Ctrl_Tactic.h"
#include "App_CurrentCtrl.h"
#include "App_CurrentRegen.h"
#include "App_DcCurrent.h"
#include "App_Decouple.h"
#include "App_Encoder.h"
#include "App_ETheta.h"
#include "App_FaultCheck.h"
#include "App_FaultSave.h"
#include "App_Gpio.h"
#include "App_Hill_Hold.h"
#include "App_Id_Iq_Map.h"
#include "App_Init.h"
#include "App_Ipark.h"
#include "App_LowSpeed.h"
#include "App_ParamConfig.h"
#include "App_Park.h"
#include "App_Pid.h"
#include "App_PrechargeJudge.h"
#include "App_PWMPrdChg.h"
#include "App_Reset.h"
#include "App_Self_Check.h"
#include "App_Speed_Ctrl.h"
#include "App_SpeedCalc.h"
#include "App_Svpwm.h"
#include "App_Sys_Timer.h"
#include "App_Task.h"
#include "App_ThetaCalc.h"
#include "App_Torque_Ctrl.h"
#include "App_VdqCalc.h"
#include "App_VdqLimit.h"
#include "App_VirtualScope.h"
#include "App_VoltCalc.h"
#include "App_VoltLoop.h"
#include "App_VvvfCtrl.h"
#include "App_WeakId.h"

#include "App_SensorlessBox.h"
#include "App_Sensorless_Smo.h"
#include "App_Sensorless_Hfi.h"
#include "App_Sensorless_Switch.h"
#include "App_Sensorless_Flux_Observe.h"
#include "App_LdLq_Est.h"
#include "RotateDriver.h"
#include "App_SifSend.h"

#include "App_UartSend.h"

#include "EcuM.h"
#include "GPT_PBCfg.h"
#include "VerNum.h"
#include "Port_PBCfg.h"
#include "CAN_PBCfg.h"
#include "ADC_PBCfg.h"
#include "PWM_PBCfg.h"
#include "Usart485_PBCfg.h"
#include "UsartBluteh_PBCfg.h"
#include "DSP_PBCfg.h"
#include "EFM_PBCfg.h"
#include "I2C_PBCfg.h"
#include "SIF_PBCfg.h"
#include "EFMBlc_PBCfg.h"
#include "Cmp_PBCfg.h"
#endif /* __MAIN_H__ */

/*******************************************************************************
 * EOF (not truncated)
 ******************************************************************************/
