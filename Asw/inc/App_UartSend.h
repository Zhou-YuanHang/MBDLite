#ifndef APP_UARTSEND_H
#define APP_UARTSEND_H

#ifdef __cplusplus
extern "C"
{
#endif


/* USART unit definition */
#define USART_UNIT (CM_USART2)
#define APP_FRAME_LEN_MAX (28U)
#define APP_FRAME_LEN_MAX1 (15U)
#define PROTOCOL_LEN 52

#define UART_HEAD 0XFCAA
#define UART_TAIL 0x0D0A

/*********************
Master Addr 
**********************/
typedef enum
{
	UART_MASTER_IOT_CTRL = 0x85,  ///< IOT中控
	UART_MASTER_WARN_CTRL = 0x8B, ///< 报警器
	UART_MASTER_MOTOR_CTRL = 0x86 ///< 控制器
} Uart_Master_Addr_t;

/*********************
Slave Addr
**********************/
typedef enum
{
	UART_SLAVE_MOTOR_CTRL = 0x86,	 ///< 从机控制器
	UART_SLAVE_MONITOR_CTRL = 0x87,	 ///< 从机仪表
	UART_SLAVE_AUTOMATE_CTRL = 0x88, ///< 自动执行模块
	UART_SLAVE_BMS_CTRL = 0x89,		 ///< BMS模块
	UART_SLAVE_CHARGE_CTRL = 0x8A	 ///< 充电机
} Uart_Slave_Addr_t;

/**********************
Ctrl Cmd
**********************/
typedef enum
{
	UART_HANDSHAKE_CMD = 0x55,		  ///< 握手指令
	UART_READ_CMD = 0x56,			  ///< 读指令
	UART_WRITE_CMD = 0x58,			  ///< 写指令
	UART_HANDSHAKERESP_CMD = 0x59,	  ///< 握手应答
	UART_SLAVE_RETURNDATA_CMD = 0x60, ///< 从机返回数据
	UART_SLAVE_RECSUCC_CMD = 0x61	  ///< 从机接收成功
} Uart_Ctrl_Cmd_t;

typedef volatile union
{
	struct
	{
		unsigned int temperature_fault : 1;		 // 温度故障
		unsigned int voltage_fault : 1;			 // 电压故障
		unsigned int self_check_fault : 1;		 // 自检故障
		unsigned int soc_fault : 1;				 // SOC故障
		unsigned int overcurrent_fault : 1;		 // 过流故障
		unsigned int mos_overtemp_fault : 1;	 // MOS过温故障
		unsigned int balance_overtemp_fault : 1; // 均衡过温故障
		unsigned int voltage_diff_fault : 1;	 // 压差故障
		unsigned int cell_voltage_high : 1;		 // 单体电压高
		unsigned int cell_voltage_low : 1;		 // 单体电压低
		unsigned int short_circuit_protect : 1;	 // 短路保护
		unsigned int reserved1 : 1;				 // 预留1
		unsigned int reserved2 : 1;				 // 预留2
		unsigned int reserved3 : 1;				 // 预留3
		unsigned int reserved4 : 1;				 // 预留4
		unsigned int reserved5 : 1;				 // 预留5
	} bit;
	uint16_t all;
} BMS_FAULT_UNION;

typedef volatile union
{
	struct
	{
		unsigned int reserved1 : 1;				  // 预留状态1
		unsigned int reserved2 : 1;				  // 预留状态2
		unsigned int reserved3 : 1;				  // 预留状态3
		unsigned int reserved4 : 1;				  // 预留状态4
		unsigned int fast_charge_status : 1;	  // 快充状态
		unsigned int heating_status : 1;		  // 加热状态
		unsigned int charge_discharge_status : 2; // 充放电状态
	} bit;
	uint16_t all;
} BATTERYSTATUS_UNION;

typedef struct BMS_INFO_
{
	float32 Vbus;								///< 电池组总电压
	float32 Ibus;								///< 电池组母线电流
	float32 Battery_SOC;						///< 电池组SOC
	uint8_t Battery_SOH;						///< 电池组SOH
	float32 Cell_Undervoltage_Value;			///< 单体欠压值
	uint8_t Battery_Max_Temperature;			///< 电池组最高温度 偏移量-40
	uint8_t Battery_Min_Temperature;			///< 电池组最低温度 偏移量-40
	uint16_t Overcharge_Count;					///< 过充电次数
	uint16_t Overdischarge_Count;				///< 过放电次数
	uint16_t Cycle_Count;						///< 电池组循环次数
	uint16_t Incomplete_Charge_Count;			///< 充电不完整次数
	float32 MaxContinuous_Discharge_Current;	///< 最大允许持续放电流
	float32 MaxInstantaneous_Discharge_Current; ///< 最大允许瞬间放电流
	float32 MaxRegenerative_Charge_Current;		///< 允许最大回馈充电流
	float32 Charging_Current;					///< 充电需求电流
	float32 Charging_Voltage;					///< 充电需求电压
	BATTERYSTATUS_UNION BatteryStatus;			/// 电池组状态
	BMS_FAULT_UNION Bms_Fault_Code;				/// 电池故障代码
	uint16_t Insulation_Resistance;				///< 绝缘电阻值
	uint8_t Vendor_Code;						///< 供应商代码
	uint8_t Hardware_Code;						///< 硬件代码
	uint8_t Software_Code;						///< 软件代码
	float32 Max_Cell_Voltage;					///< 最高单体电压值
	float32 Min_Cell_Voltage;					///< 最低单体电压值
	uint8_t Battery_Series_Count;				///< 电池组串数
} BMS_INFO;



// 接收数据格式
typedef struct UART_REV_PROTOCOL_
{
	uint16_t head;		///< 协议头
	uint8_t MasterAddr; ///< 协议主机地址
	uint8_t SlaveAddr;	///< 协议从机地址
	uint8_t CtrlCmd;	///< 协议控制指令
	uint8_t DataAddr;	///< 协议数据地址
	uint8_t len;		///< 协议长度
	uint8_t data[42];	///< 协议数据
	uint8_t CheckXor;	///< 协议异或校验
	uint16_t tail;		///< 协议尾
} UART_REV_PROTOCOL_T;

// typedef struct _PROTOCOL_ *Protocol;

union UART_REV_UNION
{
	uint8_t data_u8[PROTOCOL_LEN];
	UART_REV_PROTOCOL_T str;
};

// 发送数据格式
typedef struct UART_SEND_PROTOCOL_
{
	uint16_t head;		///< 协议头
	uint8_t MasterAddr; ///< 协议主机地址
	uint8_t SlaveAddr;	///< 协议从机地址
	uint8_t CtrlCmd;	///< 协议控制指令
	uint8_t DataAddr;	///< 协议数据地址
	uint8_t len;		///< 协议长度
	uint8_t CheckXor;	///< 协议异或校验
	uint16_t tail;		///< 协议尾
} UART_SEND_PROTOCOL_T;

union UART_SEND_UNION
{
	uint8_t data_u8[10];
	UART_SEND_PROTOCOL_T str;
};


//aa fc 85 88 56 01 2a 7d 0a 0d 
//aa fc 85 88 55 55 0a 0d 
// 握手协议格式
typedef struct UART_HANDSHAKE_PROTOCOL_
{
	uint16_t head;		///< 协议头
	uint8_t MasterAddr; ///< 协议主机地址
	uint8_t SlaveAddr;	///< 协议从机地址
	uint8_t CtrlCmd;	///< 协议控制指令
	uint8_t CheckXor;	///< 协议异或校验
	uint16_t tail;		///< 协议尾
} UART_HANDSHAKE_PROTOCOL_T;

union UART_HANDSHART_UNION
{
	uint8_t data_u8[8];
	UART_HANDSHAKE_PROTOCOL_T str;
};

#ifdef APP_UARTSEND_C
    #define  APP_UARTSEND_EXTERN
#else
    #define  APP_UARTSEND_EXTERN   extern
#endif

	APP_UARTSEND_EXTERN union UART_REV_UNION Protocol_Uart_Rx;
	APP_UARTSEND_EXTERN uint8_t isMaster;
	APP_UARTSEND_EXTERN uint8_t recflag;
	APP_UARTSEND_EXTERN uint8_t m_au8TxBuf[APP_FRAME_LEN_MAX];
	APP_UARTSEND_EXTERN uint8_t m_au8RxBuf[APP_FRAME_LEN_MAX];
	APP_UARTSEND_EXTERN uint8_t m_au8RxBuf1[APP_FRAME_LEN_MAX1];
	APP_UARTSEND_EXTERN void App_Uart_Init(void);
	APP_UARTSEND_EXTERN void Uart_SendData(void);
	APP_UARTSEND_EXTERN void UsartDmaRcv(void);
#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /* APP_VVVFCTRL_H */