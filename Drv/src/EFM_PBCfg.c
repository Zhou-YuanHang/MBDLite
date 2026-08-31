#include "main.h"
#define EFM_SECTOR_NUM        (31U)
#define EFM_SECTOR_NUM30        (30U)
#define EFM_SECTOR_NUM29        (29U)

uint16_t FLASH_WRITE_FLAG = 0x55AA;
uint16_t EMF_Sector = EFM_SECTOR_NUM;
void EMF_Init(void)
{
//	  en_int_status_t flag;
			/* Register write enable for some required peripherals. */
	LL_PERIPH_WE(LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_FCG | LL_PERIPH_EFM);
    /* Enable EFM */
    EFM_Cmd(EFM_CHIP_ALL, ENABLE);
    MODIFY_REG32(CM_EFM->FWMC, EFM_FWMC_PEMOD, EFM_MD_READONLY);
    /* Wait flash ready. */
    while (SET != EFM_GetStatus(EFM_FLAG_RDY)) {
        ;
    }
    /* EFM_FWMC wirte enable */
    EFM_FWMC_Cmd(ENABLE);
    EFM_ClearStatus(EFM_FLAG_ALL);
					/* Register write protected for some required peripherals. */
	LL_PERIPH_WP(LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_FCG | LL_PERIPH_EFM);
}
__RAM_FUNC void DisableInterrput(void)
{
	NVIC_DisableIRQ(TMR4_COUNT_PEAK_IRQn);
	NVIC_DisableIRQ(MCAN_INT0_IRQn);
	NVIC_DisableIRQ(TMR0_IRQn);
	__disable_irq();
}

__RAM_FUNC void EnableInterrput(void)
//void EnableInterrput(void)
{
	NVIC_EnableIRQ(TMR4_COUNT_PEAK_IRQn);
	NVIC_EnableIRQ(MCAN_INT0_IRQn);
	NVIC_EnableIRQ(TMR0_IRQn);
	__enable_irq();
}


__RAM_FUNC int32_t EFM_WriteWordArray_Continue(uint32_t SrcAddr, uint8_t *DesAddr,int32_t size)
{
	int32_t flg=0;

	DisableInterrput();
			/* Register write enable for some required peripherals. */
	LL_PERIPH_WE(LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_FCG | LL_PERIPH_EFM);
	    /* Wait flash ready. */
    while (SET != EFM_GetStatus(EFM_FLAG_RDY)) {
        ;
    }
	/* EFM_FWMC write enable */
	EFM_FWMC_Cmd(ENABLE);
	(void)EFM_SingleSectorOperateCmd(EFM_SECTOR_NUM, ENABLE);
	
	EFM_SequenceProgram(SrcAddr,DesAddr,size);
	
	(void)EFM_SingleSectorOperateCmd(EFM_SECTOR_NUM, DISABLE);

  EFM_FWMC_Cmd(DISABLE);
	
	/* Register write protected for some required peripherals. */
	LL_PERIPH_WP(LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_FCG | LL_PERIPH_EFM);
	EnableInterrput();
	return flg;
}

__RAM_FUNC int32_t EFM_WriteWord(uint32_t SrcAddr,uint32_t word)
{
	int32_t flg=0;

	DisableInterrput();
			/* Register write enable for some required peripherals. */
	LL_PERIPH_WE(LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_FCG | LL_PERIPH_EFM);
	    /* Wait flash ready. */
    while (SET != EFM_GetStatus(EFM_FLAG_RDY)) {
        ;
    }
	/* EFM_FWMC write enable */
	EFM_FWMC_Cmd(ENABLE);
	(void)EFM_SingleSectorOperateCmd(EFM_SECTOR_NUM29, ENABLE);
	(void)EFM_SingleSectorOperateCmd(EFM_SECTOR_NUM30, ENABLE);
	EFM_ProgramWord(SrcAddr,word);
	
	(void)EFM_SingleSectorOperateCmd(EFM_SECTOR_NUM29, DISABLE);
	(void)EFM_SingleSectorOperateCmd(EFM_SECTOR_NUM30, DISABLE);
  EFM_FWMC_Cmd(DISABLE);
	
	/* Register write protected for some required peripherals. */
	LL_PERIPH_WP(LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_FCG | LL_PERIPH_EFM);
	EnableInterrput();
	return flg;
}


__RAM_FUNC int32_t EFM_ReadWordArray_Continue(uint32_t SrcAddr, uint8_t *DesAddr,int32_t size)
{
	int32_t flg=0;
	DisableInterrput();
			/* Register write enable for some required peripherals. */
	LL_PERIPH_WE(LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_FCG | LL_PERIPH_EFM);
	
	    /* Wait flash ready. */
    while (SET != EFM_GetStatus(EFM_FLAG_RDY)) {
        ;
    }
		
	/* EFM_FWMC write enable */
	EFM_FWMC_Cmd(ENABLE);
	
  /* Sector 10 disables write protection */
  (void)EFM_SingleSectorOperateCmd(EFM_SECTOR_NUM, ENABLE);
	
	(void)EFM_ReadByte(SrcAddr,DesAddr,size);
	
	(void)EFM_SingleSectorOperateCmd(EFM_SECTOR_NUM, DISABLE);
	
  EFM_FWMC_Cmd(DISABLE);
	
	/* Register write protected for some required peripherals. */
	LL_PERIPH_WP(LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_FCG | LL_PERIPH_EFM);
	
	EnableInterrput();
		
	return flg;
}
__RAM_FUNC int32_t EFM_Erase_Sector(uint16_t sectorNum)
{
	int32_t flg=0;
	uint32_t u32Addr=0;
	DisableInterrput();

		/* Register write enable for some required peripherals. */
	LL_PERIPH_WE(LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_FCG | LL_PERIPH_EFM);
		    /* Wait flash ready. */
    while (SET != EFM_GetStatus(EFM_FLAG_RDY)) {
        ;
    }
	/* EFM_FWMC write enable */
	EFM_FWMC_Cmd(ENABLE);
	
  /* Sector 10 disables write protection */
  (void)EFM_SingleSectorOperateCmd(sectorNum, ENABLE);
	
	u32Addr = EFM_SECTOR_ADDR(sectorNum);
	
	EFM_SectorErase(u32Addr);
	
	(void)EFM_SingleSectorOperateCmd(sectorNum, DISABLE);
	
  EFM_FWMC_Cmd(DISABLE);
	
		/* Register write protected for some required peripherals. */
	LL_PERIPH_WP(LL_PERIPH_PWC_CLK_RMU | LL_PERIPH_FCG | LL_PERIPH_EFM);
	EnableInterrput();
	return flg;
}
__RAM_FUNC void ParamWrite(uint8_t *DesAddr,uint8_t *DesAddr1,uint8_t *DesAddr2,uint32_t size)
//void ParamWrite(uint8_t *DesAddr,uint8_t *DesAddr1,uint8_t *DesAddr2,uint32_t size)
{
		EFM_Erase_Sector(EMF_Sector);
		DDL_DelayUS(100);
		EFM_WriteWordArray_Continue(FLASH_WRITE_FLAG_ADDR,DesAddr,4);
		DDL_DelayUS(100);
		EFM_WriteWordArray_Continue(FLASH_WRITE_CRC16_ADDR,DesAddr1,4);
		DDL_DelayUS(100);
		EFM_WriteWordArray_Continue(FLASH_WRITE_CRC16_ADDR+4,DesAddr2,size);
		DDL_DelayUS(100);
}


