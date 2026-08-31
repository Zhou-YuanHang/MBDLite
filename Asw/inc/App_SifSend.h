#ifndef _APP_SIFSEND_H_
#define _APP_SIFSEND_H_

#ifdef __cplusplus
extern "C"
{
#endif

/*===== 宏定义 =======================*/
#define BYTE 0
#define BYTE1 1

#define TIMER_FREC      500   											//unit:us
#define FRAME_FREC    	150000											//uint:us
#define SYNC_FREC				1000												//unit:us  
#define TOSC32_FREC     500   											//unit:us  
#define TOSC64_FREC 		(2 * TOSC32_FREC)   				//unit:us  
#define TOSC992_FREC 		(31 * TOSC32_FREC)   				//unit:us 
#define BITTIME_FREC  	(TOSC64_FREC + TOSC32_FREC)
#define DELAY_FREC 			50000   										//unit:us  

#define FRAMESPERSEC_CNT 	(FRAME_FREC/TIMER_FREC)
#define TOSC32_CNT		(TOSC32_FREC/TIMER_FREC)
#define TOSC64_CNT		(TOSC64_FREC/TIMER_FREC)
#define TOSC992_CNT		(TOSC992_FREC/TIMER_FREC)
#define BITTIME_CNT 	(BITTIME_FREC/TIMER_FREC)

#define SYNC_LOW_CNT	(DELAY_FREC/TIMER_FREC)
#define SYNC_HIGH_CNT 	(SYNC_FREC/TIMER_FREC)

#define BIT0LOWCNT  TOSC64_CNT
#define BIT0HIGHCNT  TOSC32_CNT

#define BIT1LOWCNT  TOSC32_CNT
#define BIT1HIGHCNT  TOSC64_CNT

#define SENDOOUTPUTFLIP   1  ///<1表示翻转，0表示不翻转。


/*===== 变量定义 =======================*/

typedef volatile union
{
    struct
    {
        unsigned Fault_Warn    							: 1;///故障报警功能
        unsigned HighTemp_Fault    					: 1;///高温报警
        unsigned LowTemp_Fault    					: 1;///低温报警
        unsigned SOH_Fault 									: 1;///SOH
        unsigned MOS_Fault   								: 1;///MOS故障
				unsigned ShortCircuit   						: 1;///短路故障
        unsigned rsvd0				 							: 2;
    } bit;
    uint8_t all;
} FAULT_STATE;

    typedef volatile union
    {
        struct
        {      
            unsigned TwistGripFault : 1; /// 转把故障
            unsigned HallFault : 1;      /// 霍尔故障
            unsigned Break_Fault : 1;    /// 刹车故障
            unsigned Curr_Fault : 1;     /// 电流异常
            unsigned MOS_Fault : 1;      /// MOS管故障
            unsigned LowVolt : 1;        /// 欠压
            unsigned Stall : 1;          /// 堵转
            unsigned OverVolt : 1;       /// 过压
        } bit;
        uint8_t all;
    } MCU_FAULT_STATE;

typedef volatile union
{
    struct
    {
        unsigned SpeedState     : 3;///三速状态 000无三速；001低速；010中速；011高速；101自动
        unsigned Batterytype    : 2;///00锂电池；01铅酸带BMS；10铅酸不带
        unsigned rsvd0					: 3;
    } bit;
    uint8_t all;
} CAR_STATE_1;

    typedef volatile union
    {
        struct
        {
            unsigned GearState : 2;   /// 档位状态00无效；01D档；10R档；11P档
            unsigned SpeedState : 2;  /// 三速状态00无三速；01低速；10中速；11高速
            unsigned VoltState : 2;   /// 电压平台00无效；0148V；1060V;1172V
            unsigned ChargeState : 1; /// 充电状态1充电0未充电
            unsigned HDCState : 1;    /// 陡坡缓降状态1启用0不启用
        } bit;
        uint8_t all;
    } MCU_STATE_1;

typedef enum
{
	LEVEL0,
	LEVEL1,
	SWITCHSTART,
	SWITCHOFF
}E_SEND_LEVEL_STATE;

typedef struct 
{
	uint8_t CtrlMode;
	uint8_t CtrlState;
	int8_t BitHighTime;
	int8_t BitLowTime;
}SIF_BIT_CTRL_T;


typedef enum
{
	SYNC_SIGNAL,
	SEND_BUFF,
	SEND_DATA,
	END_OF_DATA,
	END_OF_BUFF
}E_SEND_DATA_STATE;

typedef struct 
{
	uint8_t CtrlMode;
	uint32_t SendTime;
	uint32_t DelayTime;
	uint8_t *pData;
}SIF_SEND_CTRL_T;

struct SIF_SEND_DATA_T
{
	uint8_t DecNUM;
	uint8_t SerNUM;
	uint8_t BatteryFaultState;
	uint8_t MCUFaultState;
	uint8_t BatterySOC;    ///精度1%
	uint8_t BatteryVolt; 	///精度1v
	uint8_t SpeedHigh;		///
	uint8_t SpeedLow;
	uint8_t MCUState;
	uint8_t reserve9;
	uint8_t CarState;
	uint8_t VerifyData;
};

typedef union PARAM_SEND_DATA
{
    struct SIF_SEND_DATA_T str;
    uint8_t array[sizeof(struct SIF_SEND_DATA_T)/sizeof(uint8_t)];
}PARAM_SEND_DATA_T;



#ifdef  APP_SIFSEND_DEFINE
    #define APP_SIFSEND_EXTERN
#else
    #define APP_SIFSEND_EXTERN  extern
#endif


/****************PARAMETER DEFINE*****************/
APP_SIFSEND_EXTERN FAULT_STATE  BatteryFaultState1;
APP_SIFSEND_EXTERN MCU_FAULT_STATE McuFaultState1;
APP_SIFSEND_EXTERN MCU_STATE_1	McuState1;
APP_SIFSEND_EXTERN CAR_STATE_1 CarState1;  
APP_SIFSEND_EXTERN union PARAM_SEND_DATA SendDataSIF;

APP_SIFSEND_EXTERN SIF_SEND_CTRL_T SIF_Send_ctrl;
APP_SIFSEND_EXTERN SIF_BIT_CTRL_T SIF_Bit_Ctrl;
APP_SIFSEND_EXTERN SIF_BIT_CTRL_T SIF_SYNC_Bit_Ctrl;
APP_SIFSEND_EXTERN SIF_BIT_CTRL_T SIF_DATA0_Bit_Ctrl;
APP_SIFSEND_EXTERN SIF_BIT_CTRL_T SIF_DATA1_Bit_Ctrl;

APP_SIFSEND_EXTERN uint16_t   SendOutFlip;
/****************FUNCTION DEFINE*****************/
APP_SIFSEND_EXTERN void SIF_Send_Data_init(void);
APP_SIFSEND_EXTERN void SIF_Ctrl_Send_init(void);
APP_SIFSEND_EXTERN void SIF_Data_Init(void);
/************************
* McuFault由应用层更新
* 
*************************/
APP_SIFSEND_EXTERN void SIF_McuFaultUpdata(void);
/************************
* McuState由应用层更新
* 
*************************/
APP_SIFSEND_EXTERN void SIF_McuStateUpdata(void);
/************************
* Fault由应用层更新
* 
*************************/
APP_SIFSEND_EXTERN void SIF_BatteryFaultUpdata(void);
/************************
* 档位由应用层更新
* 
*************************/
APP_SIFSEND_EXTERN void SIF_CarStateUpdata(void);
APP_SIFSEND_EXTERN void SIF_Data_Updata(void);
APP_SIFSEND_EXTERN void SIF_Data_Send_interhandle(void);
#ifdef __cplusplus
}
#endif /* extern "C" */


#endif