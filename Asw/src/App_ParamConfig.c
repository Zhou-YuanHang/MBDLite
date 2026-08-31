#ifndef APP_PARAMCONFIG_C
#define APP_PARAMCONFIG_C

// 头文件
//============================================
#include "main.h"
#include "App_Param_Cfg_Define.h"
//FRAM首地址为0，modbus首地址为7200

// 全局变量定义
//============================================

typedef union PARAM_CFG
{
    Uint16 Para_Config_Byte[sizeof(struct PARAM_CFG_DATA_STR)/sizeof(int16)];//预留10个状态用于存储FRAM状态
		Uint8 Para_Config_Byte8[2 * sizeof(struct PARAM_CFG_DATA_STR)/sizeof(int16)];//预留10个状态用于存储FRAM状态
}PARAM_CFG_T;
union PARAM_CFG Param_Cfg_F2E = {0};
union PARAM_CFG_DATA Param_Cfg_Data = {0};
union PARAM_CFG_DATA_F2E Param_Cfg_Data_F2E={0};
Uint16 Para_Config_Byte[2*WORD_NUM_PARA_CONFIG];

Uint16 Param_Cfg_Data_Update_Flag[((WORD_NUM_PARA_CONFIG-1)/16)+1]; /* 参数更新标志 */

Uint16 crc_value16bit;//crc校验码

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：参数配置初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Param_Cfg_Init(void)
{
	// Uint16 CRC_value;
    Uint16 i = 0;
		Uint16 FlashStateFlg = 0;
		Uint16 FlashStateCrc = 0;
     Uint16 eeprom_status = 0;
    // Uint16 eeprom_data = 0;
     Uint16 eeprom_first_flag = 0;
     static	Uint16 *p_BYTE;
    crc_value16bit =0xffff;

    /* 复位FRAM写使能及相应状态 */
	for(i=0; i<(((WORD_NUM_PARA_CONFIG-1)/16)+1); i++)   // 初始化参数更新 ，数组大小32
	{
		Param_Cfg_Data_Update_Flag[i] = 0;
	}
	//初始化配置命令和状态
	for(i=(WORD_NUM_PARA_CONFIG-10);i<(WORD_NUM_PARA_CONFIG);i++)
	{
		Param_Cfg_Data.array[i] = 0;
	}

#if PARAM_SOURCE == EEPROM
    eeprom_status = Eeprom_Rdsr();

    Eeprom_WriteWord_Continue(FRAM_CHECK_ADDR,0x55AA);
    eeprom_data = Eeprom_ReadWord_Continue(FRAM_CHECK_ADDR);

    if((eeprom_status == 0xFF) || (eeprom_data != 0x55AA))
    {
    	Diagnose_Fault.bit.Eeprom_Fault = 1;
    }
    else
    {
    	Diagnose_Fault.bit.Eeprom_Fault = 0;
    	eeprom_data = Eeprom_ReadWord_Continue(FRAM_DATA_VALID_ADDR);
    	if(eeprom_data != 0x55AA)
    	{
    		eeprom_first_flag = 1;
    	}
    	else
    	{
    		eeprom_first_flag = 0;
    	}
    }
#endif

#if PARAM_SOURCE == EEPROM
    if(Diagnose_Fault.bit.Eeprom_Fault == 0)
    {
    	if(eeprom_first_flag == 0)
    	{
    		p_BYTE=(Uint16 *)(&Para_Config_Byte[0]);

			/* 读取FRAM中参数配置区的数据 */
			CRC_value = Eeprom_ReadWord_Continue(FRAM_END_ADDR_PARA_CONFIG+1);//地址为500  0x1F4  读取参数配置区的crc校验码

			Eeprom_ReadByteArray_Continue(FRAM_ADDR_BEGIN,p_BYTE,2*(WORD_NUM_PARA_CONFIG));//读取FRAM中参数配置区的数据
			for(i=0;i<(2*WORD_NUM_PARA_CONFIG);i++)   //CRC校验   按字节校验
			{
				crc_value16bit= Crc_Caculate(crc_value16bit, *(p_BYTE+i));
			}

			if( crc_value16bit!= CRC_value )//crc校验出错
			{
				/* 写入Flash数据 出厂恢复*/
				//参数配置区

				for(i=0;i<(WORD_NUM_PARA_CONFIG-10);i++)
				{
					Param_Cfg_Data.array[i] = Param_Cfg_Data_Init[i];
					Para_Config_Byte[i] = Param_Cfg_Data_Init[i];
				}
				Eeprom_WriteWord_Continue(CONFIGUE_VALID_ADDR,1); // 置位 配置有效性状态位,1表示无效
				Param_Cfg_Data.str.configue_valid = 1;

				/* FRAM写入默认数据 ,来自flash*/
				Eeprom_WriteWordArray_Continue(FRAM_ADDR_BEGIN,Para_Config_Byte,WORD_NUM_PARA_CONFIG);
				Eeprom_WriteWord_Continue(CONFIGUE_VALID_ADDR,0); // 复位完毕 配置有效

				//crc校验
				crc_value16bit=0xffff;
				Eeprom_ReadByteArray_Continue(FRAM_ADDR_BEGIN,Para_Config_Byte,2*WORD_NUM_PARA_CONFIG);//读取FRAM中参数配置区的数据
				for(i=0;i<2*(WORD_NUM_PARA_CONFIG);i++)   //CRC校验
				{
					crc_value16bit= Crc_Caculate(crc_value16bit, Para_Config_Byte[i]);
				}
				Eeprom_WriteWord_Continue(FRAM_END_ADDR_PARA_CONFIG+1,crc_value16bit);//重新校验后的CRC校验码存入

				Param_Cfg_Data.str.configue_valid = 0;

				Param_Cfg_Data.str.eeprom_status = 0; // 复位至正常
				Param_Cfg_Data.str.ram_status = 0;  // 复位至正常
			}
			else//crc校验正常，读入FRAM中的数据
			{
				for(i=0;i<(WORD_NUM_PARA_CONFIG-10);i++)
				{
				   Param_Cfg_Data.array[i] = (*(p_BYTE+2 * i) )+ ((*(p_BYTE+2 * i +1))<<8);
				}
			}
    	}
    	else
    	{
    		for(i=0;i<(WORD_NUM_PARA_CONFIG-10);i++)
    		{
    		    Param_Cfg_Data.array[i] = Param_Cfg_Data_Init[i];
    		    Para_Config_Byte[i] = Param_Cfg_Data_Init[i];
    		}
    		Eeprom_WriteWord_Continue(CONFIGUE_VALID_ADDR,1); // 置位 配置有效性状态位,1表示无效
    		Param_Cfg_Data.str.configue_valid = 1;

    		/* FRAM写入默认数据 ,来自flash*/
    		Eeprom_WriteWordArray_Continue(FRAM_ADDR_BEGIN,Para_Config_Byte,WORD_NUM_PARA_CONFIG);
    		Eeprom_WriteWord_Continue(CONFIGUE_VALID_ADDR,0); // 复位完毕 配置有效

    		//crc校验
    		crc_value16bit=0xffff;
    		Eeprom_ReadByteArray_Continue(FRAM_ADDR_BEGIN,Para_Config_Byte,2*WORD_NUM_PARA_CONFIG);//读取FRAM中参数配置区的数据
    		for(i=0;i<2*(WORD_NUM_PARA_CONFIG);i++)   //CRC校验
    		{
    			crc_value16bit= Crc_Caculate(crc_value16bit, Para_Config_Byte[i]);
    		}
    		Eeprom_WriteWord_Continue(FRAM_END_ADDR_PARA_CONFIG+1,crc_value16bit);//重新校验后的CRC校验码存入

    		Eeprom_WriteWord_Continue(FRAM_DATA_VALID_ADDR,0x55AA);

    		Param_Cfg_Data.str.configue_valid = 0;

    		Param_Cfg_Data.str.eeprom_status = 0; // 复位至正常
    		Param_Cfg_Data.str.ram_status = 0;  // 复位至正常
    	}
    }
    else
    {
    	for(i=0;i<(WORD_NUM_PARA_CONFIG-10);i++)
    	{
    		Param_Cfg_Data.array[i] = Param_Cfg_Data_Init[i];
    	}
    }
#elif PARAM_SOURCE == FLASH
	for(i=0;i<(WORD_NUM_PARA_CONFIG-10);i++)
	{
		Param_Cfg_Data.array[i] = Param_Cfg_Data_Init[i];
	}
#elif PARAM_SOURCE == FLASH2EEPROM

	EFM_ReadWordArray_Continue(FLASH_WRITE_FLAG_ADDR,(uint8_t*)&FlashStateFlg,4);
	if(FlashStateFlg != 0x55AA)
	{
		eeprom_first_flag = 1;
	}
	else
	{
		eeprom_first_flag = 0;
	}
	
	if(eeprom_first_flag == 0)
	{
		EFM_ReadWordArray_Continue(FLASH_WRITE_CRC16_ADDR,(uint8_t*)&FlashStateCrc,4);
		EFM_ReadWordArray_Continue(FLASH_WRITE_CRC16_ADDR+4,(uint8_t *)Param_Cfg_F2E.Para_Config_Byte8,(sizeof(Param_Cfg_F2E.Para_Config_Byte8)/sizeof(Uint8)));
		p_BYTE=(Uint16 *)(&Param_Cfg_F2E.Para_Config_Byte[0]);
		crc_value16bit = 0xFFFF;
		for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)   //CRC校验   按字节校验
		{
			crc_value16bit= Crc_Caculate(crc_value16bit, *(p_BYTE+i));
		}
		if(crc_value16bit != FlashStateCrc)
		{
			for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)
				{
					Param_Cfg_Data.array[i] = Param_Cfg_Data_Init[i];
					Param_Cfg_Data_F2E.array16[i] = Param_Cfg_Data_Init[i];
				}
			Param_Cfg_Data.str.configue_valid = 1;
			crc_value16bit = 0xFFFF;
			for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)   //CRC校验   按字节校验
			{
				crc_value16bit= Crc_Caculate(crc_value16bit, *(p_BYTE+i));
			}
			ParamWrite((uint8_t*)&FLASH_WRITE_FLAG,(uint8_t*)&crc_value16bit,(uint8_t *)Param_Cfg_Data_F2E.array8,sizeof(Param_Cfg_Data_F2E.array8)/sizeof(Uint8));
			
			Param_Cfg_Data.str.configue_valid = 0;

		  Param_Cfg_Data.str.eeprom_status = 0; // 复位至正常
			Param_Cfg_Data.str.ram_status = 0;  // 复位至正常
		}
		else
		{
				for(i=0;i<(WORD_NUM_PARA_CONFIG-10);i++)
				{
				   //Param_Cfg_Data.array[i] = (*(p_BYTE+2 * i) )+ ((*(p_BYTE+2 * i +1))<<8);
					Param_Cfg_Data.array[i] = *p_BYTE++;
				}
		}
	}
	else
	{
		crc_value16bit = 0xFFFF;
		for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)   //CRC校验   按字节校验
		{
			crc_value16bit= Crc_Caculate(crc_value16bit, *(p_BYTE+i));
		}
		for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)
		{
			Param_Cfg_Data.array[i] = Param_Cfg_Data_Init[i];
			Param_Cfg_Data_F2E.array16[i] = Param_Cfg_Data_Init[i];
		}
		ParamWrite((uint8_t*)&FLASH_WRITE_FLAG,(uint8_t*)&crc_value16bit,(uint8_t *)Param_Cfg_Data_F2E.array8,sizeof(Param_Cfg_Data_F2E.array8)/sizeof(Uint8));
	}
	
