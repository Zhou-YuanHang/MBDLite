#include "main.h"

#define CHIP_ADDR    (0x54>>1)    //  芯片地址

#define  START_CMD        0x0A
#define  START_NORMAL     0x0B
#define  COPY_MTP2REG     0x58
#define  COPY_REG2MTP     0x39
#define  BULK_ERASE       0x5D
#define  READ_STATUS      0xA0
#define  MTP_ERASE        0x5C

#define  READ_MTP         0x50
#define  WRITE_MTP        0x5F

#define  READ_SFR         0x30
#define  WRITE_SFR        0x3F

#define  WRITE            0x00
#define  READ             0x01


/* Define port and pin for SDA and SCL */
#define I2C_SCL_PORT                    (GPIO_PORT_B)
#define I2C_SCL_PIN                     (GPIO_PIN_08)
#define I2C_SDA_PORT                    (GPIO_PORT_B)
#define I2C_SDA_PIN                     (GPIO_PIN_07)
#define I2C_GPIO_SCL_FUNC               (GPIO_FUNC_49)
#define I2C_GPIO_SDA_FUNC               (GPIO_FUNC_48)

#define I2C_UNIT                        (CM_I2C1)
#define I2C_BAUDRATE                    (100000UL)
#define BSP_I2C_TIMEOUT         (0x40000U)
/* I2C address mode */
#define I2C_ADDR_MD_7BIT                (0U)
#define I2C_ADDR_MD_10BIT               (1U)
/* Config I2C address mode: I2C_ADDR_MD_7BIT or I2C_ADDR_MD_10BIT */
#define I2C_ADDR_MD                     (I2C_ADDR_MD_7BIT)

#define I2C_SENDTIMEOUT									200
#define I2C_RECTIMEOUT									200
union data_union
{
	uint8_t data_u8[4];
	uint16_t data_u16[2];
	float data_float;
};

union data_union ReadBuffer;
union data_union WriteBuffer;

uint16_t Eddy_Current_Reg[96]={0};
uint16_t Eddy_SFR_Reg[32]={0};
static uint8_t cmd = 0;
static uint8_t IIC_WriteBuffer[4];
static uint8_t IIC_ReadBuffer[4];
static uint8_t addr = 0;
static uint8_t data[2];
static uint8_t err = 0;
static uint8_t PowerOnFlag = 0;

static uint32_t pwr_time = 10000;
static uint32_t Dly_time = 5000;
static uint8_t CMD_Mode = 0;


/**
 * @brief  Master transmit data
 *
 * @param  [in] u16DevAddr          The slave address
 * @param  [in] au8Data             The data array
 * @param  [in] u32Size             Data size
 * @param  [in] u32Timeout          Time out count
 * @retval int32_t:
 *            - LL_OK:              Success
 *            - LL_ERR_TIMEOUT:     Time out
 */
static int32_t I2C_Master_Transmit(uint16_t u16DevAddr, uint8_t const au8Data[], uint32_t u32Size, uint32_t u32Timeout)
{
    int32_t i32Ret;
		__disable_irq();
    I2C_Cmd(I2C_UNIT, ENABLE);
    I2C_SWResetCmd(I2C_UNIT, ENABLE);
    I2C_SWResetCmd(I2C_UNIT, DISABLE);
    i32Ret = I2C_Start(I2C_UNIT, u32Timeout);
    if (LL_OK == i32Ret) {
#if (I2C_ADDR_MD == I2C_ADDR_MD_10BIT)
        i32Ret = I2C_Trans10BitAddr(I2C_UNIT, u16DevAddr, I2C_DIR_TX, u32Timeout);
#else
        i32Ret = I2C_TransAddr(I2C_UNIT, u16DevAddr, I2C_DIR_TX, u32Timeout);
#endif

        if (LL_OK == i32Ret) {
            i32Ret = I2C_TransData(I2C_UNIT, au8Data, u32Size, u32Timeout);
        }
    }

    (void)I2C_Stop(I2C_UNIT, u32Timeout);
    I2C_Cmd(I2C_UNIT, DISABLE);
		__enable_irq();
    return i32Ret;
}

