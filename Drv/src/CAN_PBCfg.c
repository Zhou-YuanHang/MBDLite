#include "main.h"

#define MCAU_UNIT_SEL MCAU_UNIT1

#if (MCAU_UNIT_SEL == MCAU_UNIT1)

#define MCAN_PERIPH_CLK (FCG1_PERIPH_MCAN1)
#define MCAN_CLK_UNIT   (CLK_MCAN1)
#define MCAN_CLK_SRC    (CLK_MCANCLK_SYSCLK_DIV5)

//#define MCAN_TX_PORT                    (GPIO_PORT_C)
//#define MCAN_TX_PIN                     (GPIO_PIN_01)
//#define MCAN_TX_PIN_FUNC                (GPIO_FUNC_56)

//#define MCAN_RX_PORT                    (GPIO_PORT_C)
//#define MCAN_RX_PIN                     (GPIO_PIN_02)
//#define MCAN_RX_PIN_FUNC                (GPIO_FUNC_57)
///* IRQ */

#define MCAN_TX_PORT     (GPIO_PORT_A)
#define MCAN_TX_PIN      (GPIO_PIN_12)
#define MCAN_TX_PIN_FUNC (GPIO_FUNC_56)

#define MCAN_RX_PORT     (GPIO_PORT_A)
#define MCAN_RX_PIN      (GPIO_PIN_11)
#define MCAN_RX_PIN_FUNC (GPIO_FUNC_57)
/* IRQ */


#endif

/* Interrupt */
#define MCAN_RX_INT_SEL MCAN_INT_RX_BUF_NEW_MSG
#define MCAN_TX_INT_SEL MCAN_INT_TX_CPLT

#define MCAN_INT0_SEL MCAN_RX_INT_SEL
#define MCAN_INT1_SEL MCAN_TX_INT_SEL

/* Message RAM */
#define MCAN_STD_FILTER_NUM (7U)
/* Each Rx buffer element size is 8+8 bytes */
#define MCAN_RX_BUF_NUM             (7U)
#define MCAN_RX_BUF_DATA_FIELD_SIZE MCAN_DATA_SIZE_8BYTE
/* Each Tx buffer element size is 8+8 bytes */
#define MCAN_TX_BUF_NUM             (10U)
#define MCAN_TX_BUF_DATA_FIELD_SIZE MCAN_DATA_SIZE_8BYTE
//#define MCAN_TX_NOTIFICATION_BUF        ((1UL << (MCAN_TX_BUF_NUM)) - 1U)

/* Filter */
#define MCAN_CFG_IGNOR (0U)
/* Accept standard frames with ID from 0x110 to 0x11F and store to Rx FIFO0 */
//#define MCAN_STD_FILTER0                {.u32IdType = MCAN_STD_ID, .u32FilterIndex = 0U, .u32FilterType = MCAN_FILTER_RANGE, \
                                         .u32FilterConfig = MCAN_FILTER_TO_RX_FIFO0, .u32FilterId1 = 0x110UL, \
                                         .u32FilterId2 = 0x11FUL,}
#define MCAN_STD_FILTER0                                                                                                                                                                               \
    {                                                                                                                                                                                                  \
        .u32IdType = MCAN_STD_ID, .u32FilterIndex = 0U, .u32FilterType = MCAN_CFG_IGNOR, .u32FilterConfig = MCAN_FILTER_TO_RX_BUF, .u32FilterId1 = CAN_MAILBOX0_0X235, .u32FilterId2 = MCAN_CFG_IGNOR, \
        .u32RxBufferIndex = MCAN_RX_BUF0                                                                                                                                                               \
    }
#define MCAN_STD_FILTER1                                                                                                                                                                               \
    {                                                                                                                                                                                                  \
        .u32IdType = MCAN_STD_ID, .u32FilterIndex = 1U, .u32FilterType = MCAN_CFG_IGNOR, .u32FilterConfig = MCAN_FILTER_TO_RX_BUF, .u32FilterId1 = CAN_MAILBOX1_0X236, .u32FilterId2 = MCAN_CFG_IGNOR, \
        .u32RxBufferIndex = MCAN_RX_BUF1                                                                                                                                                               \
    }
