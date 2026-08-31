#ifndef APP_FAULTCHECK_C
#define APP_FAULTCHECK_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Interrupt_Fault_Check,"ramfuncs");

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：中断瞬时故障初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Inter_Fault_Init(INTERRUPT_FAULT_STRUCT * fault_handle)
{
	fault_handle->all = 0;
}

/*********************************************************************
 * 功能描述：实现中断级别故障上下限初始化
 * 输入参数：中断级别保护数据类型指针
 * 输出参数：None
 ********************************************************************/
void Fault_Inter_Limit_Init(FAULT_INTER_LIMIT_STRUCT  *inter_limitH)
{
	inter_limitH->ia_limit  = ((float)Param_Cfg_Data.str.la_value_default);//a相电流故障限值设置
	inter_limitH->ib_limit  = ((float)Param_Cfg_Data.str.lb_value_default);//b相电流故障限值设置
	inter_limitH->ic_limit  = ((float)Param_Cfg_Data.str.lc_value_default);//c相电流故障限值设置
	inter_limitH->rpm_limit = (pwmprdchg.PwmPrdCoffe * (float)Param_Cfg_Data.str.rpm_value_default);//转速过大
	inter_limitH->ace_limit = (pwmprdchg.PwmPrdCoffe * (float)Param_Cfg_Data.str.ace_value_default);//加速度过大
}

/*********************************************************************
 * 功能描述：系统故障初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Sys_Fault_Init(SYSTEM_FAULT_STRUCT * fault_handle)
{
    fault_handle->all = 0;
}

/*********************************************************************
 * 功能描述：诊断故障初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Diagnose_Fault_Init(DIAGNOSE_FAULT_STRUCT * fault_handle)
{
    fault_handle->all = 0;
}

/*********************************************************************
 * 功能描述：系统警告初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Sys_Warn_Init(SYSTEM_WARN_STRUCT * warn_handle)
{
    warn_handle->all = 0;
}

/*********************************************************************
 * 功能描述：故障处理初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Fault_handle_Init(FAULT_HANDLE_STRUCT * ptr)
{
	ptr->u16_Close_Pwm_Flag = 0;
	ptr->u16_Torque_Zero_Flag = 0;
}

/*********************************************************************
 * 功能描述：中断故障判断-瞬时值
 * 输入参数：1:中断级别故障数据类型  2:故障状态数据类  3:故障设置数据类型
 * 输出参数：None
 * 说       明：bit0:A相电流、bit1：B相、bit2：C相、bit3：转速、bit4：加速度
 ********************************************************************/
__RAM_FUNC void Interrupt_Fault_Check(void)
//void Interrupt_Fault_Check(void)
{
	//ia瞬时值过大-------flash节省110个字
	if((Param_Cfg_Data.str.sample_mode == ABC_SAMPLE)||(Param_Cfg_Data.str.sample_mode == AB_SAMPLE)||(Param_Cfg_Data.str.sample_mode == AC_SAMPLE))
	{
		if((ad_obj.Ia.Value > fault_inter_limit.ia_limit) || (ad_obj.Ia.Value < -(fault_inter_limit.ia_limit)))
		{
			interrupt_Fault.bit.Ia_Instant_Fault = 1;
		}
	}

	//ib瞬时值过大
	if((Param_Cfg_Data.str.sample_mode == ABC_SAMPLE)||(Param_Cfg_Data.str.sample_mode == AB_SAMPLE)||(Param_Cfg_Data.str.sample_mode == BC_SAMPLE))
	{
		if((ad_obj.Ib.Value > fault_inter_limit.ib_limit) || (ad_obj.Ib.Value < -(fault_inter_limit.ib_limit)))
		{
			interrupt_Fault.bit.Ib_Instant_Fault = 1;
		}
	}

	//ic瞬时值过大
	if((Param_Cfg_Data.str.sample_mode == ABC_SAMPLE)||(Param_Cfg_Data.str.sample_mode == AC_SAMPLE)||(Param_Cfg_Data.str.sample_mode == BC_SAMPLE))
	{
		if((ad_obj.Ic.Value > fault_inter_limit.ic_limit) || (ad_obj.Ic.Value < -(fault_inter_limit.ic_limit)))
		{
			interrupt_Fault.bit.Ic_Instant_Fault = 1;
		}
	}

	/*if((GET_DATA == rotate_gvar.Status) && (Param_Cfg_Data.str.sensor_speed))
	{
		//转速瞬时过大
		if((rotate_gvar.PosDelt > fault_inter_limit.rpm_limit) || ((rotate_gvar.PosDelt + fault_inter_limit.rpm_limit) < 0))
		{
			interrupt_Fault.bit.Speed_Instant_Fault = 1;
		}

		//加速度瞬时过大
		if((rotate_gvar.PosAce > fault_inter_limit.ace_limit) || ((rotate_gvar.PosAce + fault_inter_limit.ace_limit) < 0))
		{
			interrupt_Fault.bit.Ace_Instant_Fault = 1;
		}
	}*/
}

