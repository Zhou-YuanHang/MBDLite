#ifndef APP_CAN_CFG_H
#define APP_CAN_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

#define SIZE_OF_TX_DATA_FORMAT             6       // 结构体CAN_INIT_TX_DATA_FORMAT占6个字
#define SIZE_OF_RX_DATA_FORMAT             4       // 结构体CAN_INIT_RX_DATA_FORMAT占4个字

//报文初始化
//=================================================
struct CAN_INIT_TX_DATA_FORMAT
{
    Uint32 MSGID;
	Uint32 Buff;
    void (*TxDealFunc)(void );     // Pointer to CAN TX Deal functon
    Uint16 TxPeriod;

};

struct CAN_INIT_RX_DATA_FORMAT
{
    Uint32 MSGID;
    void (*RxDealFunc)(void );     // Pointer to CAN RX Deal functon
};

// CAN的通讯数据
struct CAN_STANDARD_INFO_BITS
{
    Uint16 reserve1:16;
    Uint16 reserve2:2;
    Uint16 id:11;                   // 28-18
    Uint16 AAM:1;                   // 29
    Uint16 AME:1;                   // 30
    Uint16 IDE:1;                   // 31
};
union CAN_STANDARD_INFO
{
    Uint32 all;
    struct CAN_STANDARD_INFO_BITS bit;
};
struct CAN_STANDARD_FRAME_DATA
{
    union CAN_STANDARD_INFO frameInfo;      // ID

    Uint8 var[8];                          // 数据
};


/*===== 变量定义 =======================*/
typedef struct 
{
     int32 s32_Speed_Fb_Can;
     Uint16 u16_Voltage_Fb_Can;
     Uint16 u16_Ibus_Fb_Can;                             
     int16 s16_Tmotor_Fb_Can;			
     int16 s16_Tigbt_Fb_Can;
     int16 s16_Tpcu_Fb_Can;
	 Uint16 u16_Trq_Fb_Can;
	 Uint16 u16_Mode_Fb_Can;
	 Uint16 u16_Base_Speed_Fb_Can;
	 Uint16 u16_Iphase_Fb_Can;
	 Uint16 Trq_Drive_Max_Fb_Can;
	 Uint16 Trq_Gen_Max_Fb_Can;
	 Uint16 u16_Direction_Can;    //TM电机当前转向反馈
	 Uint16 u16_state_Can;       //TM电机目标状态反馈
	 Uint16 u16_HHC_State_Can;
	 Uint16 u16_IGBT_Work_Fb_Can;
	 Uint16 u16_ActDischarge_State;
	 Uint16 u16_PCU_Type;
     Uint16 u16_PCU_OEM;
     Uint16 u16_PCU_Veh_Type;
     Uint16 u16_Motor_Trq_Limit;
	 Uint16 u16_Mcu_Checksum_0;
	 Uint16 u16_Mcu_Cnt_0;
	 Uint16 u16_Mcu_Checksum_1;
	 Uint16 u16_Mcu_Cnt_1;
	 Uint16 u16_Mcu_Checksum_2;
	 Uint16 u16_Mcu_Cnt_2;
	 Uint16 Can_Tm_Dtc;
}CAN_SEND_STRUCT;

typedef struct
{
	 Uint16 Can_Rece_Flag;
     Uint16 u16_Vcu_Status;
     Uint16 u16_Dir_Cur_Cmd;
     Uint16 u16_Igbt_Enable_Cmd;
	 Uint16 u16_State_Cur_Cmd;
	 Uint16 u16_Discharge_Cmd;
	 Uint16 u16_Torque_Low;
	 Uint16 u16_Torque_High;
	 float  u16_Torque_Aim_Cmd;
	 Uint16 u16_Vcu_Hv_Ready;
	 Uint16 u16_Vcu_Mode;
	 Uint16 u16_Vcu_Sub1_4Mode;
	 Uint16 u16_Vcu_Counter130;
	 Uint16 u16_Vbus_Bms;
	 Uint16 u16_Ramp_Cmd;
	 Uint16 u16_Bms_Bp_Cmd;//主接触器
	 Uint16 u16_Gear_State;
	 Uint16 Can_Vcu_D_Flag;
	 Uint16 Can_Vcu_R_Flag;
	 Uint16 u16_VCU_Key_State;
	 Uint16 u16_Can_EPB_State;
}CAN_RECEIVE_STRUCT;