/**
 * @brief  Master receive data
 *
 * @param  [in] u16DevAddr          The slave address
 * @param  [in] au8Data             The data array
 * @param  [in] u32Size             Data size
 * @param  [in] u32Timeout          Time out count
 * @retval int32_t:
 *            - LL_OK:              Success
 *            - LL_ERR_TIMEOUT:     Time out
 */
static int32_t I2C_Master_Receive(uint16_t u16DevAddr, uint8_t au8Data[], uint32_t u32Size, uint32_t u32Timeout)
{
    int32_t i32Ret;
		__disable_irq();
    I2C_Cmd(I2C_UNIT, ENABLE);
    I2C_SWResetCmd(I2C_UNIT, ENABLE);
    I2C_SWResetCmd(I2C_UNIT, DISABLE);
    i32Ret = I2C_Start(I2C_UNIT, u32Timeout);
    if (LL_OK == i32Ret) {
        if (1UL == u32Size) {
            I2C_AckConfig(I2C_UNIT, I2C_NACK);
        }

#if (I2C_ADDR_MD == I2C_ADDR_MD_10BIT)
        i32Ret = I2C_Trans10BitAddr(I2C_UNIT, u16DevAddr, I2C_DIR_RX, u32Timeout);
#else
        i32Ret = I2C_TransAddr(I2C_UNIT, u16DevAddr, I2C_DIR_RX, u32Timeout);
#endif

        if (LL_OK == i32Ret) {
            i32Ret = I2C_MasterReceiveDataAndStop(I2C_UNIT, au8Data, u32Size, u32Timeout);
        }

        I2C_AckConfig(I2C_UNIT, I2C_ACK);
    }

    if (LL_OK != i32Ret) {
        (void)I2C_Stop(I2C_UNIT, u32Timeout);
    }
    I2C_Cmd(I2C_UNIT, DISABLE);
		__enable_irq();
    return i32Ret;
}

/**
 * @brief  BSP I2C initialize
 * @param  [in] I2Cx                Pointer to I2C instance register base.
 *                                  This parameter can be a value of the following:
 *         @arg CM_I2Cx:            I2C instance register base.
 * @retval int32_t:
 *            - LL_OK:              Configure success
 *            - LL_ERR_INVD_PARAM:  Invalid parameter
 */
int32_t BSP_I2C_Init(CM_I2C_TypeDef *I2Cx)
{
    int32_t i32Ret;
    float32_t fErr;
    stc_i2c_init_t stcI2cInit;
    uint32_t I2cSrcClk;
    uint32_t I2cClkDiv;
    uint32_t I2cClkDivReg;

    I2cSrcClk = I2C_SRC_CLK;
    I2cClkDiv = I2cSrcClk / I2C_BAUDRATE / I2C_WIDTH_MAX_IMME;
    for (I2cClkDivReg = I2C_CLK_DIV1; I2cClkDivReg <= I2C_CLK_DIV128; I2cClkDivReg++) {
        if (I2cClkDiv < (1UL << I2cClkDivReg)) {
            break;
        }
    }

    (void)I2C_DeInit(I2Cx);
    (void)I2C_StructInit(&stcI2cInit);
    stcI2cInit.u32Baudrate = I2C_BAUDRATE;
//    stcI2cInit.u32SclTime  = (uint32_t)((uint64_t)180UL * ((uint64_t)I2cSrcClk / ((uint64_t)1UL << I2cClkDivReg)) / (uint64_t)1000000000UL);  /* SCL time is about 180nS in EVB board */
    stcI2cInit.u32SclTime  = 33ul;  /* SCL time is about 180nS in EVB board */
    stcI2cInit.u32ClockDiv = I2C_CLK_DIV1;
    i32Ret = I2C_Init(I2Cx, &stcI2cInit, &fErr);

    if (LL_OK == i32Ret) {
        I2C_BusWaitCmd(I2Cx, ENABLE);
        I2C_Cmd(I2Cx, ENABLE);
    }

    return i32Ret;
}