/*********************************************************************
 * 功能描述：回路故障检测
 * 输入参数：电流值，电压值，温度值，扭矩值，转速值
 * 输出参数：故障标志
 ********************************************************************/
void Circuit_Fault_Check(void)
{
#if 0
    static Uint16 u16_Ia_check_cnt = 0;
    static Uint16 u16_Ib_check_cnt = 0;
    static Uint16 u16_Ic_check_cnt = 0;
    // static Uint16 u16_Iphase_check_cnt = 0;
    // static Uint16 u16_Tpcu_check_cnt = 0;
    static Uint16 u16_Tigbt_check_cnt = 0;
    static Uint16 u16_Tmotor_check_cnt = 0;
    static Uint16 u16_Vbus_check_cnt = 0;
    // static Uint16 u16_max_trq_check_cnt = 0;
    // static Uint16 u16_trq_check_cnt = 0;
    static Uint16 u16_Acc_check_cnt = 0;

    if (check_self.u16_Over_Flag == 1U)
    {
        /*************************母线电流采样电路故障**********************************/
//        if ((ad_obj.Idc.Digital_Value > 3800) || (ad_obj.Idc.Digital_Value < 300))
//        {
//            u16_Ibus_check_cnt ++;
//            if (u16_Ibus_check_cnt >= 10U)                         /*10ms*/
//            {
//                Diagnose_Fault.bit.Ibus_Circuit_Fault = TRUE;
//            }
//        }
//        else
//        {
//            u16_Ibus_check_cnt = 0;
//            Diagnose_Fault.bit.Ibus_Circuit_Fault = FALSE;
//        }

        /*************************A相电流采样电路故障**********************************/
        if ((ad_obj.Ia.Digital_Value > 3800) || (ad_obj.Ia.Digital_Value < 300))
        {
            u16_Ia_check_cnt ++;
            if (u16_Ia_check_cnt >= 10U)                         /*10ms*/
            {
                Diagnose_Fault.bit.Ia_Circuit_Fault = TRUE;
            }
        }
        else
        {
            u16_Ia_check_cnt = 0;
            Diagnose_Fault.bit.Ia_Circuit_Fault = FALSE;
        }

        /*************************B相电流采样电路故障**********************************/
        if ((ad_obj.Ib.Digital_Value > 3800) || (ad_obj.Ib.Digital_Value < 300))
        {
            u16_Ib_check_cnt ++;
            if (u16_Ib_check_cnt >= 10U)                         /*10ms*/
            {
                Diagnose_Fault.bit.Ib_Circuit_Fault = TRUE;
            }
        }
        else
        {
            u16_Ib_check_cnt = 0;
            Diagnose_Fault.bit.Ib_Circuit_Fault = FALSE;
        }

        /*************************C相电流采样电路故障**********************************/
        if ((ad_obj.Ic.Digital_Value > 3800) || (ad_obj.Ic.Digital_Value < 300))
        {
            u16_Ic_check_cnt ++;
            if (u16_Ic_check_cnt >= 10U)                         /*10ms*/
            {
                Diagnose_Fault.bit.Ic_Circuit_Fault = TRUE;
            }
        }
        else
        {
            u16_Ic_check_cnt = 0;
            Diagnose_Fault.bit.Ic_Circuit_Fault = FALSE;
        }

        /*************************PCU温度采样电路故障**********************************/
//        if ((ad_obj.V_Temp_HS.Digital_Value > 3800U) && (Param_Cfg_Data.str.sensor_hs))
//        {
//            u16_Tpcu_check_cnt++;
//            if (u16_Tpcu_check_cnt > 100U)
//            {
//                Diagnose_Fault.bit.Tpcu_Circuit_Fault = TRUE;
//            }
//        }
//        else
//        {
//            u16_Tpcu_check_cnt = 0;
//            Diagnose_Fault.bit.Tpcu_Circuit_Fault = FALSE;
//        }

        /*************************IGBT温度采样电路故障**********************************/
        if (ad_obj.V_Temp_IGBT.Digital_Value > 3800U)
        {
            u16_Tigbt_check_cnt++;
            if (u16_Tigbt_check_cnt > 100U)
            {
                Diagnose_Fault.bit.Tigbt_Circuit_Fault = TRUE;
            }
        }
        else
        {
            u16_Tigbt_check_cnt = 0;
            Diagnose_Fault.bit.Tigbt_Circuit_Fault = FALSE;
        }

        /*************************电机温度采样电路故障**********************************/
       if ((ad_obj.V_Temp_Motor1.Digital_Value > 3800U) && (Param_Cfg_Data.str.sensor_motor1))
       {
           u16_Tmotor_check_cnt++;
           if (u16_Tmotor_check_cnt > 100U)
           {
               Diagnose_Fault.bit.Tmotor_Circuit_Fault = TRUE;
           }
       }
       else
       {
           u16_Tmotor_check_cnt = 0;
           Diagnose_Fault.bit.Tmotor_Circuit_Fault = FALSE;
       }

        /*************************母线电压采样电路故障**********************************/
        if (ad_obj.Vdc.Digital_Value > 4070U)
        {
            u16_Vbus_check_cnt++;
            if (u16_Vbus_check_cnt > 100U)
            {
                Diagnose_Fault.bit.Vbus_Circuit_Fault = TRUE;
            }
        }
        else
        {
            u16_Vbus_check_cnt = 0;
            Diagnose_Fault.bit.Vbus_Circuit_Fault = FALSE;
        }

        /*************************扭矩校验故障**********************************/
        /*if ((((torque_ctrl.f32_Torque_Cmd_Filter - torque_ctrl.f32_Torque_FeedBack) > 20.0f)
         || ((torque_ctrl.f32_Torque_Cmd_Filter - torque_ctrl.f32_Torque_FeedBack) < -20.0f))
         && (System_Fault.all != 0U) && (System_Warn.all != 0U))
        {
            u16_trq_check_cnt++;
            if (u16_trq_check_cnt > 1000U)
            {
                u16_trq_check_cnt = 0;
                Diagnose_Fault.bit.Trq_Check_Fault = TRUE;
            }
        }
        else
        {
            u16_trq_check_cnt = 0;
            Diagnose_Fault.bit.Trq_Check_Fault = FALSE;
        }*/
        /*************************转矩命令超限故障**********************************/
       /* if (work_cmd.Torque_Cmd > (torque_ctrl.f32_Torque_Limit_Value + 15.0f))
        {
            u16_max_trq_check_cnt++;
            if (u16_max_trq_check_cnt > 100U)
            {
                u16_max_trq_check_cnt = 0;
                Diagnose_Fault.bit.Max_Trq_Check_Fault = TRUE;
            }
        }
        else
        {
            u16_max_trq_check_cnt = 0;
            Diagnose_Fault.bit.Max_Trq_Check_Fault = FALSE;
        }*/
        /*************************油门电路故障**********************************/
		// if ((ad_obj.V_Acc1.Digital_Value > 3440) || (ad_obj.V_Acc1.Digital_Value < 491))
		// {
		//     u16_Acc_check_cnt ++;
		//     if (u16_Acc_check_cnt >= 10U)                         /*10ms*/
		//     {
		//         Diagnose_Fault.bit.Acc_Circuit_Fault = TRUE;
		//     }
		// }
		// else
		// {
		//     u16_Acc_check_cnt = 0;
		//     Diagnose_Fault.bit.Acc_Circuit_Fault = FALSE;
		// }
    }
#endif
}

