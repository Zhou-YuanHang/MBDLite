#include "main.h"
//#include "EcuM.h"
//#include "hc32_ll_def.h"
//#include "hc32_ll.h"

/**
 * @defgroup BSP_XTAL_CONFIG BSP XTAL Configure definition
 * @{
 */
#define BSP_XTAL_PORT                    (GPIO_PORT_H)
#define BSP_XTAL_IN_PIN                  (GPIO_PIN_00)
#define BSP_XTAL_OUT_PIN                 (GPIO_PIN_01)


static void XtalInit(void)
{
    stc_clock_xtal_init_t stcXtalInit;

    /* XTAL config */
    GPIO_AnalogCmd(BSP_XTAL_PORT, BSP_XTAL_IN_PIN | BSP_XTAL_OUT_PIN, ENABLE);
    (void)CLK_XtalStructInit(&stcXtalInit);
    /* Config Xtal and Enable Xtal */
    stcXtalInit.u8State = CLK_XTAL_ON;
    stcXtalInit.u8Mode  = CLK_XTAL_MD_OSC;
    stcXtalInit.u8Drv   = CLK_XTAL_DRV_MID;
    stcXtalInit.u8StableTime = CLK_XTAL_STB_2MS;
    (void)CLK_XtalInit(&stcXtalInit);
}

/**
 * @brief  PLLH initialize
 * @param  None
 * @retval None
 */
static void PLLHInit_12M(void)
{
    stc_clock_pll_init_t stcPLLHInit;

    (void)CLK_PLLStructInit(&stcPLLHInit);
    /* PLLH config */
    /* 8MHz/M*N = 12/1*100/6 = 200MHz */
    stcPLLHInit.PLLCFGR = 0UL;
    stcPLLHInit.PLLCFGR_f.PLLM = (1UL  - 1UL);
    stcPLLHInit.PLLCFGR_f.PLLN = (100UL - 1UL);
    stcPLLHInit.PLLCFGR_f.PLLR = (4UL  - 1UL);
    stcPLLHInit.PLLCFGR_f.PLLQ = (4UL  - 1UL);
    stcPLLHInit.PLLCFGR_f.PLLP = (4UL  - 1UL);
    stcPLLHInit.u8PLLState = CLK_PLL_ON;
    stcPLLHInit.PLLCFGR_f.PLLSRC = CLK_PLL_SRC_XTAL;
    (void)CLK_PLLInit(&stcPLLHInit);
}

/**
 * @brief  PLLH initialize
 * @param  None
 * @retval None
 */
static void PLLHInit_HRC(void)
{
    stc_clock_pll_init_t stcPLLHInit;

    (void)CLK_PLLStructInit(&stcPLLHInit);
    /* PLLH config */
    /* 8MHz/M*N = 12/1*100/6 = 200MHz */
    stcPLLHInit.PLLCFGR = 0UL;
    stcPLLHInit.PLLCFGR_f.PLLM = (2UL  - 1UL);
    stcPLLHInit.PLLCFGR_f.PLLN = (100UL - 1UL);
    stcPLLHInit.PLLCFGR_f.PLLR = (4UL  - 1UL);
    stcPLLHInit.PLLCFGR_f.PLLQ = (4UL  - 1UL);
    stcPLLHInit.PLLCFGR_f.PLLP = (4UL  - 1UL);
    stcPLLHInit.u8PLLState = CLK_PLL_ON;
    stcPLLHInit.PLLCFGR_f.PLLSRC = CLK_PLL_SRC_HRC;
    (void)CLK_PLLInit(&stcPLLHInit);
}



void ECUInit(void)
{
//	stc_clock_xtal_init_t stcXtalInit;
//  stc_clock_pll_init_t stcPLLHInit;

    /* PCLK0, HCLK Max 200MHz */
    /* PCLK1, PCLK4, EX BUS Max 100MHz */
    /* PCLK2 Max 75MHz */
    /* PCLK3 Max 50MHz */
    CLK_SetClockDiv(CLK_BUS_CLK_ALL,
                    (CLK_PCLK0_DIV1 | CLK_PCLK1_DIV2 | CLK_PCLK2_DIV4 |
                     CLK_PCLK3_DIV4 | CLK_PCLK4_DIV2 | CLK_EXCLK_DIV2 |
                     CLK_HCLK_DIV1));
	  /* 3 cycles for 150 ~ 200MHz */
    (void)EFM_SetWaitCycle(EFM_WAIT_CYCLE3);
    /* 3 cycles for 150 ~ 200MHz */
    GPIO_SetReadWaitCycle(GPIO_RD_WAIT3);
	
//		    /* enable HRC */
//    (void)CLK_HrcCmd(ENABLE);
//		
//		PLLHInit_HRC();
//	

    XtalInit();
    // GPIO_AnalogCmd(BSP_XTAL_PORT, BSP_XTAL_IN_PIN | BSP_XTAL_OUT_PIN, ENABLE);
    // (void)CLK_XtalStructInit(&stcXtalInit);
    // /* Config Xtal and enable Xtal */
    // stcXtalInit.u8Mode   = CLK_XTAL_MD_OSC;
    // stcXtalInit.u8Drv    = CLK_XTAL_DRV_LOW;
    // stcXtalInit.u8State  = CLK_XTAL_ON;
    // stcXtalInit.u8StableTime = CLK_XTAL_STB_2MS;
    // (void)CLK_XtalInit(&stcXtalInit);
    PLLHInit_12M();
    // (void)CLK_PLLStructInit(&stcPLLHInit);
    // /*VCO = (12/1)*50 = 600MHz    VCO = (8/1)*100 = 800MHz*/
    // stcPLLHInit.u8PLLState = CLK_PLL_ON;
    // stcPLLHInit.PLLCFGR = 0UL;
    // stcPLLHInit.PLLCFGR_f.PLLM = 1UL - 1UL;
    // stcPLLHInit.PLLCFGR_f.PLLN = 100UL - 1UL;//100
    // stcPLLHInit.PLLCFGR_f.PLLP = 4UL - 1UL;//4
    // stcPLLHInit.PLLCFGR_f.PLLQ = 4UL - 1UL;//4
    // stcPLLHInit.PLLCFGR_f.PLLR = 4UL - 1UL;//4
    // stcPLLHInit.PLLCFGR_f.PLLSRC = CLK_PLL_SRC_XTAL;
    // (void)CLK_PLLInit(&stcPLLHInit);

    // /* Highspeed SRAM, SRAM0 set to 0 Read/Write wait cycle */
    // SRAM_SetWaitCycle((SRAM_SRAMH | SRAM_SRAM0), SRAM_WAIT_CYCLE0, SRAM_WAIT_CYCLE0);
    // /* SRAMB set to 1 Read/Write wait cycle */
    // SRAM_SetWaitCycle(SRAM_SRAMB, SRAM_WAIT_CYCLE1, SRAM_WAIT_CYCLE1);
    CLK_SetSysClockSrc(CLK_SYSCLK_SRC_PLL);


}


void WDT_PBCfgInit(void)
{
        stc_wdt_init_t stcWdtInit;

    /* WDT configuration */
    stcWdtInit.u32CountPeriod   = WDT_CNT_PERIOD4096;
    stcWdtInit.u32ClockDiv      = WDT_CLK_DIV512;
    stcWdtInit.u32RefreshRange  = WDT_RANGE_0TO100PCT;
    stcWdtInit.u32LPMCount      = WDT_LPM_CNT_STOP;
    stcWdtInit.u32ExceptionType = WDT_EXP_TYPE_RST;
    (void)WDT_Init(&stcWdtInit);
	
	    WDT_FeedDog();
}



