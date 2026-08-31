#include "Port_PBCfg.h"


// typedef enum 
// {
//     YB_DSP=0,
// 		LED_DSP,
// 		EABS_DSP,
// 		UV_SEL_DSP,
// 		REV_SEL_DSP,
// 		SOFT_START_DSP,
// 		DC_DSP,
// 		LSP_DSP,
// 		MSP_DSP,
// 		Pgear_DSP,
// 	  PinNum
// }PortNum;

// typedef struct {
//     PortNum PinNums;       
// 		uint16_t   Port;
// 		uint16_t   Pin;
// 		uint16_t   Dir;
// } PORTCFG;

// const PORTCFG portcfg[PinNum]=
// {
// 		{YB_DSP,                       GPIO_PORT_C,     	GPIO_PIN_14,		PIN_DIR_OUT},
// 		{LED_DSP,                     GPIO_PORT_C,     	GPIO_PIN_15,		PIN_DIR_OUT},
// 		{EABS_DSP,                   GPIO_PORT_A,     	GPIO_PIN_15,		PIN_DIR_OUT},
// 		{UV_SEL_DSP,               GPIO_PORT_B,      	GPIO_PIN_03,		PIN_DIR_OUT},
// 		{REV_SEL_DSP,              GPIO_PORT_B,      	GPIO_PIN_04,		PIN_DIR_OUT},
// 		{SOFT_START_DSP,       GPIO_PORT_B,      	GPIO_PIN_05,		PIN_DIR_OUT},
// 		{DC_DSP,                      GPIO_PORT_B,				GPIO_PIN_06,		PIN_DIR_OUT},
// 		{LSP_DSP,										GPIO_PORT_B,				GPIO_PIN_07,		PIN_DIR_OUT},
// 		{MSP_DSP,										GPIO_PORT_B,				GPIO_PIN_08,		PIN_DIR_OUT},
// 		{Pgear_DSP,									GPIO_PORT_B,				GPIO_PIN_09,		PIN_DIR_OUT}
// };



// void PortCfg(void)
// {
// 	   stc_gpio_init_t stcGpioInit;
//     (void)GPIO_StructInit(&stcGpioInit);
// 		for(uint16_t i=0; i< PinNum; i++)
// 	{
// 		 stcGpioInit.u16PinState = PIN_STAT_RST;
//     stcGpioInit.u16PinDir = portcfg[i].Dir;
//     (void)GPIO_Init(portcfg[i].Port, portcfg[i].Pin, &stcGpioInit);
// 	}
// }

void PortInit(void)
{

    /* LED initialize */
//    PortCfg();
	
	stc_gpio_init_t stcGpioInit_OutPut;
	(void)GPIO_StructInit(&stcGpioInit_OutPut);
	stcGpioInit_OutPut.u16PinState = PIN_STAT_RST;
	stcGpioInit_OutPut.u16PinDir = PIN_DIR_OUT;
	//输出
	//PC
	(void)GPIO_Init(GPIO_PORT_C, GPIO_PIN_15, &stcGpioInit_OutPut);  //一线通
	(void)GPIO_Init(GPIO_PORT_C, GPIO_PIN_14, &stcGpioInit_OutPut); //485通讯输出使能口
	 stcGpioInit_OutPut.u16PinState = PIN_STAT_SET;
   stcGpioInit_OutPut.u16PinDir = PIN_DIR_OUT;
	(void)GPIO_Init(GPIO_PORT_C, GPIO_PIN_13, &stcGpioInit_OutPut);  //电涡流5v电源开关；
	//输入
	stc_gpio_init_t stcGpioInit_InPut;
	(void)GPIO_StructInit(&stcGpioInit_InPut);
	stcGpioInit_InPut.u16PullUp = PIN_PU_ON;
	stcGpioInit_InPut.u16PinDir = PIN_DIR_IN;
	stcGpioInit_InPut.u16PinDrv = PIN_HIGH_DRV;
	//PA
	(void)GPIO_Init(GPIO_PORT_A, GPIO_PIN_15, &stcGpioInit_InPut); //FD防盗
	//PB
	(void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_02, &stcGpioInit_InPut); //DP陡坡缓降
	(void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_03, &stcGpioInit_InPut); //XH预留巡航
	(void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_04, &stcGpioInit_InPut); //预留ABS
	(void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_05, &stcGpioInit_InPut); //SG2预留开关2
	(void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_06, &stcGpioInit_InPut); //倒车

	(void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_08, &stcGpioInit_InPut); //K档
	(void)GPIO_Init(GPIO_PORT_B, GPIO_PIN_10, &stcGpioInit_InPut); //BKL刹车 高低刹车兼容
	//PH
	(void)GPIO_Init(GPIO_PORT_H, GPIO_PIN_02, &stcGpioInit_InPut);  //SG1预留开关 输入

	GPIO_SetReadWaitCycle(GPIO_RD_WAIT3);

}


void IoModeSwitch(void)
{
	en_pin_state_t IoState = 0;
	IoState = GPIOInput_DGI_SG1_b();
	if( PIN_SET == (PIN_SET && IoState))
	{
		LL_PERIPH_WE(LL_PERIPH_GPIO);
		GPIO_SetDebugPort(GPIO_PIN_DEBUG,ENABLE);
		LL_PERIPH_WP(LL_PERIPH_GPIO);
	}
	else
	{
		LL_PERIPH_WE(LL_PERIPH_GPIO);
		GPIO_SetDebugPort(GPIO_PIN_DEBUG,DISABLE);
		LL_PERIPH_WP(LL_PERIPH_GPIO);
	}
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

