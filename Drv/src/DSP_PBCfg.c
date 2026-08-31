#include "main.h"

void DSP_Cfg(void)
{
    /* Peripheral registers write unprotected */
    LL_PERIPH_WE(LL_PERIPH_ALL);
    ECUInit();
		//EMF_Init();
    CAN_PBCfg();
    PortInit();
    GPT_PBCfg();
    ADC_PBCfg();
    //Uart485_init(Protocol_Uart_Rx.data_u8,sizeof(Protocol_Uart_Rx.data_u8),Protocol_Uart_Rx.data_u8,sizeof(Protocol_Uart_Rx.data_u8));
	  EMBCfg();
		PWM_Init();
		WDT_PBCfgInit();
		CMP_config();
//		TmrAConfig();
		I2C_InitCfg();
    /* Peripheral registers write protected */
    LL_PERIPH_WP(LL_PERIPH_ALL);
		EFMBlc_init();
}

