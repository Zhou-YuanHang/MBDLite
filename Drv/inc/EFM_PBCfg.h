#ifndef EFM_PBCFG_H
#define EFM_PBCFG_H


#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define FLASH_WRITE_FLAG_ADDR  0x3E000
#define FLASH_WRITE_CRC16_ADDR  0x3E004


#ifdef  EFM_PBCFG_H_DEFINE
    #define EFM_PBCFG_H_EXTERN
#else
    #define EFM_PBCFG_H_EXTERN  extern
#endif

/*===== 变量定义 =======================*/
EFM_PBCFG_H_EXTERN	uint16_t FLASH_WRITE_FLAG;
/*===== 函数定义 =======================*/
EFM_PBCFG_H_EXTERN void EMF_Init(void);
EFM_PBCFG_H_EXTERN void DisableInterrput(void);
EFM_PBCFG_H_EXTERN void EnableInterrput(void);
EFM_PBCFG_H_EXTERN int32_t EFM_WriteWord(uint32_t SrcAddr,uint32_t word);
EFM_PBCFG_H_EXTERN int32_t EFM_WriteWordArray_Continue(uint32_t SrcAddr, uint8_t *DesAddr,int32_t size);
EFM_PBCFG_H_EXTERN int32_t EFM_ReadWorld(uint32_t SrcAddr, uint8_t *DesAddr,int32_t size);
EFM_PBCFG_H_EXTERN int32_t EFM_ReadWordArray_Continue(uint32_t SrcAddr, uint8_t *DesAddr,int32_t size);
EFM_PBCFG_H_EXTERN int32_t EFM_Erase_Sector(uint16_t sectorNum);
EFM_PBCFG_H_EXTERN void ParamWrite(uint8_t *DesAddr,uint8_t *DesAddr1,uint8_t *DesAddr2,uint32_t size);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif

