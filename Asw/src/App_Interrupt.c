// 头文件
//============================================
#include "main.h"
#include "MCU_BSW_OutPorts.h"
#include "hc32_ll_adc.h"

// 全局变量定义
//============================================

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：PWM中断
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
uint16_t IaPhase = 0;
uint16_t IbPhase = 0;
uint16_t IcPhase = 0;

uint16_t Ud     = 0;
uint16_t Uq     = 0;
uint16_t UAlpha = 0;
uint16_t UBate  = 0;
uint16_t Us     = 0;

uint16_t SampleCnt = 0;

__RAM_FUNC void PWM_ISR(void)
// void PWM_ISR(void)
{
    Uint16 i            = 0;
    float  Mc_Speed_New = 0;
    float  Mc_Speed_Old = 0;
    //	GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_15);

    /* for test */
    // UAlpha = (ipark.Alpha + 100) * 100;
    // UBate  = (ipark.Beta + 100) * 100;
    // Ud     = (ipark.Ds + 100) * 100;
    // Uq     = (ipark.Qs + 100) * 100;
    // Us     = (ipark.Alpha * ipark.Alpha + ipark.Beta * ipark.Beta + 100) * 100;
    /* for test */
    /*****************************************************
     *变开关频率频率计算
     *****************************************************/ //32
    pwmprdchg.Spd           = speed_calc.Speed_20ms_ABS;
    pwmprdchg.LockRotorFlag = low_speed.mLs_Fast_Flag;        // 堵转快速保护标志
    PwmPrdChg_Calc();
    /*******************************************************
     *电流采样读取计算
     ********************************************************/ //232
    while (RESET == ADC_GetStatus(ADC_UNIT, ADC_EOC_FLAG))
    {
        SampleCnt++;
        if (SampleCnt > 5000)
        {
            SampleCnt = 0;
            break;
        }
    }
    SampleCnt = 0;
    ADC_ClearStatus(ADC_UNIT, ADC_EOC_FLAG);

    //ad_obj.V_Acc1.Digital_Value = ADC_GetValue(ADC_UNIT, ADC_SPEED);
    BSW_Acc1DigitalValue        = ADC_GetValue(ADC_UNIT, ADC_SPEED);

    ad_obj.V_Temp_IGBT.Digital_Value = ADC_GetValue(ADC_UNIT, ADC_IGBTTEMP);
    ad_obj.Vdc.Digital_Value         = ADC_GetValue(ADC_UNIT, ADC_VBUS);
    // ad_obj.V_HalfVdc.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_VON);
    // ad_obj.V_VKey.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_KEY);
    ad_obj.Ia.Digital_Value = ADC_GetValue(ADC_UNIT, ADC_IW);
    ad_obj.Ib.Digital_Value = ADC_GetValue(ADC_UNIT, ADC_IV);
    ad_obj.Ic.Digital_Value = ADC_GetValue(ADC_UNIT, ADC_IU);
    // ad_obj.V_Temp_Motor1.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_MOTTEMP);
    ad_obj.V_Temp_Motor1.Digital_Value = ADC_DEFAULT_VALUE1024;
    ad_obj.V_Encoder_Sin.Digital_Value = ADC_GetValue(ADC_UNIT, ADC_SIN);
    ad_obj.V_Encoder_Cos.Digital_Value = ADC_GetValue(ADC_UNIT, ADC_COS);
    //	ADC_VBIAS_u16 = 	ADC_GetValue(ADC_UNIT,ADC_VBIAS);
    // ad_obj.Ic.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_IU);


    //	if(SET == ADC_GetStatus(ADC_UNIT,ADC_EOC_FLAG))
    //		{
    //			SampleCnt = 0;
    //			ADC_ClearStatus(ADC_UNIT,ADC_EOC_FLAG);
    //			ad_obj.V_Acc1.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_SPEED);
    //			ad_obj.V_Temp_IGBT.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_IGBTTEMP);
    //			ad_obj.Vdc.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_VBUS);
    //			ad_obj.Ic.Digital_Value  = 	ADC_GetValue(ADC_UNIT,ADC_IW);
    //		  //ad_obj.Ia.Digital_Value  = 	ADC_GetValue(ADC_UNIT,ADC_IW);
    //			ad_obj.Ib.Digital_Value  = 	ADC_GetValue(ADC_UNIT,ADC_IV);
    //			ad_obj.V_Temp_Motor1.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_MOTTEMP);
    //			ad_obj.V_Encoder_Sin.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_SIN);
    //			ad_obj.V_Encoder_Cos.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_COS);
    //			//	ADC_VBIAS_u16 = 	ADC_GetValue(ADC_UNIT,ADC_VBIAS);
    //			//ad_obj.Ic.Digital_Value = 	ADC_GetValue(ADC_UNIT3,ADC_IU);
    //		  ad_obj.Ia.Digital_Value = 	ADC_GetValue(ADC_UNIT,ADC_IU);
    //		}

    //	Lost_Phase_Fault_Check();


    if (Param_Cfg_Data.str.sensor_speed == 1)
    {
        Calib_Enc_Calc(&calib_enc);
        Enc_Angle_Calc(&enc_angle, &calib_enc);

#if 1
        /*******************************************************
         *获取旋变信号
         ********************************************************/ //1M4096,2M2304,3M1730,4M1422
        if (pwmprdchg.PwmStep == STEP_4)
        {
            // 故障没开，PosAce_max没有别的地方用上
            fault_inter_limit.rpm_limit = (pwmprdchg.PwmPrdCoffe * Param_Cfg_Data.str.rpm_value_default);
            rotate_gvar.PosAce_max      = (pwmprdchg.PwmPrdCoffe * Param_Cfg_Data.str.ace_pos_fault);            // �俪��Ƶ��
            fault_inter_limit.ace_limit = (pwmprdchg.PwmPrdCoffe * Param_Cfg_Data.str.ace_value_default);        // ���ٶȹ���
        }

        if ((System_Fault.bit.Position_Fault == 1) || (check_self.u16_Over_Flag == 0))
        {
            rotate_gvar.PosDelt = 0;
            rotate_gvar.PosAce  = 0;

            rotate_gvar.Status = START_SET;
        }
        else
        {
            GetRotatePos(&rotate_gvar);        // 读取位置数据
        }

        /*******************************************************
         *20ms转速计算
         ********************************************************/ //38
        Speed_Calc_20ms();

        if (pwmprdchg.PwmStep == STEP_4)
        {
            for (i = 0; i < 40; i++)
            {
                rotate_gvar.PosDeltFilterArray[i] = (pwmprdchg.PwmPrdchgCoffe * rotate_gvar.PosDeltFilterArray[i]);
            }
        }
        rotate_gvar.PosDeltFilterArray[rotate_gvar.PosDeltArrayCnt] = (rotate_gvar.PosDelt);
        rotate_gvar.PosDeltArrayCnt++;
        if (rotate_gvar.PosDeltArrayCnt >= 40)
        {
            rotate_gvar.PosDeltArrayCnt = 0;
        }
#endif
    }
    else
    {
        Calib_Enc_Calc(&calib_enc1);
        Enc_Angle_Calc(&enc_angle1, &calib_enc1);
        if (pwmprdchg.PwmStep == STEP_4)
        {
            sensorless_smo.Ts = 1.0 / pwmprdchg.CurrPwmHz;
        }

        Mc_Speed_New          = ((sensorless_hfi.we) * (Param_Cfg_Data.str.max_speed));
        Mc_Speed_Old          = speed_calc.Speed_20ms;
        speed_calc.Speed_20ms = (Mc_Speed_Old * (0.9f)) + (Mc_Speed_New * (0.1f));

        if ((speed_calc.Speed_20ms < (0.1f)) && (speed_calc.Speed_20ms > (-0.1f)))
        {
            speed_calc.Speed_20ms = 0;
        }
        speed_calc.Speed_20ms_ABS = ABS(speed_calc.Speed_20ms);

        Mc_Speed_New             = (hfi_smo_switch.w_r);
        Mc_Speed_Old             = speed_calc.Speed_2ms;
        speed_calc.Speed_2ms     = (Mc_Speed_Old * (0.5f)) + (Mc_Speed_New * (0.5f));
        speed_calc.Speed_2ms_ABS = ABS(speed_calc.Speed_2ms);
    }

    /*******************************************************
     *角度计算
     ********************************************************/ //130
    Theta_Calc();

    if (check_self.u16_Over_Flag == 1)
    {
        if (Param_Cfg_Data.str.sample_type == 0)        // 霍尔采样
        {
            ad_obj.Ia.Value = ad_obj.Ia.Gain * (float)(ad_obj.Ia.Digital_Value - ad_obj.Ia.Offset);
            ad_obj.Ib.Value = ad_obj.Ib.Gain * (float)(ad_obj.Ib.Digital_Value - ad_obj.Ib.Offset);
            ad_obj.Ic.Value = ad_obj.Ic.Gain * (float)(ad_obj.Ic.Digital_Value - ad_obj.Ic.Offset);
        }
        else        // 电阻采样
        {
            current_regen.Iu = (float)ad_obj.Ia.Gain * (float)((float)ad_obj.Ia.Digital_Value - (float)ad_obj.Ia.Offset);
            current_regen.Iv = (float)ad_obj.Ib.Gain * (float)((float)ad_obj.Ib.Digital_Value - (float)ad_obj.Ib.Offset);
            current_regen.Iw = (float)ad_obj.Ic.Gain * (float)((float)ad_obj.Ic.Digital_Value - (float)ad_obj.Ic.Offset);

            Current_Regen_Judge(&current_regen);
            Current_Regen_Calc(&current_regen);

            ad_obj.Ia.Value = current_regen.Iu;
            ad_obj.Ib.Value = current_regen.Iv;
            ad_obj.Ic.Value = current_regen.Iw;
            IaPhase         = ad_obj.Ia.Digital_Value + 500;
            IbPhase         = ad_obj.Ib.Digital_Value + 500;
            IcPhase         = ad_obj.Ic.Digital_Value + 500;
        }
    }

    /*******************************************************
     *电压 温度数字量读取及累加
     ********************************************************/ //24
    if (ad_avrg.read_flag == CLEAR)
    {
        // ad_avrg.V_HalfVdc.add_Digital_Value += ad_obj.V_HalfVdc.Digital_Value;
        // ad_avrg.V_VKey.add_Digital_Value += ad_obj.V_VKey.Digital_Value;


        ad_avrg.AvrgCntNum++;
        ad_avrg.V_Temp_IGBT.add_Digital_Value += ad_obj.V_Temp_IGBT.Digital_Value;
        ad_avrg.V_Vdc.add_Digital_Value += ad_obj.Vdc.Digital_Value;
        ad_avrg.V_Temp_Motor1.add_Digital_Value += ad_obj.V_Temp_Motor1.Digital_Value;
        ad_avrg.V_Acc1.add_Digital_Value += ad_obj.V_Acc1.Digital_Value;
    }

    Interrupt_TZ_Input_Get();        // 中断故障IO读取
    Interrupt_Fault_Check();         // 中断实时故障检测

    /*******************************************************
     *电机控制核心算法
     ********************************************************/

    if (cSingleBoardMode == work_cmd_core.Mode_Cmd)
    {
        if (TRUE == work_cmd_core.runComd)
        {
            Force_Pwm();
        }
        else
        {
            // 关闭PWM//857
            Work_Close();
            // 核心算法数据复位//558
            Core_Reset();
            // vsdvsq查表//450
            // Vsd_Vsq_Map();
        }
    }
    else
    {
        if ((work_cmd_core.Mode_Cmd == cParaRecogMode) && (etheta.SysState == 6))
        {
            work_cmd_core.runComd = FALSE;
        }
        if ((TRUE == work_cmd_core.runComd) && ((FALSE == System_Fault.bit.Fou_Fault) && (FALSE == System_Fault.bit.Fov_Fault) && (FALSE == System_Fault.bit.Fow_Fault)) &&
            (interrupt_Fault.all == 0) && (System_Fault.bit.TZ_Fault == FALSE))
        {
            // 电流角度计算//45
            Current_Theta_Calc();
            // 电流CLARK变换//116
            Current_Clarke_Calc();
            // 电流PARK变换//401
            Current_Park_Calc();

            if (cParaRecogMode == work_cmd_core.Mode_Cmd)        // 194
            {
                etheta.PosInput = rotate_gvar.PosNew;
                etheta.PosDelt  = rotate_gvar.PosDelt;
                EncMode_Calc(&etheta);
                current_ctrl.mId_Give = etheta.CurOut;
                current_ctrl.mIq_Give = 0;

                // DQ轴电流PID//252
                Current_Ctrl();
                // 电压前馈//72
                //  Motor_Decouple_Calc();
                // 电压限制//272
                Vdq_Limit_Calc();
            }
            else if (cAgeingMode == work_cmd_core.Mode_Cmd)
            {
                if (vvvf_ctrl.Cnt < 10000)
                {
                    vvvf_ctrl.Cnt++;

                    current_ctrl.mId_Give = work_cmd_core.Current_Cmd;
                    current_ctrl.mIq_Give = 0;
                }
                else
                {
                    GIVE_SLOPE(work_cmd_task.Freq_Cmd, vvvf_ctrl.Freq_Cmd, (0.00002f));
                    // GIVE_SLOPE(work_cmd_task.Freq_Cmd, vvvf_ctrl.Freq_Cmd, (0.002f));
                    current_ctrl.mId_Give = work_cmd_core.Isd_Cmd;
                    current_ctrl.mIq_Give = work_cmd_core.Isq_Cmd;
                }

                // DQ轴电流PID//297
                Current_Ctrl();
                // 电压前馈//72
                //  Motor_Decouple_Calc();
                // 电压限制//272
                Vdq_Limit_Calc();
            }
            else if (cVvvfOpenMode == work_cmd_core.Mode_Cmd)
            {
                // VVVF控制算法
                Vvvf_Ctrl();
                Vdq_limit.Ud_Out = vvvf_ctrl.Vsd;
                Vdq_limit.Uq_Out = vvvf_ctrl.Vsq;
            }
            else
            {
                current_ctrl.mId_Give = work_cmd_core.Isd_Cmd + Fault_LossPhase.InjectId;
                current_ctrl.mIq_Give = work_cmd_core.Isq_Cmd;
                // DQ轴电流PID//297
                Current_Ctrl();
                // 电压前馈//72
                //  Motor_Decouple_Calc();
                // 电压限制//510
                Vdq_Limit_Calc();
                // 高频注入电压矢量生成299
                if (Param_Cfg_Data.str.sensor_speed == 0)
                {
                    Hfi_Generate();
                    if ((hfi_smo_switch.hfi_flg == 0) && (hfi_smo_switch.state == EST_SMO_RUN_HFI_OFF))
                    {
                        sensorless_hfi.InjectUalfa = 0;
                        sensorless_hfi.InjectUbeta = 0;
                    }
                }
            }

            // 电压角度计算//64
            Voltage_Theta_Calc();
            // 电压IPARK变换//330
            Voltage_iPark_Calc();
            // 相电压计算//392
            Vdq_Calc();
            // LdLqEst
            //	LdLq_Est_Calc(&ldlq_est);
            // SVPWM//321
            Svpwm_Calc();
            // 电压重构//158
            Volt_Calc();
            // 功能：母线电流计算//120
            //  DcCurrent_con_set();//变量赋值
            //  DcCurrent_Calc();	//数据计算
            // 使能PWM//532
            Work_Enable();

#if 1

            if (Param_Cfg_Data.str.sensor_speed == 0)
            {
                /*高频无感计算*/
                sensorless_hfi.park.Alpha = park.Alpha;        //
                sensorless_hfi.park.Beta  = park.Beta;

                sensorless_hfi.park.Angle = sensorless_hfi.theta;

                PARK_CALC(sensorless_hfi.park);

                if (hfi_smo_switch.switchTime == 0)
                {
                    //			        Hfi_ThetaCalc(1,1); //角度计算1748
                    Hfi_ThetaCalc(0, 0);
                }

                // #if 1
                // 			    if((hfi_smo_switch.hfi_flg == 0) && (hfi_smo_switch.state == EST_SMO_RUN_HFI_OFF))
                // 			    {
                // 			        if((sensorless_hfi.theta > (0.5f)) && (sensorless_hfi.theta < (0.6f)))
                // 			        {
                // 			            hfi_smo_switch.switchTime = 1;
                // 			        }
                // 			    }
                // 			    else
                // 			    {
                // 			         if((sensorless_smo.theta_estPU > (0.55f)) && (sensorless_smo.theta_estPU < (0.65f)))
                // 			         {
                // 			             hfi_smo_switch.switchTime = 0;
                // 			         }
                // 			    }

                // 			    //滑膜运算1977
                // #if 0
                // 			    if(hfi_smo_switch.switchTime == 0)
                // 			    {
                // 			        sensorless_smo.Id_pu = sensorless_hfi.id_bsf;
                // 			        sensorless_smo.Iq_pu = sensorless_hfi.iq_bsf;
                // 			    }
                // 			    else if(hfi_smo_switch.switchTime == 1)
                // 			    {
                // 			        sensorless_smo.Id_pu = park.Ds;
                // 			        sensorless_smo.Iq_pu = park.Qs;
                // 			    }
                // #endif
                // 			    sensorless_smo.Id_pu = sensorless_hfi.id_bsf;
                // 			    sensorless_smo.Iq_pu = sensorless_hfi.iq_bsf;

                // 			    sensorless_smo.theta = hfi_smo_switch.theta_r;
                // 			    sensorless_smo.we = hfi_smo_switch.w_r;
                // 			    Sensorless_Smo_Calc(&sensorless_smo);

                // 			    Sensorless_Switch_Calc(); //开关运算 184
                // #else
                hfi_smo_switch.theta_r = sensorless_hfi.theta;
                hfi_smo_switch.w_r     = sensorless_hfi.we;
                // #endif
            }
#endif
        }
        else
        {
            // 关闭PWM//857
            Work_Close();
            // 核心算法数据复位//558
            Core_Reset();
            // vsdvsq查表//450
            // Vsd_Vsq_Map();
        }
    }

    /*******************************************************
     *中断控制数据实时保存
     ********************************************************/ //429
    // Data_Process_Interrupt();

    // 虚拟示波器数据发送1462
    //  vScope_Send_DMA(&vScpoe);
    //  ADC_RESET_SEQUENCE;
    //  PWM_CLEAR_INT_FLAG();
    //  PieCtrlRegs.PIEACK.all = PIEACK_GROUP3;
    //  EINT;
    //		GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_15);
}