/**
 * @brief  Initializes I2C for 24CXX.
 * @param  None
 * @retval int32_t:
 *            - LL_OK:              Success
 *            - LL_ERR_INVD_PARAM:  Invalid parameter
 */
static int32_t I2C_init(void)
{
    stc_gpio_init_t stcGpioInit;
    /* Configuration I2C GPIO */
    (void)GPIO_StructInit(&stcGpioInit);
    (void)GPIO_Init(I2C_SCL_PORT, I2C_SCL_PIN, &stcGpioInit);
    (void)GPIO_Init(I2C_SDA_PORT, I2C_SDA_PIN, &stcGpioInit);
		    /* Initialize I2C port*/
    GPIO_SetFunc(I2C_SCL_PORT, I2C_SCL_PIN, I2C_GPIO_SCL_FUNC);
    GPIO_SetFunc(I2C_SDA_PORT, I2C_SDA_PIN, I2C_GPIO_SDA_FUNC);
    /* Enable I2C Peripheral*/
    FCG_Fcg1PeriphClockCmd(FCG1_PERIPH_I2C1, ENABLE);
    return BSP_I2C_Init(I2C_UNIT);
}

void I2C_InitCfg(void)
{
	(void)I2C_init();
}

uint8_t Crc5_epc(uint8_t *data, uint16_t length)
{
	uint8_t i;
  uint8_t crc = 0x48;  //initial value: 0x48 = 0x09 <<(8-5)
  while(length--)
    {
        crc ^= *data++;        // crc ^= *data; data++;
        for ( i = 0; i < 8; i++ )
        {
            if ( crc & 0x80 )
                crc = (crc << 1) ^ 0x48;        // 0x48 = 0x09<<(8-5)
            else
                crc <<= 1;
        }
    }
    return crc >> 3;
}




void CrcCompute(uint8_t * txbuffer, uint8_t size)
{
	uint8_t crc5;
	crc5 = Crc5_epc(txbuffer,size);
	txbuffer[2] = (crc5 <<3 ) | txbuffer[2];
}

uint8_t  EnChipConfigMode(void)
{
//	pwr_time = 2000;      //  上电等待时间ms,要是初始化失败(一直while循环)，可以尝试更改芯片地址和等待时间(7-11ms)
	static uint16_t  pwr_time1=1000;
	WriteBuffer.data_u8[0] = START_CMD;
	WriteBuffer.data_u8[1] = 0x00;
	WriteBuffer.data_u8[2] = 0x00;
	WriteBuffer.data_u8[3] = 0x00;

	
	CrcCompute(WriteBuffer.data_u8,sizeof(WriteBuffer)); 
	
  if(PowerOnFlag == 0)
	{
	  GPIOOutput_DGO_ECPSC_b(PIN_RESET);
		
	  DDL_DelayUS(Dly_time);
		
	  GPIOOutput_DGO_ECPSC_b(PIN_SET);
		if(pwr_time1 < pwr_time){
					pwr_time1=pwr_time1+50;
		}
	  DDL_DelayUS(pwr_time1);

	
		err = I2C_Master_Transmit(CHIP_ADDR, WriteBuffer.data_u8, 4, I2C_SENDTIMEOUT);

		DDL_DelayUS(100);
		
		WriteBuffer.data_u8[0] = READ_STATUS;
		WriteBuffer.data_u8[1] = 0x00;
		WriteBuffer.data_u8[2] = 0x00;
		WriteBuffer.data_u8[3] = 0x00;
		
		CrcCompute(WriteBuffer.data_u8,sizeof(WriteBuffer.data_u8));  
		
		err = I2C_Master_Transmit(CHIP_ADDR, WriteBuffer.data_u8, 4, I2C_SENDTIMEOUT);
		
		DDL_DelayUS(100);
		
		err = I2C_Master_Receive (CHIP_ADDR, ReadBuffer.data_u8, 4, I2C_SENDTIMEOUT);

	 CMD_Mode = ReadBuffer.data_u8[1];

	 CMD_Mode = CMD_Mode & 0x04;
	 
		if(err == 0 && CMD_Mode != 0)  
		{         
				PowerOnFlag = 1;
		}
		 DDL_DelayUS(50);
  }
	
	if(PowerOnFlag == 1)
	{
		 return 0;
	}
	else
	{
	   return 1;
	}

}
/* 0x00---0x1F  为mtp地址
   0x20---0x3F  为sfr0地址
   0x40---0x4F  为sfr1地址
   0x51---0x5F  为sfr2地址*/