#else
	
#endif 
    //软件版本写入
	Param_Cfg_Data.str.soft_version = SOFTVERSION;

}

#if PARAM_SOURCE == EEPROM || PARAM_SOURCE == FLASH
/*********************************************************************
 * 功能描述：参数配置
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Param_Cfg(Uint16 addr_in,int16 data_in)
{
	Uint16 i,j;
	crc_value16bit=0xffff;

	/* 写入RAM */
	if( (addr_in>=7200) && (addr_in<(7200+WORD_NUM_PARA_CONFIG)) ) // 防止写入溢出
	{
		Param_Cfg_Data.array[addr_in - 7200] = data_in;
		Param_Cfg_Data_Update_Flag[(addr_in-7200)/16] |= 1U<<( (addr_in-7200)%16 );
	}

	/* 更新FRAM */
	if(1 == Param_Cfg_Data.str.eeprom_wr_en)//FRAM写使能
	{
		if(1 != Param_Cfg_Data.str.eeprom_status)//fram中数据正常
		{
			Eeprom_WriteWord_Continue(CONFIGUE_VALID_ADDR,1); // 置位 配置有效性状态位,1表示无效
			Param_Cfg_Data.str.configue_valid = 1;
			/* 检测是否有数据更新 并更新FRAM */
			for(i=0; i<(((WORD_NUM_PARA_CONFIG-1)/16)+1); i++)
			{
				if(Param_Cfg_Data_Update_Flag[i] > 0)
				{
					for(j=0; j<16; j++)
					{
						if((Param_Cfg_Data_Update_Flag[i] & (1<<j)) > 0)
						{
							Eeprom_WriteWord_Continue(FRAM_ADDR_BEGIN+i*16*2+j*2,Param_Cfg_Data.array[i*16+j]);
						}
					}
					Param_Cfg_Data_Update_Flag[i] = 0; // 更新完毕 复位更新标志
				}
			}
			Eeprom_WriteWord_Continue(CONFIGUE_VALID_ADDR,0); // 复位完毕 配置有效
			Param_Cfg_Data.str.configue_valid = 0;
			//crc校验
			Eeprom_ReadByteArray_Continue(FRAM_ADDR_BEGIN,Para_Config_Byte,2*WORD_NUM_PARA_CONFIG);//读取FRAM中参数配置区的数据
			for(i=0;i<2*(WORD_NUM_PARA_CONFIG);i++)   //CRC校验
			{
				crc_value16bit= Crc_Caculate(crc_value16bit, Para_Config_Byte[i]);
			}
            Eeprom_WriteWord_Continue(FRAM_END_ADDR_PARA_CONFIG+1,crc_value16bit);//重新校验后的CRC校验码存入

		}

		Param_Cfg_Data.str.eeprom_wr_en = 0; // 清FRAM更新命令
	}

	/* 在停机状态 复位FRAM */
	if(1 == Param_Cfg_Data.str.eeprom_recover)
	{
	  	if(0 == Param_Cfg_Data.str.motor_status) //控制器停机
	   	{
			Eeprom_WriteWord_Continue(CONFIGUE_VALID_ADDR,1); // 置位 配置有效性状态位,1表示无效
			Param_Cfg_Data.str.configue_valid = 1;

			for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)
			{
			   Para_Config_Byte[i] = Param_Cfg_Data_Init[i];
			}
			//memcpy(Para_Config_Byte,p_flash,WORD_NUM_PARA_CONFIG);	 //拷贝flash中的数据到数组中
            /* FRAM写入默认数据 ,来自flash*/
            Eeprom_WriteWordArray_Continue(FRAM_ADDR_BEGIN,Para_Config_Byte,WORD_NUM_PARA_CONFIG);
			Eeprom_WriteWord_Continue(CONFIGUE_VALID_ADDR,0); // 复位完毕 配置有效

			//crc校验
			crc_value16bit=0xffff;
			Eeprom_ReadByteArray_Continue(FRAM_ADDR_BEGIN,Para_Config_Byte,2*WORD_NUM_PARA_CONFIG);//读取FRAM中参数配置区的数据
			for(i=0;i<2*(WORD_NUM_PARA_CONFIG);i++)   //CRC校验
			{
			  	crc_value16bit= Crc_Caculate(crc_value16bit, Para_Config_Byte[i]);
			}
            Eeprom_WriteWord_Continue(FRAM_END_ADDR_PARA_CONFIG+1,crc_value16bit);//重新校验后的CRC校验码存入


			Param_Cfg_Data.str.configue_valid = 0;

			Param_Cfg_Data.str.eeprom_status = 0; // 复位至正常
			Param_Cfg_Data.str.ram_status = 0;  // 复位至正常
         	/* 装载至RAM中  */
         	Eeprom_ReadWordArray_Continue(FRAM_ADDR_BEGIN,Param_Cfg_Data.array,(WORD_NUM_PARA_CONFIG-10));//读取FRAM中参数配置区的数据

		}
	 	Param_Cfg_Data.str.eeprom_recover = 0; // 清复位命令
	}
}
#endif
/*********************************************************************
 * 功能描述：参数配置
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Param_FLASH_Cfg(Uint16 addr_in,int16 data_in)
{
	Uint16 i,j;
	crc_value16bit=0xffff;
   static	Uint16 *p_BYTE;
	/* 写入RAM */
	if( (addr_in>=7200) && (addr_in<(7200+WORD_NUM_PARA_CONFIG)) ) // 防止写入溢出
	{
		Param_Cfg_Data.array[addr_in - 7200] = data_in;
		Param_Cfg_Data_Update_Flag[(addr_in-7200)/16] |= 1U<<( (addr_in-7200)%16 );
	}