/*********************************************************************
 * 功能描述：控制板低压电源计算及故障诊断函数
 * 输入参数：电压电压值
 * 输出参数：故障标志
 ********************************************************************/
void Low_Vol_Fault_Check(void)
{
#if 0
    static Uint16 u16_vol_15v_cnt = 0;
    static Uint16 u16_vol_12v_high_cnt = 0;
    static Uint16 u16_vol_12v_low_cnt = 0;
    static Uint16 u16_vol_5v_cnt = 0;
    static Uint16 u16_vol_v_bat_cnt = 0;

    if (check_self.u16_Over_Flag == 1U)
    {
        /****************************12V电压过压故障***************************/
        if (ad_avrg.P12V > (16.0))
        {
        	u16_vol_12v_high_cnt++;
            if (u16_vol_12v_high_cnt > 100U)
            {
                Diagnose_Fault.bit.Vol_12V_High_Fault = TRUE;
            }
        }
        else
        {
        	u16_vol_12v_high_cnt = 0;
            Diagnose_Fault.bit.Vol_12V_High_Fault = FALSE;
        }

        /****************************12V电压欠压故障***************************/
        if (ad_avrg.P12V < (6.0))
        {
        	u16_vol_12v_low_cnt++;
            if (u16_vol_12v_low_cnt > 100U)
            {
                Diagnose_Fault.bit.Vol_12V_Low_Fault = TRUE;
            }
        }
        else
        {
        	u16_vol_12v_low_cnt = 0;
            Diagnose_Fault.bit.Vol_12V_Low_Fault = FALSE;
        }

        /****************************15V电压故障***************************/

        if ((ad_avrg.P15V < (13.0)) || (ad_avrg.P15V > (17.0)))
        {
        	u16_vol_15v_cnt++;
            if (u16_vol_15v_cnt > 100U)
            {
                Diagnose_Fault.bit.Vol_15V_Fault = TRUE;
            }
        }
        else
        {
        	u16_vol_15v_cnt = 0;
            Diagnose_Fault.bit.Vol_15V_Fault = FALSE;
        }

        /****************************5V电压故障***************************/

        if ((ad_avrg.P5V < (4.0)) || (ad_avrg.P5V > (6.0)))
        {
        	u16_vol_5v_cnt++;
            if (u16_vol_5v_cnt > 100U)
            {
                Diagnose_Fault.bit.Vol_5V_Fault = TRUE;
            }
        }
        else
        {
        	u16_vol_5v_cnt = 0;
            Diagnose_Fault.bit.Vol_5V_Fault = FALSE;
        }

//        /****************************电池电压故障***************************/

//        if ((ad_avrg.VKey < (6.0)) || (ad_avrg.VKey > (16.0)))
//        {
//        	u16_vol_v_bat_cnt++;
//            if (u16_vol_v_bat_cnt > 100U)
//            {
//                Diagnose_Fault.bit.Vol_V_BAT_Fault = TRUE;
//            }
//        }
//        else
//        {
//        	u16_vol_v_bat_cnt = 0;
//            Diagnose_Fault.bit.Vol_V_BAT_Fault = FALSE;
//        }
    }
#endif
}

