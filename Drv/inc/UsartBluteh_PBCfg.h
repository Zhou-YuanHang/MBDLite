#ifndef USARTBLUTEH_PBCFG_H
#define USARTBLUTEH_PBCFG_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

#define UART   				 0
#define UART_VIRTUALSCOPES   1
#define UART_DMA   			 2
#define UARTMODE			UART_DMA//0表示普通串口  1表示DMA虚拟示波器  2表示DMA串口

/*===== 变量定义 =======================*/


#ifdef USARTBLUTEH_PBCFG_C
	#define USARTBLUTEH_PBCFG_EXTERN
#else
	#define USARTBLUTEH_PBCFG_EXTERN  extern
#endif


//extern char	m_au8RxBuf[APP_FRAME_LEN_MAX];
USARTBLUTEH_PBCFG_EXTERN void UsartBluteh_init(uint8_t* SendBuff,uint32_t sizeSend,uint8_t* RecvBuff,uint32_t sizeRecv);
USARTBLUTEH_PBCFG_EXTERN void UsartBlutehDmaTra(uint8_t* SendBuff,uint32_t size);
USARTBLUTEH_PBCFG_EXTERN int32_t DMA_BlutehRX_Config(uint8_t* SendBuff,uint32_t size);
USARTBLUTEH_PBCFG_EXTERN int32_t DMA_BlutehTX_Config(uint8_t* SendBuff,uint32_t size);
//USARTBLUTEH_PBCFG_EXTERN uint16_t UartSendFlg ;
#ifdef __cplusplus
}
#endif /* extern "C" */

#endif 
	
