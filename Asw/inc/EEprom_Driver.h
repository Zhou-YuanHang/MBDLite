#ifndef EEPROM_DRIVER_H
#define EEPROM_DRIVER_H
/*===== 文件引用  ====================*/
// #include "DSP2803x_Device.h"     // DSP2803x Headerfile Include File
// #include "DSP2803x_Examples.h"

#define FRAM_WREN   0x06
#define FRAM_WRDI   0x04
#define FRAM_RDSR   0x05
#define FRAM_WRSR   0x01
#define FRAM_READ   0x03
#define FRAM_WRITE  0x02


#define FM25W64 1
#define FM_TARGET FM25W64

#if FM_TARGET == FM25W64
#define FRAM_SIZE (64/8)  // 64K bits 8K Bytes
#endif

// 单位为字节
#define FRAM_ADDR_BEGIN 0x0000
#define FRAM_ADDR_END 	(FRAM_SIZE*1024)
#define CONFIGUE_VALID_ADDR    (2*(FRAM_ADDR_BEGIN+4)) // 配置有效性地址

//FRAM区域划分
#define FRAM_END_ADDR_PARA_CONFIG 	0x0201  //参数配置区末地址   257个字
#define WORD_NUM_PARA_CONFIG 	((FRAM_END_ADDR_PARA_CONFIG-FRAM_ADDR_BEGIN+1)/2) //参数配置字的个数 257个


#define FRAM_CHECK_ADDR  0x250

#define FRAM_DATA_VALID_ADDR  0x252

#define FRAM_STA_INTER_FAULT_DATA  0x260
#define FRAM_END_INTER_FAULT_DATA  0x16FF
#define INTER_FAULT_DATA_STEP	   0x2C

#define FRAM_STA_TASK_FAULT_DATA  0x1700
#define FRAM_END_TASK_FAULT_DATA  0x196F
#define TASK_FAULT_DATA_STEP	  0x34

#define FRAM_STA_FAULT_FLAG  0x1970
#define FRAM_END_FAULT_FLAG  0x1993
#define FAULT_FLAG_DATA_STEP 0x0C

#define FRAM_FAULT_CNT_ADDR	0x1994



#ifdef EEPROM_DRIVER_C
	#define EEPROM_DRIVER_EXTERN
#else
	#define EEPROM_DRIVER_EXTERN  extern
#endif

EEPROM_DRIVER_EXTERN void Eeprom_Wren(void);
EEPROM_DRIVER_EXTERN void Eeprom_Wrdi(void);
EEPROM_DRIVER_EXTERN Uint16 Eeprom_Rdsr(void);
EEPROM_DRIVER_EXTERN void Eeprom_Wrsr(Uint16 data);
EEPROM_DRIVER_EXTERN void Eeprom_WriteByte (Uint16 address, Uint16 data);
EEPROM_DRIVER_EXTERN Uint16 Eeprom_ReadByte (Uint16 address);
EEPROM_DRIVER_EXTERN void Eeprom_WriteWord_Continue(Uint16 address,Uint16 data);//连续写一个字
EEPROM_DRIVER_EXTERN Uint16 Eeprom_ReadWord_Continue(Uint16 address);//连续读一个字
//EEPROM_DRIVER_EXTERN void Fram_WriteByteArray_Continue(Uint16 address, Uint16 *p_array, Uint16 length);
EEPROM_DRIVER_EXTERN void Eeprom_ReadByteArray_Continue(Uint16 address, Uint16 * p_array, Uint16 length);
EEPROM_DRIVER_EXTERN void Eeprom_WriteWordArray_Continue(Uint16 address, Uint16 *p_array, Uint16 length);
EEPROM_DRIVER_EXTERN void Eeprom_ReadWordArray_Continue(Uint16 address, Uint16 * p_array, Uint16 length);


#endif