uint8_t Config_register(uint8_t WR,uint8_t addr,uint8_t* data)
{
   err = 1;
	if(WRITE == WR)  //写
	{
		if(addr <= 0x1F)  //如果地址小于0x1F,则表示写MTP寄存器,写之前需要擦除相应的地址。
		{
			WriteBuffer.data_u8[0] = MTP_ERASE;               //command
			WriteBuffer.data_u8[1] = addr;    //address
			WriteBuffer.data_u8[2] = 0x00;
			WriteBuffer.data_u8[3] = 0x00;

			CrcCompute(WriteBuffer.data_u8,sizeof(WriteBuffer.data_u8)); 
			
			err = I2C_Master_Transmit(CHIP_ADDR, WriteBuffer.data_u8, 4, I2C_SENDTIMEOUT);
			
			DDL_DelayUS(100);
			
			WriteBuffer.data_u8[0] = WRITE_MTP;  //开始写MTP数据
			WriteBuffer.data_u8[1] = addr;
			WriteBuffer.data_u8[2] = data[2];
			WriteBuffer.data_u8[3] = data[3];
			CrcCompute(WriteBuffer.data_u8,sizeof(WriteBuffer.data_u8)); 
			
			err = I2C_Master_Transmit(CHIP_ADDR, WriteBuffer.data_u8, 4, I2C_SENDTIMEOUT);
		}
		else if((addr >= 0x20 || addr <= 0x4F))    //大于0x1F的是SFR寄存器地址，可以直接写,但是0x40--0x4F为sfr1寄存器，不能写。
		{
			WriteBuffer.data_u8[0] = WRITE_SFR;  
			WriteBuffer.data_u8[1] = addr;
			WriteBuffer.data_u8[2] = data[2];
			WriteBuffer.data_u8[3] = data[3];
			
			CrcCompute(WriteBuffer.data_u8,sizeof(WriteBuffer.data_u8)); 
			
			err = I2C_Master_Transmit(CHIP_ADDR, WriteBuffer.data_u8, 4, I2C_SENDTIMEOUT);
		}
		
	}
	else if(READ == WR)   // 读
	{
		if(addr < 0x20)
		{
			WriteBuffer.data_u8[0] = READ_MTP;
			WriteBuffer.data_u8[1] = addr;
			WriteBuffer.data_u8[2] = 0x00;
			WriteBuffer.data_u8[3] = 0x00;
		}
		else
		{
			WriteBuffer.data_u8[0] = READ_SFR;
			WriteBuffer.data_u8[1] = addr;
			WriteBuffer.data_u8[2] = 0x00;
			WriteBuffer.data_u8[3] = 0x00;
		}
		
		CrcCompute(WriteBuffer.data_u8,sizeof(WriteBuffer.data_u8)); 
		__disable_irq();
		err = I2C_Master_Transmit( CHIP_ADDR, WriteBuffer.data_u8, 4, I2C_SENDTIMEOUT);

		DDL_DelayUS(500);
	
		err = I2C_Master_Receive(CHIP_ADDR, ReadBuffer.data_u8, 4, I2C_RECTIMEOUT);
		__enable_irq();
	}
	
		DDL_DelayUS(50);
	
	return 0;
	
}
uint16_t Count=0;
uint16_t ReadFinishFlg=0;
uint16_t ConfigFlg=0;

