#ifndef CAN_PBCFG
#define CAN_PBCFG

#ifdef __cplusplus
extern "C" {
#endif
/*===== 宏定义 =======================*/

#define CAN_MAILBOX_NUM		32

#define CAN_RXMAILBOX_NUM 8
/*RX mail box*/
#define CAN_MAILBOX0_0X235		0x235UL
#define CAN_MAILBOX1_0X236		0x236UL
#define CAN_MAILBOX2_0X668		0x668UL
#define CAN_MAILBOX3_0X67B		0x67BUL
#define CAN_MAILBOX4_0X130		0x130UL
#define CAN_MAILBOX5_0X430		0x430UL
#define CAN_MAILBOX6_0X320		0x320UL

#define CAN_TXMAILBOX_NUM  10
/*tx mail box*/
#define CAN_MAILBOX64_0X212	0x212
#define CAN_MAILBOX65_0X39D	0x39D
#define CAN_MAILBOX66_0X616	0x616
#define CAN_MAILBOX67_0X68C	0x68C
#define CAN_MAILBOX68_0X310	0x310
#define CAN_MAILBOX69_0X311	0x311
#define CAN_MAILBOX70_0X312	0x312
#define CAN_MAILBOX71_0X313	0x313
#define CAN_MAILBOX72_0X314	0x314
#define CAN_MAILBOX73_0X431	0x431

#define MCAU_UNIT1                      (1U)
#define MCAN_UNIT                       (CM_MCAN1)

#define MCAN_INT0_SRC                   (INT_SRC_MCAN1_INT0)
#define MCAN_INT0_IRQn                  (MCAN1_INT0_IRQn)
#define MCAN_INT_LINE0_HANDLER          MCAN1_INT0_Handler



#ifdef  CAN_PBCFG_DEFINE
    #define CAN_PBCFG_EXTERN
#else
    #define CAN_PBCFG_EXTERN  extern
#endif

/*===== 变量定义 =======================*/

/*===== 函数定义 =======================*/

CAN_PBCFG_EXTERN void CAN_PBCfg(void);

CAN_PBCFG_EXTERN void CAN_Send(void);

CAN_PBCFG_EXTERN void BusOffRecover_10ms(void);
#ifdef __cplusplus
}
#endif /* extern "C" */


#endif