/*********************************************************************
 * 功能描述：过温故障检测
 * 输入参数：温度值
 * 输出参数：故障标志
 ********************************************************************/
void Temp_Fault_Check(void)
{
//	if (Diagnose_Fault.bit.Tpcu_Circuit_Fault == FALSE)
//	{
//	    if (ad_avrg.Temp_HS > Param_Cfg_Data.str.heatsink_limit_stop)
//	    {
//	        System_Fault.bit.Tpcu_Over_Fault = TRUE;
//	        System_Warn.bit.Tpcu_Warn = FALSE;
//	    }
//	    else if (ad_avrg.Temp_HS > Param_Cfg_Data.str.heatsink_limit_start)
//	    {
//	        System_Warn.bit.Tpcu_Warn = TRUE;
//	    }
//	    else
//	    {
//	        System_Warn.bit.Tpcu_Warn = FALSE;
//	        System_Fault.bit.Tpcu_Over_Fault = FALSE;
//	    }
//    }
//	if(0 == FL_GPIO_ReadInputPin(GPIOD, FL_GPIO_PIN_3))
//	{
//		System_Fault.bit.Batter_12V_Fault = 1;
//	}


	if (Diagnose_Fault.bit.Tigbt_Circuit_Fault == FALSE)
    {
	    if (ad_avrg.Temp_IGBT > Param_Cfg_Data.str.Tigbt_limit_stop)
	    {
	        System_Fault.bit.Tigbt_Over_Fault = TRUE;
	        System_Warn.bit.Tigbt_Warn  = FALSE;
	    }
	    else if (ad_avrg.Temp_IGBT >= Param_Cfg_Data.str.Tigbt_limit_start)
	    {
	        System_Warn.bit.Tigbt_Warn = TRUE;
	    }
	    else
	    {
	        System_Warn.bit.Tigbt_Warn  = FALSE;
	        System_Fault.bit.Tigbt_Over_Fault = FALSE;
	    }
    }

	if (Diagnose_Fault.bit.Tmotor_Circuit_Fault == FALSE)
	{
	    if (ad_avrg.Temp_Motor_Big > Param_Cfg_Data.str.motor_limit_stop)
	    {
	        System_Fault.bit.Tmotor_Over_Fault = TRUE;
	        System_Warn.bit.Tmotor_Warn = FALSE;
	    }
	    else if (ad_avrg.Temp_Motor_Big > Param_Cfg_Data.str.motor_limit_start)
	    {
	        System_Warn.bit.Tmotor_Warn = TRUE;
	    }
	    else
	    {
	        System_Warn.bit.Tmotor_Warn = FALSE;
	        System_Fault.bit.Tmotor_Over_Fault = FALSE;
	    }
	}
}

/*********************************************************************
 * 功能描述：过压，欠压故障检测
 * 输入参数：母线电压
 * 输出参数：故障标志
 ********************************************************************/
