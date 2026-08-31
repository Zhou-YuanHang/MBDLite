#ifndef USART485_PBCFG_H
#define USART485_PBCFG_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

#define UART   				 0
#define UART_VIRTUALSCOPES   1
#define UART_DMA   			 2
#define UARTMODE			UART_DMA//0表示普通串口  1表示DMA虚拟示波器  2表示DMA串口

/*===== 变量定义 =======================*/


#ifdef USART485_PBCFG_C
	#define USART485_PBCFG_EXTERN
#else
	#define USART485_PBCFG_EXTERN  extern
#endif



USART485_PBCFG_EXTERN void Uart485_init(uint8_t* SendBuff,uint32_t sizeSend,uint8_t* RecvBuff,uint32_t sizeRecv);
USART485_PBCFG_EXTERN void Uart485DmaTra(uint8_t* SendBuff,uint32_t size);
USART485_PBCFG_EXTERN int32_t DMA_485RX_Config(uint8_t* SendBuff,uint32_t size);
USART485_PBCFG_EXTERN int32_t DMA_485TX_Config(uint8_t* SendBuff,uint32_t size);
//USART485_PBCFG_EXTERN uint16_t UartSendFlg ;
#ifdef __cplusplus
}
#endif /* extern "C" */

#endif 
	