#define MCAN_STD_FILTER2                                                                                                                                                                               \
    {                                                                                                                                                                                                  \
        .u32IdType = MCAN_STD_ID, .u32FilterIndex = 2U, .u32FilterType = MCAN_CFG_IGNOR, .u32FilterConfig = MCAN_FILTER_TO_RX_BUF, .u32FilterId1 = CAN_MAILBOX2_0X668, .u32FilterId2 = MCAN_CFG_IGNOR, \
        .u32RxBufferIndex = MCAN_RX_BUF2                                                                                                                                                               \
    }
#define MCAN_STD_FILTER3                                                                                                                                                                               \
    {                                                                                                                                                                                                  \
        .u32IdType = MCAN_STD_ID, .u32FilterIndex = 3U, .u32FilterType = MCAN_CFG_IGNOR, .u32FilterConfig = MCAN_FILTER_TO_RX_BUF, .u32FilterId1 = CAN_MAILBOX3_0X67B, .u32FilterId2 = MCAN_CFG_IGNOR, \
        .u32RxBufferIndex = MCAN_RX_BUF3                                                                                                                                                               \
    }
#define MCAN_STD_FILTER4                                                                                                                                                                               \
    {                                                                                                                                                                                                  \
        .u32IdType = MCAN_STD_ID, .u32FilterIndex = 4U, .u32FilterType = MCAN_CFG_IGNOR, .u32FilterConfig = MCAN_FILTER_TO_RX_BUF, .u32FilterId1 = CAN_MAILBOX4_0X130, .u32FilterId2 = MCAN_CFG_IGNOR, \
        .u32RxBufferIndex = MCAN_RX_BUF4                                                                                                                                                               \
    }
#define MCAN_STD_FILTER5                                                                                                                                                                               \
    {                                                                                                                                                                                                  \
        .u32IdType = MCAN_STD_ID, .u32FilterIndex = 5U, .u32FilterType = MCAN_CFG_IGNOR, .u32FilterConfig = MCAN_FILTER_TO_RX_BUF, .u32FilterId1 = CAN_MAILBOX5_0X430, .u32FilterId2 = MCAN_CFG_IGNOR, \
        .u32RxBufferIndex = MCAN_RX_BUF5                                                                                                                                                               \
    }
#define MCAN_STD_FILTER6                                                                                                                                                                               \
    {                                                                                                                                                                                                  \
        .u32IdType = MCAN_STD_ID, .u32FilterIndex = 6U, .u32FilterType = MCAN_CFG_IGNOR, .u32FilterConfig = MCAN_FILTER_TO_RX_BUF, .u32FilterId1 = CAN_MAILBOX6_0X320, .u32FilterId2 = MCAN_CFG_IGNOR, \
        .u32RxBufferIndex = MCAN_RX_BUF6                                                                                                                                                               \
    }


/*******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/

/**
 * @brief  Specifies communication clock.
 * @param  None
 * @retval None
 */
static void McanCommClockConfig(void)
{
    CLK_SetCANClockSrc(MCAN_CLK_UNIT, MCAN_CLK_SRC);
}

/**
 * @brief  MCAN initial configuration.
 * @param  None
 * @retval None
 */