void Vol_Fault_Check(void)
{
	if((VEHICLE == Param_Cfg_Data.str.command_source) && ((0 == CanBus_Receive.u16_VCU_Key_State) || (0 == CanBus_Receive.u16_Igbt_Enable_Cmd)))
	{
		System_Warn.bit.Vbus_Under_Warn = FALSE;
		System_Fault.bit.Vbus_Under_Fault = FALSE;
	}
	else
	{
        if (ad_avrg.Vdc < (CtrlCmd.udc_lower_limit_stop))
		{
			if (Precharge_Data.precharge_over_flag == 1)
			{
				System_Fault.bit.Vbus_Under_Fault = TRUE;     /*欠压故障*/
				System_Warn.bit.Vbus_Under_Warn = FALSE;
			}
		}
        else if (ad_avrg.Vdc < (CtrlCmd.udc_lower_limit_start))
		{
			if (Precharge_Data.precharge_over_flag == 1)
			{
				System_Warn.bit.Vbus_Under_Warn = TRUE;     /*欠压警告*/
			}
		}
		else
		{
			System_Warn.bit.Vbus_Under_Warn = FALSE;
			System_Fault.bit.Vbus_Under_Fault = FALSE;
		}
	}

    if (ad_avrg.Vdc > (CtrlCmd.udc_up_limit_stop))
	{
		System_Fault.bit.Vbus_Over_Fault = TRUE;           /*过压故障*/
		System_Warn.bit.Vbus_Over_Warn  = FALSE;
	}
    else if (ad_avrg.Vdc > (CtrlCmd.udc_up_limit_start))
	{
		System_Warn.bit.Vbus_Over_Warn = TRUE;            /*过压警告*/
	}
	else
	{
		System_Fault.bit.Vbus_Over_Fault = FALSE;
		System_Warn.bit.Vbus_Over_Warn = FALSE;
	}
}

/*********************************************************************
 * 功能描述：过速故障检测
 * 输入参数：速度值
 * 输出参数：故障标志
 ********************************************************************/
void Speed_Fault_Check(void)
{
    if (speed_calc.Speed_20ms_ABS > (Param_Cfg_Data.str.speed_limit_stop))
    {
        System_Fault.bit.Speed_Over_Fault = TRUE;          /*电机超速故障*/
        System_Warn.bit.Speed_Warn = FALSE;
    }
    else if (speed_calc.Speed_20ms_ABS > (Param_Cfg_Data.str.speed_limit_start))
    {
        System_Warn.bit.Speed_Warn = TRUE;                /*电机超速警告*/
    }
    else
    {
        System_Warn.bit.Speed_Warn = FALSE;
        System_Fault.bit.Speed_Over_Fault = FALSE;
    }
}

/*********************************************************************
 * 功能描述：相电流过载检测
 * 输入参数：相电流值
 * 输出参数：故障标志
 ********************************************************************/
void Phase_Fault_Check(void)
{
    float Iphase_limit_start = ((float)Param_Cfg_Data.str.Iphase_limit_start);

    if ((System_Fault.bit.Ia_Sensor_Fault == FALSE) && (System_Fault.bit.Ib_Sensor_Fault == FALSE) 
        && (System_Fault.bit.Ic_Sensor_Fault == FALSE) && (System_Fault.bit.Batter_12V_Fault == FALSE))
	{
		if((Param_Cfg_Data.str.sample_mode==ABC_SAMPLE) || (Param_Cfg_Data.str.sample_mode==AB_SAMPLE) || (Param_Cfg_Data.str.sample_mode==AC_SAMPLE))
		{
			if (((ad_obj.Ia.Value) > Iphase_limit_start) || ((ad_obj.Ia.Value) < -Iphase_limit_start))
			{
				System_Warn.bit.Ia_Warn = TRUE;
			}
			else
			{
				if (ABS(torque_ctrl.f32_Torque_Cmd_Filter) < (3.0f))
				{
					System_Warn.bit.Ia_Warn = FALSE;
				}
			}
		}

		if((Param_Cfg_Data.str.sample_mode==ABC_SAMPLE) || (Param_Cfg_Data.str.sample_mode==AB_SAMPLE) || (Param_Cfg_Data.str.sample_mode==BC_SAMPLE))
		{
			if (((ad_obj.Ib.Value) > Iphase_limit_start) || ((ad_obj.Ib.Value) < -Iphase_limit_start))
			{
				System_Warn.bit.Ib_Warn = TRUE;
			}
			else
			{
				if (ABS(torque_ctrl.f32_Torque_Cmd_Filter) < (3.0f))
				{
					System_Warn.bit.Ib_Warn = FALSE;
				}
			}
		}

		if((Param_Cfg_Data.str.sample_mode==ABC_SAMPLE) || (Param_Cfg_Data.str.sample_mode==BC_SAMPLE) || (Param_Cfg_Data.str.sample_mode==AC_SAMPLE))
		{
			if (((ad_obj.Ic.Value) > Iphase_limit_start) || ((ad_obj.Ic.Value) < -Iphase_limit_start))
			{
				System_Warn.bit.Ic_Warn = TRUE;
			}
			else
			{
				if (ABS(torque_ctrl.f32_Torque_Cmd_Filter) < (3.0f))
				{
					System_Warn.bit.Ic_Warn = FALSE;
				}
			}
		}
	}
}




/*********************************************************************
 * 功能描述：缺相检测
 * 输入参数：相电流值
 * 输出参数：故障标志
 ********************************************************************/

uint32_t IaDigital_Up = 0;
uint32_t IaDigital_Down = 0;
uint32_t IbDigital_Up = 0;
uint32_t IbDigital_Down = 0;
uint32_t IcDigital_Up = 0;
uint32_t IcDigital_Down = 0;