if(TRUE != work_cmd_core.runComd)
{
		/* 更新FRAM */
	if(1 == Param_Cfg_Data.str.eeprom_wr_en)//FRAM写使能
	{

			Param_Cfg_Data.str.configue_valid = 1;
			for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)
			{
			   Param_Cfg_F2E.Para_Config_Byte[i] = Param_Cfg_Data.array[i];
			}
			for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)   //CRC校验
			{
				crc_value16bit= Crc_Caculate(crc_value16bit, Param_Cfg_Data.array[i]);
			}
			ParamWrite((uint8_t*)&FLASH_WRITE_FLAG,(uint8_t*)&crc_value16bit,(uint8_t *)Param_Cfg_F2E.Para_Config_Byte8,sizeof(Param_Cfg_F2E.Para_Config_Byte8)/sizeof(Uint8));

			Param_Cfg_Data.str.configue_valid = 0;

		Param_Cfg_Data.str.eeprom_wr_en = 0; // 清FRAM更新命令
	}

	/* 在停机状态 复位FRAM */
	if(1 == Param_Cfg_Data.str.eeprom_recover)
	{
	  	if(0 == Param_Cfg_Data.str.motor_status) //控制器停机
	   	{
			Param_Cfg_Data.str.configue_valid = 1;
			for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)
			{
			   Param_Cfg_F2E.Para_Config_Byte[i] = Param_Cfg_Data_Init[i];
			}
			//crc校验
			crc_value16bit=0xffff;
			for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)   //CRC校验
			{
			  	crc_value16bit= Crc_Caculate(crc_value16bit, Param_Cfg_F2E.Para_Config_Byte[i]);
			}
			ParamWrite((uint8_t*)&FLASH_WRITE_FLAG,(uint8_t*)&crc_value16bit,(uint8_t *)Param_Cfg_F2E.Para_Config_Byte8,2*sizeof(Param_Cfg_F2E.Para_Config_Byte8)/sizeof(Uint8));
		
			EFM_ReadWordArray_Continue(FLASH_WRITE_CRC16_ADDR+4,(uint8_t *)Param_Cfg_F2E.Para_Config_Byte8,(sizeof(Param_Cfg_F2E.Para_Config_Byte8)/sizeof(Uint8)));
			p_BYTE=(Uint16 *)(&Param_Cfg_F2E.Para_Config_Byte[0]);
			for(i=0;i<(WORD_NUM_PARA_CONFIG);i++)
			{
				Param_Cfg_Data.array[i] = *p_BYTE++;
			}
			Param_Cfg_Data.str.configue_valid = 0;
			Param_Cfg_Data.str.eeprom_status = 0; // 复位至正常
			Param_Cfg_Data.str.ram_status = 0;  // 复位至正常

		}
	 	Param_Cfg_Data.str.eeprom_recover = 0; // 清复位命令
	}
}

}
/*********************************************************************
 * 功能描述：参数配置
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Param_Write_Handle()
{
	Uint16 i = 0;
	Uint16 address = 0;
	Uint16 data = 0;

	if(etheta.OverFlag == 1)
	{
		theta_calc.pos_init = etheta.ZeroP;
		address = 7338;
		data = etheta.ZeroP;
		Param_Cfg_Data.str.eeprom_wr_en = 1;

		#if PARAM_SOURCE == FLASH2EEPROM
		Param_FLASH_Cfg(address,data);
		#else 
		Param_Cfg(address,data);
		#endif
		etheta.OverFlag = 0;
		etheta.SendFlag = 1;
	}

	if(calibrate.param_data_write == 1)
	{
		if(calibrate.param_write_address[0] != 0)
		{
			address = calibrate.param_write_address[0];
			data = calibrate.param_write_data[0];

			for(i=0;i<9;i++)
			{
				calibrate.param_write_address[i] = calibrate.param_write_address[i+1];
				calibrate.param_write_data[i] = calibrate.param_write_data[i+1];
			}
			calibrate.param_write_address[9] = 0;
			calibrate.param_write_data[9] = 0;

			if((calibrate.param_data_write_eeprom == 1) && (calibrate.param_write_address[0] == 0))
			{
				Param_Cfg_Data.str.eeprom_wr_en = 1;
				calibrate.param_data_write_eeprom = 0;
				calibrate.param_data_write = 0;
			}
			#if PARAM_SOURCE == FLASH2EEPROM
			Param_FLASH_Cfg(address,data);
			#else 
			Param_Cfg(address,data);
			#endif
			for(i=0;i<10;i++)
			{
				if(calibrate.param_read_address[i] == 0)
				{
					calibrate.param_read_address[i] = address;
					break;
				}
			}
			calibrate.param_data_read = 1;
		}
	}

	if(calibrate.param_data_reset == 1)
	{
		Param_Cfg_Data.str.eeprom_recover = 1;
		calibrate.param_data_reset = 0;
		#if PARAM_SOURCE == FLASH2EEPROM
		Param_FLASH_Cfg(0,0);
		#else 
		Param_Cfg(0,0);
		#endif
	}
}
/*********************************************************************
 * 功能描述：参数配置数据获取
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
int16 Get_Param_Cfg_Data_Array(Uint16 addr_temp)
{
	/* 配置参数RAM校验 */

	return Param_Cfg_Data.array[addr_temp];
}