uint16_t WriteMTPFlg=0;
void WriteMTPReg(void)
{
//	static uint16_t CountMTP = 0x00;
//	if((ReadFinishFlg == 0)&&(CountMTP < 0x20))
//	{
//			if((CountMTP < 0x40) && (ReadFinishFlg == 0))
//			{
//				Config_register(READ,CountMTP,0);
//				Eddy_SFR_Reg[CountMTP] = ReadBuffer.data_u16[0];
//				CountMTP ++;
//			}
//			else
//			{
//				CountMTP = 0;
//				ReadFinishFlg = 1;
//				PowerOnFlag = 0;
//			}
//	}
	if(WriteMTPFlg == 1)
	{
		WriteBuffer.data_u16[1] = 0x01;
	  Config_register(WRITE,0x0C,(uint8_t *)WriteBuffer.data_u8);
		WriteMTPFlg = 0;
	}

	
}


void WritePageReg(void)
{
	uint16_t err = 0x01;
	uint16_t PageEraseFlg = 0;
	uint16_t PageCopyMTPToSFRFlg = 0;
	uint16_t PageCopySFRToMTPFlg = 0;
	if(PageEraseFlg == 1)
	{
			WriteBuffer.data_u8[0] = BULK_ERASE;               //command
			WriteBuffer.data_u8[1] = 0x00;    //address
			WriteBuffer.data_u8[2] = 0x00;
			WriteBuffer.data_u8[3] = 0x00;
			CrcCompute(WriteBuffer.data_u8,sizeof(WriteBuffer.data_u8)); 
			err = I2C_Master_Transmit(CHIP_ADDR, WriteBuffer.data_u8, 4, I2C_SENDTIMEOUT);
	}
	if(PageCopyMTPToSFRFlg == 1)
	{
			WriteBuffer.data_u8[0] = COPY_MTP2REG;               //command
			WriteBuffer.data_u8[1] = 0x00;    //address
			WriteBuffer.data_u8[2] = 0x00;
			WriteBuffer.data_u8[3] = 0x00;
			CrcCompute(WriteBuffer.data_u8,sizeof(WriteBuffer.data_u8)); 
			err = I2C_Master_Transmit(CHIP_ADDR, WriteBuffer.data_u8, 4, I2C_SENDTIMEOUT);
	}
	if(PageCopySFRToMTPFlg == 1)
	{
			WriteBuffer.data_u8[0] = COPY_REG2MTP;               //command
			WriteBuffer.data_u8[1] = 0x00;    //address
			WriteBuffer.data_u8[2] = 0x00;
			WriteBuffer.data_u8[3] = 0x00;
			CrcCompute(WriteBuffer.data_u8,sizeof(WriteBuffer.data_u8)); 
			err = I2C_Master_Transmit(CHIP_ADDR, WriteBuffer.data_u8, 4, I2C_SENDTIMEOUT);
	}
	
}


void ReadSFRReg(void)
{
	static uint16_t CountSFR = 0x20;
	if((ReadFinishFlg == 0)&&(CountSFR < 0x40))
	{
			if((CountSFR < 0x40) && (ReadFinishFlg == 0))
			{
				Config_register(READ,CountSFR,0);
				Eddy_SFR_Reg[CountSFR-0x20] = ReadBuffer.data_u16[0];
				CountSFR ++;
			}
			else
			{
				CountSFR = 0;
				ReadFinishFlg = 1;
				PowerOnFlag = 0;
			}
	}
}
void ReadAllReg(void)
{
	if((ConfigFlg == 0)&&(0==EnChipConfigMode()))
	{
			ConfigFlg = 1;
	}
	else if(ConfigFlg == 1)
	{
			if((Count < 0x60) && (ReadFinishFlg == 0))
			{
				Config_register(READ,Count,0);
				Eddy_Current_Reg[Count] = ReadBuffer.data_u16[0];
				Count ++;
			}
			else
			{
				Count = 0;
				ReadFinishFlg = 1;
				PowerOnFlag = 0;
			}
	}
	WritePageReg();
//	WriteMTPReg();
//	ReadSFRReg();
	
}