int32_t Ia_Diff = 0;
int32_t Ib_Diff = 0;
int32_t Ic_Diff = 0;
int32_t IsPhaseMax=0;
int32_t IsPhaseMin=0;
uint16_t Cnt_Detection_time = 1000; // 检测时间
uint16_t Cnt_PowerOnDetectionDelayTime = 1;//单位为s最大可设置值为8s
uint16_t Cnt_PowerOnDetectionDelay = 0;//延时计数器计算为Cnt_PowerOnDetectionDelayTime*PWMPrd，最大值为65535.
int32_t IsPhasediff = 0;

uint16_t IaDigital_Max = 0;
uint16_t IaDigital_Min = 4096;
uint16_t IbDigital_Max = 0;
uint16_t IbDigital_Min = 4096;
uint16_t IcDigital_Max = 0;
uint16_t IcDigital_Min = 4096;
uint16_t LostIaPhase = 0;
uint16_t LostIbPhase = 0;
uint16_t LostIcPhase = 0;
void CurrentDetectionInit(void)
{
	static uint16_t InitState = 1;
	if(InitState == 1)
	{
		InitState = 0;
		Cnt_PowerOnDetectionDelay =Cnt_PowerOnDetectionDelayTime * pwmprdchg.PwmPrdReg;
		Fault_LossPhase.InjectUAmp = Param_Cfg_Data.str.rms_fault_set_rsv12;    /*注入电压幅值*/
		Fault_LossPhase.InjectUfrq = Param_Cfg_Data.str.rms_fault_set_rsv13;    /*注入频率*/
		Fault_LossPhase.dtheta_hfi = (float32)((float32)Fault_LossPhase.InjectUfrq / Pwm_freq);
		Fault_LossPhase.InjectVpk = (float32)((float32)Fault_LossPhase.InjectUAmp / ((float32)Param_Cfg_Data.str.base_udc / 1.73205080757f));
	}
}
void HfiInJect(void)
{
//		Fault_LossPhase.InjectUAmp = Param_Cfg_Data.str.rms_fault_set_rsv12;    /*注入电压幅值*/
//		Fault_LossPhase.InjectUfrq = Param_Cfg_Data.str.rms_fault_set_rsv13;    /*注入频率*/
//		Fault_LossPhase.dtheta_hfi = (float32)((float32)Fault_LossPhase.InjectUfrq / Pwm_freq);
//		Fault_LossPhase.InjectVpk = (float32)((float32)Fault_LossPhase.InjectUAmp / ((float32)Param_Cfg_Data.str.base_udc / 1.73205080757f));
		Fault_LossPhase.InjectUd = (Fault_LossPhase.InjectVpk * _IQ20cosPU(sensorless_hfi.theta_hfi));
		Fault_LossPhase.InjectUq = 0;
		Fault_LossPhase.theta_hfi = RadSignedPU(Fault_LossPhase.theta_hfi + Fault_LossPhase.dtheta_hfi);
}



void CurrentDetection(void)
{
	
	static float32_t IaDigital = 0;
	static float32_t IbDigital = 0;
	static float32_t IcDigital = 0;

	static uint32_t Cnt=0;
	
	if(Cnt < Cnt_Detection_time)
	{
		Cnt++;
		if(ad_obj.Ia.Digital_Value > ad_obj.Ia.Offset)
		{
			IaDigital_Up += ad_obj.Ia.Digital_Value;
		}
		else
		{
			IaDigital_Down += ad_obj.Ia.Digital_Value;
		}
		
		if(ad_obj.Ib.Digital_Value > ad_obj.Ib.Offset)
		{
			IbDigital_Up += ad_obj.Ib.Digital_Value;
		}
		else
		{
			IbDigital_Down += ad_obj.Ib.Digital_Value;
		}
		
		if(ad_obj.Ic.Digital_Value > ad_obj.Ic.Offset)
		{
			IcDigital_Up += ad_obj.Ic.Digital_Value;
		}
		else
		{
			IcDigital_Down += ad_obj.Ic.Digital_Value;
		}
		
		Max(ad_obj.Ia.Digital_Value,&IaDigital_Max,&IaDigital_Min);
		Max(ad_obj.Ib.Digital_Value,&IbDigital_Max,&IbDigital_Min);
		Max(ad_obj.Ic.Digital_Value,&IcDigital_Max,&IcDigital_Min);

	}
	else
	{
		IaDigital = IaDigital_Up + IaDigital_Down;
		IbDigital = IbDigital_Up + IbDigital_Down;
		IcDigital = IcDigital_Up + IcDigital_Down;
		
		Ia_Diff =IaDigital - ad_obj.Ia.Offset * Cnt;
		Ib_Diff =IbDigital - ad_obj.Ib.Offset * Cnt;
		Ic_Diff =IcDigital - ad_obj.Ic.Offset * Cnt;

		if(Ia_Diff<10*Cnt)
		{
			LostIaPhase=1;
		}
		if(Ib_Diff<10*Cnt)
		{
			LostIbPhase=1;
		}
		if(Ic_Diff<10*Cnt)
		{
			LostIcPhase=1;
		}
		if((LostIaPhase == 1) || (LostIbPhase == 1) || (LostIcPhase == 1))
		{
			System_Fault.bit.LossPhase_Fault = TRUE;
		}
		UP16MAX(IsPhaseMax,Ia_Diff,Ib_Diff,Ic_Diff);
		UP16MIN(IsPhaseMin,Ia_Diff,Ib_Diff,Ic_Diff);
		IsPhasediff = IsPhaseMax - IsPhaseMin;
		IaDigital_Up = 0;
		IaDigital_Down = 0;
		IbDigital_Up = 0;
		IbDigital_Down = 0;
		IcDigital_Up = 0;
		IcDigital_Down = 0;
		Cnt = 0;
	}
}

