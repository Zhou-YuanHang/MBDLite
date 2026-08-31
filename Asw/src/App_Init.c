#ifndef APP_INIT_C
#define APP_INIT_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：应用程序初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Application_Init(void)
{
	Adc_Para_init(&ad_obj);     //AD采样数据变量初始化

	rotate_var_init(&rotate_gvar,&Param_Cfg_Data);
	//GetRotatePosInit(&rotate_gvar);//读取旋变初始值
	Calib_Enc_Init(&calib_enc);
	Enc_Angle_Init(&enc_angle);

	Calib_Enc_Init(&calib_enc1);
	Enc_Angle_Init(&enc_angle1);

	ActDischarge_Init(&actdischarge);
	Adc_Average_init(&ad_avrg);
	Can_Send_Init(&CanBus_Send);
	Can_Rece_Init(&CanBus_Receive);
	Can_Fault_Init(&Can_Fault);
	Calibrate_Init(&calibrate);
	Can_Timer_Init(&can_timer);
	Clarke_Init(&clark);
    //Anolog_Cmd_Init(&anolog_cmd);
	Work_State_Init(&work_state);
	Work_Cmd_Init(&work_cmd_vehicle);
	Work_Cmd_Init(&work_cmd_testbed);
	Work_Cmd_Init(&work_cmd_analog);
	Work_Cmd_Init(&work_cmd_source);
	Work_Cmd_Init(&work_cmd);
	Work_Cmd_Init(&work_cmd_task);
	Work_Cmd_Init(&work_cmd_core);
	Current_Ctrl_Init(&current_ctrl);
	Current_Regen_Init(&current_regen);
	DcCurrent_Init(&dccurrent);
	Motor_Decouple_Init(&decouple);
	EncMode_Init(&etheta);
	Inter_Fault_Init(&interrupt_Fault);
	Fault_Inter_Limit_Init(&fault_inter_limit);
	Sys_Fault_Init(&System_Fault);
	Sys_Fault_Init(&System_Fault_Can);
	Sys_Fault_Init(&System_Fault_Save);
	//Diagnose_Fault_Init(&Diagnose_Fault);
	Diagnose_Fault_Init(&Diagnose_Fault_Can);
	Sys_Warn_Init(&System_Warn);
	Sys_Warn_Init(&System_Warn_Can);
	Fault_handle_Init(&fault_handle);
	Fault_Save_Init(&fault_save);
	Fault_Save_Data_Init(&fault_save_data);
    Gpio_Input_Init(&Gpio_Input_Signal);
	Hill_Hold_Init(&hill_hold);
	Idq_Map_Init(&idq_map);
	Ipark_Init(&ipark);
	Low_Speed_Block_Protect_Init(&low_speed);
	Park_Init(&park);
	Pid_Parameter_Init();
	Precharge_Over_Init(&Precharge_Data);
	PwmPrdChg_Init(&pwmprdchg);
	Check_Self_Init(&check_self);
	Speed_Ctrl_Init(&speed_ctrl);
	Speed_Calc_Init(&speed_calc);
	Svpwm_Gener_Init(&svpwm);
	Sys_Timer_Init(&sys_timer);
	Theta_Calc_Init(&theta_calc);
	Torque_Ctrl_Init(&torque_ctrl);
	Vdq_Calc_Init(&vdq_calc);
	Vdq_Limit_Init(&Vdq_limit);
	vScope_Init(&vScpoe);
	Volt_Calc_Init(&volt);
	VoltLoop_Init();
	Vvvf_Ctrl_Init(&vvvf_ctrl);
	Weak_Id_Init(&weak_id);
	SIF_Data_Init();
	Sensorless_Smo_Init(&sensorless_smo);
	Sensorless_Hfi_Init(&sensorless_hfi);
    Sensorless_Switch_Init();

	Sensorless_Flux_Init(&sensorless_flux);
	LdLq_Est_Init(&ldlq_est);
    CtrlCmd_Init(&CtrlCmd);


	App_Uart_Init();

}

/*********************************************************************
 * 功能描述：DSP底层初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Dsp_Init(void)
{
	Diagnose_Fault_Init(&Diagnose_Fault);
	Param_Cfg_Init();//参数初始化
	RotateResolution_Init();//旋变分辨率选择
	//0828增加pwm开关频率限制，防止烧程序出现异常
	if(Param_Cfg_Data.str.PWMPrdChgEn == TRUE)
	{
		Pwm_freq   = Param_Cfg_Data.str.pwm_freq_low;  //计算开关频率Hz
	}
	else
	{
		Pwm_freq   = Param_Cfg_Data.str.pwm_freq_high;  //计算开关频率Hz
	}
	//0828增加pwm开关频率限制，防止烧程序出现异常
	UP16LIMIT_DEFAULT(Pwm_freq,PWM_HIGH_LIMIT,PWM_LOW_LIMIT,PWM_DEF_LIMIT);
	Pwm_Period = 1.0f/Pwm_freq;  //计算中断周期 s为单位
	Pwm_Period_reg = ((Pwm_Period * 0.5f) * MAIN_CPU_FRE * 1000000);  //I24,递增递减模式，周期值除以2
//	if(Param_Cfg_Data.str.Vehicle_Calibration_flg==1)  //仿真模式，使能JTAG及SWD模式。
//	{
//				GPIO_SetDebugPort(GPIO_PIN_DEBUG_JTAG,ENABLE);
//	}
//	else if(Param_Cfg_Data.str.Vehicle_Calibration_flg ==2) //禁用JTAG模式，此时所有的仿真口功能都配置为IO口功能。
//	{
//				GPIO_SetDebugPort(GPIO_PIN_DEBUG_JTAG,DISABLE);
//	}
//	else if(Param_Cfg_Data.str.Vehicle_Calibration_flg ==3) //仿真模式，使能SWD模式。
//	{
//				GPIO_SetDebugPort(GPIO_PIN_DEBUG_SWD,ENABLE);
//	}
//	else if(Param_Cfg_Data.str.Vehicle_Calibration_flg ==4) // 禁用SWD模式，使能IO口模式此时IO口配置为CAN通讯模式。
//	{
//				GPIO_SetDebugPort(GPIO_PIN_DEBUG_SWD,DISABLE);
//	}
}

#endif