/*********************************************************************
 * 功能描述：CRC校验计算
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
Uint16 Crc_Caculate(Uint16 crc_temp, Uint16 input_data)
{
	Uint16 i = 0;
	crc_temp = crc_temp ^ input_data;

	for (i=0;i<8;i++)
	{
		if ((crc_temp & 0x0001)>0)
		{
		    crc_temp = crc_temp >> 1;
		    crc_temp = crc_temp ^ 0xa001;
		}
		else
		{
		    crc_temp = crc_temp >> 1;
		}
	}
    return(crc_temp);
}

/*********************************************************************
 * 功能描述：参数更新
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Param_Update(void)
{
    sensorless_smo.Kslide = (Param_Cfg_Data.str.rms_fault_set_rsv15);
    sensorless_smo.Ksat = (0.1f * Param_Cfg_Data.str.rms_fault_set_rsv16);
    sensorless_smo.invKsat = ((1.0f) / sensorless_smo.Ksat);

    sensorless_smo.lemf = (0.1f * Param_Cfg_Data.str.rms_fault_set_rsv14);
    sensorless_smo.ex.Ld = (0.0001f * Param_Cfg_Data.str.motor_lsd);
    sensorless_smo.ex.Lq = (0.0001f * Param_Cfg_Data.str.motor_ulsq);
    sensorless_smo.ex.Lav = (sensorless_smo.ex.Ld + sensorless_smo.ex.Lq) * 0.5f;
    sensorless_smo.ex.Ldiff = sensorless_smo.ex.Ld - sensorless_smo.ex.Lq;
    if(sensorless_smo.ex.Ldiff < 0)
    {
        sensorless_smo.ex.Ldiff = 0;
    }
    sensorless_smo.ex.Rs = (0.01f * Param_Cfg_Data.str.res_stator);
    sensorless_smo.ex.k1 = (sensorless_smo.Ts / sensorless_smo.ex.Lav);                            // Ts/Ld
    sensorless_smo.ex.k2 = (1.0f)- (sensorless_smo.ex.Rs * sensorless_smo.ex.k1);                // 1-Ts*Rs/Ls
    sensorless_smo.ex.k3 = (sensorless_smo.Ts * (sensorless_smo.ex.Ldiff / sensorless_smo.ex.Ld));
//    sensorless_smo.ex.k2 = _IQ20exp(_IQ20mpy((_IQ20div((-sensorless_smo.ex.Rs),sensorless_smo.ex.Lav)),sensorless_smo.Ts));
//    sensorless_smo.ex.k1 = _IQ20mpy((_IQ20div(_IQ20(1),sensorless_smo.ex.Rs)),(_IQ20(1) - sensorless_smo.ex.k2));

    pid_pll.Kp = (0.001f * Param_Cfg_Data.str.smo_pll_kp);
    pid_enc_pll.Kp = (0.001f * Param_Cfg_Data.str.smo_pll_kp);
    pid_enc_pll.Ki = (enc_angle.Ts * Param_Cfg_Data.str.smo_pll_ki);

    hfi_pid_iq.Kp  = ((float32)Param_Cfg_Data.str.hfi_id_kp);
    hfi_pid_iq.Ki  = ((float32)Param_Cfg_Data.str.hfi_id_ki);
    hfi_pid_id.Kp = hfi_pid_iq.Kp;
    hfi_pid_id.Ki = hfi_pid_iq.Ki;
    cro_sat.Kp = hfi_pid_iq.Kp;
    cro_sat.Ki = hfi_pid_iq.Ki * sensorless_hfi.Ts;
}

#endif