void Lost_Phase_Fault_Check(void)
{
	static uint16_t Cnt_LowSpeed_u16=0;
	static uint16_t Cnt_Speed_u16 = 0;
	CurrentDetectionInit();
if(Param_Cfg_Data.str.command_source == ANALOG)
{
	if((System_Fault.bit.LossPhase_Fault == FALSE) && (Cnt_PowerOnDetectionDelayTime == 0))
	{
			Cnt_LowSpeed_u16++;
			if(Cnt_LowSpeed_u16 < Cnt_Detection_time)//&&(ABS(torque_ctrl.f32_Torque_FeedBack) < 2)
			{
					 if(speed_calc.Speed_20ms_ABS < Param_Cfg_Data.str.zero_torque_work_speed)
						{
							HfiInJect();
							Fault_LossPhase.InjectId = 0;
							if(work_state.u16_Work_State == STANDBY)
							{
									work_cmd_source.runComd = 1;
									work_cmd_source.Mode_Cmd = cTorqueLoopMode;
							}
						}
						else if((work_cmd_core.Isd_Cmd * work_cmd_core.Isd_Cmd + work_cmd_core.Isq_Cmd * work_cmd_core.Isq_Cmd)<5)
						{
								Fault_LossPhase.InjectUd = 0;
								Fault_LossPhase.theta_hfi = 0;
								Fault_LossPhase.InjectId = (-5);
						}
						CurrentDetection();
			}
			else if(Cnt_LowSpeed_u16<(Cnt_Detection_time+3000))
			{
					Fault_LossPhase.InjectUd = 0;
					Fault_LossPhase.theta_hfi = 0;
					Fault_LossPhase.InjectId = 0;
			}
			else
			{
					Cnt_LowSpeed_u16=0;
			}
	}
	else
	{
		Fault_LossPhase.InjectUd = 0;
		Fault_LossPhase.theta_hfi = 0;
		Fault_LossPhase.InjectId = 0;
	  if(Cnt_PowerOnDetectionDelayTime > 0)
		{
				Cnt_PowerOnDetectionDelayTime--;
		}
	}
}
else
{
			Fault_LossPhase.InjectUd = 0;
			Fault_LossPhase.InjectUq = 0;
			Fault_LossPhase.theta_hfi = 0;
			Fault_LossPhase.InjectId = 0;
}
}
/*********************************************************************
 * 功能描述：CAN通讯故障检测
 * 输入参数：None
 * 输出参数：故障标志
 ********************************************************************/
void Can_Fault_Check(void)
{
    static Uint16 can_receive_count = 0;

    if(Param_Cfg_Data.str.command_source == VEHICLE)
	{
		if (Can_Fault.u16_Can_Fault_Enable == 1U)
		{
			// if (ECanaRegs.CANES.bit.BO == 0x01U)
			// {
			// 	/*  INIT_ECANB();*/
			// }

			if (Can_Fault.Can_Rece_Fault_Flag == 0U)
			{
				can_receive_count++;
				if (can_receive_count >= 300U)  //CAN通讯故障判断时间改为3s
				{
					can_receive_count = 0;
					System_Fault.bit.Can_Bus_Fault = 1;
					if (Can_Fault.Can_Rece_Fault_Flag == 0U)
					{
						/*INIT_ECANB();*/
//						MF_CAN_Init();
					}
				}
			}
			else
			{
				Can_Fault.Can_Rece_Fault_Flag = 0;
				can_receive_count = 0;
				System_Fault.bit.Can_Bus_Fault = 0;
			}
		}
		else
		{
			if(Can_Fault.Can_Rece_Fault_Flag == 1)
			{
			   System_Fault.bit.Can_Bus_Fault = 0;
			}
		}
	}
    else if(Param_Cfg_Data.str.command_source == TESTBED)
    {
		// if (ECanaRegs.CANES.bit.BO == 0x01U)
		// {
		// 	/*  INIT_ECANB();*/
		// }

		if (Can_Fault.Calibrate_Fault_Flag == 0U)
		{
			can_receive_count++;
			if (can_receive_count >= 210U)
			{
				can_receive_count = 0;
				System_Fault.bit.Can_Bus_Fault = 1;
				if (Can_Fault.Calibrate_Fault_Flag == 0U)
				{
				  /*INIT_ECANB();*/
//					MF_CAN_Init();
				}
			}
		}
		else
		{
			Can_Fault.Calibrate_Fault_Flag = 0;
			can_receive_count = 0;
			System_Fault.bit.Can_Bus_Fault = 0;
		}
	}
	else if (Param_Cfg_Data.str.command_source == ANALOG)
	{
		Can_Fault.Calibrate_Fault_Flag = 0;
		can_receive_count = 0;
		System_Fault.bit.Can_Bus_Fault = 0;
	}
}