static void McanInitConfig(void)
{
    stc_mcan_init_t stcMcanInit;

    stc_mcan_filter_t stcStdFilterList[MCAN_RX_BUF_NUM] = {MCAN_STD_FILTER0, MCAN_STD_FILTER1, MCAN_STD_FILTER2, MCAN_STD_FILTER3, MCAN_STD_FILTER4, MCAN_STD_FILTER5, MCAN_STD_FILTER6};

    (void)MCAN_StructInit(&stcMcanInit);
    stcMcanInit.u32Mode        = MCAN_MD_NORMAL;
    stcMcanInit.u32FrameFormat = MCAN_FRAME_CLASSIC;
    /* Classic CAN. Baudrate 1Mbps, sample point 80% */
    stcMcanInit.stcBitTime.u32DataPrescaler     = 4U;
    stcMcanInit.stcBitTime.u32DataTimeSeg1      = 16U;
    stcMcanInit.stcBitTime.u32DataTimeSeg2      = 4U;
    stcMcanInit.stcBitTime.u32DataSyncJumpWidth = 4U;
    /* Message RAM */
    stcMcanInit.stcMsgRam.u32AddrOffset       = 0U;
    stcMcanInit.stcMsgRam.u32StdFilterNum     = MCAN_STD_FILTER_NUM;
    stcMcanInit.stcMsgRam.u32RxBufferNum      = MCAN_RX_BUF_NUM;
    stcMcanInit.stcMsgRam.u32RxBufferDataSize = MCAN_RX_BUF_DATA_FIELD_SIZE;
    stcMcanInit.stcMsgRam.u32TxBufferNum      = MCAN_TX_BUF_NUM;
    stcMcanInit.stcMsgRam.u32TxDataSize       = MCAN_TX_BUF_DATA_FIELD_SIZE;

    /* Acceptance filter */
    stcMcanInit.stcFilter.pstcStdFilterList     = stcStdFilterList;
    stcMcanInit.stcFilter.u32StdFilterConfigNum = stcMcanInit.stcMsgRam.u32StdFilterNum;

    FCG_Fcg1PeriphClockCmd(MCAN_PERIPH_CLK, DISABLE);
    FCG_Fcg1PeriphClockCmd(MCAN_PERIPH_CLK, ENABLE);
    (void)MCAN_Init(MCAN_UNIT, &stcMcanInit);

    /* Watermark if needed */
    //    MCAN_SetFifoWatermark(MCAN_UNIT, MCAN_WATERMARK_RX_FIFO0, MCAN_RX_FIFO0_WATERMARK);
    //    MCAN_SetFifoWatermark(MCAN_UNIT, MCAN_WATERMARK_RX_FIFO1, MCAN_RX_FIFO1_WATERMARK);

    /* Configure Rx FIFO0 operation mode if needed.
       If new message received when Rx FIFO0 is full, the new message
       will not be stored and Message Lost Interrupt will be generated. */
    //    MCAN_RxFifoOperationModeConfig(MCAN_UNIT, MCAN_RX_FIFO0, MCAN_RX_FIFO_BLOCKING);
    /* Configure Rx FIFO1 operation mode if needed.
       If new message received when Rx FIFO1 is full, the new received message
       will overwrite the oldest received message and RF1N Interrupt generated. */
    //    MCAN_RxFifoOperationModeConfig(MCAN_UNIT, MCAN_RX_FIFO1, MCAN_RX_FIFO_OVERWRITE);

    /* Configures timestamp if needed */
    MCAN_TimestampCounterConfig(MCAN_UNIT, 1U);
    MCAN_TimestampCounterCmd(MCAN_UNIT, ENABLE);

    /* The Tx buffer can cause transmission completed completed interrupt
       only when its own transmission completed interrupt is enabled. */
    MCAN_TxBufferNotificationCmd(MCAN_UNIT, MCAN_TX_BUF_NUM, MCAN_INT_TX_CPLT, DISABLE);

    MCAN_IntCmd(MCAN_UNIT, MCAN_INT0_SEL, MCAN_INT_LINE0, ENABLE);
    //    MCAN_IntCmd(MCAN_UNIT, MCAN_INT1_SEL, MCAN_INT_LINE1, ENABLE);
    //		MCAN_ClearStatus(MCAN_UNIT, MCAN_FLAG_RX_BUF_NEW_MSG);
}

/**
 * @brief  CAN interrupt configuration.
 * @param  None
 * @retval None
 */
static void McanIrqConfig(void)
{
    NVIC_ClearPendingIRQ(MCAN_INT0_IRQn);
    NVIC_SetPriority(MCAN_INT0_IRQn, DDL_IRQ_PRIO_DEFAULT_MCAN);
    NVIC_EnableIRQ(MCAN_INT0_IRQn);
}

/**
 * @brief  Specifies pin function for TXD and RXD.
 * @param  None
 * @retval None
 */
static void McanPinConfig(void)
{

    GPIO_SetFunc(MCAN_TX_PORT, MCAN_TX_PIN, MCAN_TX_PIN_FUNC);
    GPIO_SetFunc(MCAN_RX_PORT, MCAN_RX_PIN, MCAN_RX_PIN_FUNC);
}