typedef struct
{
	Uint16 u16_Can_Fault_Enable;
	Uint16 Can_Rece_Fault_Flag;
	Uint16 Calibrate_Fault_Flag;
}CAN_FAULT_STRUCT;

typedef struct
{
	Uint16 param_data_read;
	Uint16 param_data_write;
	Uint16 param_data_write_eeprom;
	Uint16 param_data_reset;
	Uint16 fault_data_read;
	Uint16 fault_data_read_allow;
	Uint16 fault_data_clear;
	Uint16 fault_group_num;
	Uint16 fault_data_cnt;
	Uint16 param_read_address[10];
	Uint16 param_write_address[10];
	Uint16 param_write_data[10];
}CALIBRATE_STRUCT;

typedef struct
{  
	uint16_t Id;	 				// 		协议ID
	uint8_t  len;	 				// 		协议长度
	uint8_t  au8Data[8];	 			//		协议Id0
}PROTOCOL_CAN;


extern struct CAN_INIT_RX_DATA_FORMAT CANARxBoxInitDataFormat[];
extern struct CAN_INIT_TX_DATA_FORMAT CANATxBoxInitDataFormat[];
extern Uint16 CANARxBoxNum;
extern Uint16 CANATxBoxNum;
extern Uint16 CanA_Trans_Tickets[];

#ifdef  APP_CAN_DEFINE
    #define APP_CAN_CFG_EXTERN
#else
    #define APP_CAN_CFG_EXTERN  extern
#endif
/*===== 变量定义 =======================*/
APP_CAN_CFG_EXTERN CAN_SEND_STRUCT  CanBus_Send;
APP_CAN_CFG_EXTERN CAN_RECEIVE_STRUCT  CanBus_Receive;
APP_CAN_CFG_EXTERN CAN_FAULT_STRUCT Can_Fault;
APP_CAN_CFG_EXTERN CALIBRATE_STRUCT calibrate;

APP_CAN_CFG_EXTERN struct CAN_STANDARD_FRAME_DATA CANARcvData;
APP_CAN_CFG_EXTERN struct CAN_STANDARD_FRAME_DATA CANASendData;

/*===== 函数定义 =======================*/
APP_CAN_CFG_EXTERN void Can_Send_Init(CAN_SEND_STRUCT * can_send_handle);
APP_CAN_CFG_EXTERN void Can_Rece_Init(CAN_RECEIVE_STRUCT * can_receive_handle);
APP_CAN_CFG_EXTERN void Can_Fault_Init(CAN_FAULT_STRUCT * can_fault_handle);
APP_CAN_CFG_EXTERN void Calibrate_Init(CALIBRATE_STRUCT * calibrate_handle);

APP_CAN_CFG_EXTERN void Can_Trans_Data_Updata(void);
APP_CAN_CFG_EXTERN void Can_Fault_Updata(void);
APP_CAN_CFG_EXTERN void Can_McState_Updata(void);

APP_CAN_CFG_EXTERN void Can_Trans(void);
APP_CAN_CFG_EXTERN void Can_Rece(void);
APP_CAN_CFG_EXTERN void Can_Rece_Data(void);



APP_CAN_CFG_EXTERN void MAILBOX0_0X235(PROTOCOL_CAN *RxMsg);
APP_CAN_CFG_EXTERN void MAILBOX1_0X236(PROTOCOL_CAN *RxMsg);
APP_CAN_CFG_EXTERN void MAILBOX2_0X668(PROTOCOL_CAN *RxMsg);
APP_CAN_CFG_EXTERN void MAILBOX3_0X67B(PROTOCOL_CAN *RxMsg);
APP_CAN_CFG_EXTERN void MAILBOX4_0X130(PROTOCOL_CAN *RxMsg);
APP_CAN_CFG_EXTERN void MAILBOX5_0X430(PROTOCOL_CAN *RxMsg);
APP_CAN_CFG_EXTERN void MAILBOX6_0X320(PROTOCOL_CAN *RxMsg);

APP_CAN_CFG_EXTERN void ReadCanId(stc_mcan_rx_msg_t* RxMsg1,PROTOCOL_CAN* RxMsg);
#ifdef __cplusplus
}
#endif /* extern "C" */

#endif