/*********************************************************************
 * 功能描述：旋变故障检测
 * 输入参数：None
 * 输出参数：故障标志
 ********************************************************************/
void Resolver_Fault_Check(void)
{
#if 0
	Uint16 AU6805_Err_Code1 = 0;
	Uint16 AU6805_Err_Code2 = 0;
	Uint16 AU6805_Err_Code3 = 0;
	Uint16 i = 0;
	static Uint16 AU6805_Err_Cnt = 0;

	if (1U == Gpio_Input_Signal.str.Gpio_6805_Errhold.signal)
	{
		AU6805_Err_Code3 = Gpio_Input_Signal.str.Gpio_6805_Errdc3.signal;
		AU6805_Err_Code2 = Gpio_Input_Signal.str.Gpio_6805_Errdc2.signal;
		AU6805_Err_Code1 = Gpio_Input_Signal.str.Gpio_6805_Errdc1.signal + (AU6805_Err_Code2 << 1) + (AU6805_Err_Code3 << 2);
		if (AU6805_Err_Code1 != 0)
		{
			AU6805_Err_Cnt++;
			if (AU6805_Err_Cnt >= 3)
			{
				AU6805_Err_Cnt = 3;
				System_Fault.bit.Position_Fault = TRUE;
			}
		}
		else
		{
			System_Fault.bit.Position_Fault = FALSE;
	    }

		GPIO_setLow(&gpio,GPIO_6805_ERRSTB);
		for(i=0;i<35U;i++);
		GPIO_setHigh(&gpio,GPIO_6805_ERRSTB);
	}
	else
	{
		AU6805_Err_Cnt = 0;
		System_Fault.bit.Position_Fault = FALSE;
	}
#endif
}

/*********************************************************************
 * 功能描述：故障综合判断
 * 输入参数：故障标志
 * 输出参数：故障处理标志
 ********************************************************************/
void Fault_Mode_Manage(void)
{
	if(cSingleBoardMode == work_cmd_source.Mode_Cmd)
	{
		fault_handle.u16_Close_Pwm_Flag = 0;
		fault_handle.u16_Torque_Zero_Flag = 0;
	}
#if 1
	else if(cAgeingMode == work_cmd_source.Mode_Cmd)
	{
		if (((interrupt_Fault.all & 0x07) != 0) || ((System_Fault.all & 0x026F65FF) != 0) || ((Diagnose_Fault.all & 0x0000F85F) != 0))
		{
			fault_handle.u16_Close_Pwm_Flag = 1;
		}
		else
		{
			fault_handle.u16_Close_Pwm_Flag = 0;
			fault_handle.u16_Torque_Zero_Flag = 0;
		}
	}
	else
	{
		if ((interrupt_Fault.all != 0) || ((System_Fault.all & 0x020F80FF) != 0) || (Diagnose_Fault.all != 0))
		{
			fault_handle.u16_Close_Pwm_Flag = 1;
		}
		else
		{
			if (System_Fault.all != 0)
			{
				fault_handle.u16_Close_Pwm_Flag = 0;
				fault_handle.u16_Torque_Zero_Flag = 1;
			}
			else
			{
				fault_handle.u16_Close_Pwm_Flag = 0;
				fault_handle.u16_Torque_Zero_Flag = 0;
			}
		}
	}
#else
	else
    {
	    if (((interrupt_Fault.all & 0x07) != 0) || ((System_Fault.all & 0x02CF65FF) != 0) || ((Diagnose_Fault.all & 0x0000F85F) != 0))
	    {
	        fault_handle.u16_Close_Pwm_Flag = 1;
	    }
	    else
	    {
	        fault_handle.u16_Close_Pwm_Flag = 0;
	        fault_handle.u16_Torque_Zero_Flag = 0;
	    }
    }
#endif
}

#endif