/**
 * @brief  MCAN transmit.
 * @param  None
 * @retval None
 */

// static void McanPhyEnable(void)
// {
//     BSP_CAN_STB_IO_Init();
//     /* Set PYH STB pin as low. */
//     BSP_CAN_STBCmd(EIO_PIN_RESET);
// }

/**
 * @brief  MCAN interrupt line 0 IRQ handler.
 * @param  None
 * @retval None
 */
void MCAN_INT_LINE0_HANDLER(void)
{
    uint32_t u32RxBuffer;
    //    uint32_t u32TxBufferIndex;
    //   uint32_t u32TxBuffer = 0U;
    stc_mcan_rx_msg_t stcRxMsg;
    PROTOCOL_CAN      stcRxMsg1;
    //    stc_mcan_tx_msg_t stcTxMsg;
    //    stc_mcan_rx_msg_t stcRxMsgRxFifo1[MCAN_RX_FIFO1_NUM];
    /* Dedicated Rx buffer related interrupts */
    if (MCAN_GetStatus(MCAN_UNIT, MCAN_FLAG_RX_BUF_NEW_MSG) == SET)
    {
        MCAN_ClearStatus(MCAN_UNIT, MCAN_FLAG_RX_BUF_NEW_MSG);
        /* Message stored to Dedicated Rx Buffer */
        //        DDL_Printf("Message stored to dedicated Rx buffer\r\n");
        /* Read received message that stored in the dedicated Rx buffer.
           Otherwise the new received message filtered to the corresponding Rx buffer
           will overwrite the last message not be read and the DRX Interrupt
           will not be generated when the corresponding Rx buffer received new message. */
        for (u32RxBuffer = MCAN_RX_BUF0; u32RxBuffer < MCAN_RX_BUF_NUM; u32RxBuffer++)
        {
            if (MCAN_CheckRxBufferMsgAvailable(MCAN_UNIT, u32RxBuffer) == LL_OK)
            {
                if (MCAN_GetRxMsg(MCAN_UNIT, u32RxBuffer, &stcRxMsg) == LL_OK)
                {
                    ReadCanId(&stcRxMsg, &stcRxMsg1);
                }
            }
        }
    }
}


void BusOffRecover(void)
{
    MCAN_ClearStatus(MCAN_UNIT, MCAN_FLAG_BUS_OFF);
    if (MCAN_GetProtocolFlagStatus(MCAN_UNIT, MCAN_PROTOCOL_FLAG_BUS_OFF) == SET)
    {
        MCAN_Start(MCAN_UNIT);
    }
}
void BusOffRecover_10ms(void)
{
    static uint16_t RecoverFlg_100ms  = 0;
    static uint16_t RecoverFlg_2000ms = 0;
    static uint16_t RecoverCnt_100ms  = 0;
    static uint16_t RecoverCnt_2000ms = 0;
    if ((MCAN_GetStatus(MCAN_UNIT, MCAN_FLAG_BUS_OFF) == SET) && (RecoverFlg_100ms == 0))
    {
        RecoverCnt_100ms++;
        BusOffRecover();
    }
    if (RecoverCnt_100ms > 9)
    {
        RecoverFlg_100ms = 1;
    }
    if (RecoverFlg_100ms == 1)
    {
        RecoverCnt_2000ms++;
        if ((MCAN_GetStatus(MCAN_UNIT, MCAN_FLAG_BUS_OFF) == SET) && (RecoverCnt_2000ms == 200))
        {
            RecoverCnt_2000ms = 0;
            BusOffRecover();
        }
    }
    if (MCAN_GetStatus(MCAN_UNIT, MCAN_FLAG_BUS_OFF) == RESET)
    {
        RecoverFlg_100ms  = 0;
        RecoverFlg_2000ms = 0;
        RecoverCnt_100ms  = 0;
        RecoverCnt_2000ms = 0;
    }
}

void CAN_PBCfg(void)
{
    McanCommClockConfig();
    McanInitConfig();
    McanIrqConfig();
    McanPinConfig();
    MCAN_Start(MCAN_UNIT);
}


/*******************************************************************************
 * EOF (not truncated)
 ******************************************************************************/
