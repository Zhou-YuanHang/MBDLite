#ifndef APP_FAULTSAVE_H
#define APP_FAULTSAVE_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define FAULT_SAVE_DATA_ALL_NUM		(6+(INTER_RECORD_NUM*22*2)+(TASK_RECORD_NUM*26*2))

/*===== 变量定义 =======================*/
typedef struct
{
	Uint16 u16_Can_Fault_Send_Rq;
	Uint16 u16_Can_Fault_Clr_Rq;
	Uint16 u16_Eeprom_Read_Rq;
	Uint16 u16_Fault_Clr_Rq_Flag;
	Uint16 u16_Eeprom_Clr_Rq;

	Uint16 u16_Ibus_Over_Fault_Cnt;
	Uint16 u16_Fou_Fault_Cnt;
	Uint16 u16_Ia_Over_Fault_Cnt;
	Uint16 u16_Vbus_Over_Fault_Cnt;
	Uint16 u16_Vbus_Under_Fault_Cnt;
	Uint16 u16_Tmotor_Over_Fault_Cnt;
	Uint16 u16_Tpcu_Over_Fault_Cnt;

	Uint16 u16_Tigbt_Over_Fault_Cnt;
	Uint16 u16_Speed_Over_Fault_Cnt;
	Uint16 u16_Can_Fault_Cnt;
	Uint16 u16_Ic_Over_Fault_Cnt;
	Uint16 u16_Ia_Sensor_Fault_Cnt;
	Uint16 u16_Ic_Sensor_Fault_Cnt;
	Uint16 u16_Tmotor_Sensor_Fault_Cnt;
	Uint16 u16_Tpcu_Sensor_Fault_Cnt;

	Uint16 u16_Position_Sensor_Fault_Cnt;
	Uint16 u16_Batter_12V_Fault_Cnt;
	Uint16 u16_Ib_Sensor_Fault_Cnt;
	Uint16 u16_Fov_Fault_Cnt;
	Uint16 u16_Fow_Fault_Cnt;
	Uint16 u16_Ib_Over_Fault_Cnt;
	Uint16 u16_Tigbt_Sensor_Fault_Cnt;

	Uint16  inter_record_count;                 //中断中每点四条记录的计数器
	Uint16  task_record_count;                  //任务中每点四条记录的计数器

	Uint16  u16_new_fault_flag;              //新故障发生标志
	Uint16  u16_addr_point;                  //FRAM故障记录地址的点数
	Uint16  u16_point_value;                 //故障点 0、1、2、3、4
	Uint16  u16_fram_write;                  //FRAM正在写标志

	Uint16  eeprom_write_flag;              //eeprom写标志

	Uint16  interrupt_Fault_old;
	Uint32  System_Fault_old;
	Uint32  Diagnose_Fault_old;

}FAULT_SAVE_STRUCT;

struct FAULT_SAVE_DATA_BITS
{
	Uint16  fault_flag_data[6];
	Uint16  inter_fault_data[INTER_RECORD_NUM][22];            //中断中无序故障RAM
	Uint16  task_fault_data[TASK_RECORD_NUM][26];            //任务中无序故障RAM

	Uint16  inter_fault_data_new[INTER_RECORD_NUM][22];        //中断中有序故障RAM
	Uint16  task_fault_data_new[TASK_RECORD_NUM][26];        //任务中有序故障RAM
};
typedef union
{
    Uint16 all[FAULT_SAVE_DATA_ALL_NUM];
    struct FAULT_SAVE_DATA_BITS str;
}FAULT_SAVE_DATA_T;



#ifdef  APP_FAULTSAVE_C
#define APP_FAULTSAVE_EXTERN
#else
#define APP_FAULTSAVE_EXTERN  extern
#endif

APP_FAULTSAVE_EXTERN FAULT_SAVE_STRUCT fault_save;
APP_FAULTSAVE_EXTERN FAULT_SAVE_DATA_T fault_save_data;

/*===== 函数定义 =======================*/
APP_FAULTSAVE_EXTERN void Fault_Save_Init(FAULT_SAVE_STRUCT * fault_handle);
APP_FAULTSAVE_EXTERN void Fault_Save_Data_Init(FAULT_SAVE_DATA_T * fault_data_handle);
APP_FAULTSAVE_EXTERN void Data_Record_Interrupt(void);
APP_FAULTSAVE_EXTERN void Data_Process_Interrupt(void);
APP_FAULTSAVE_EXTERN void Data_Record_Task(void);
APP_FAULTSAVE_EXTERN void Fault_Save_Copy_Ram(void);
APP_FAULTSAVE_EXTERN void Data_Process_Task(void);
APP_FAULTSAVE_EXTERN void Fault_Data_Save_Eeprom(void);
APP_FAULTSAVE_EXTERN void Fault_Data_Read(void);
APP_FAULTSAVE_EXTERN void Fault_Data_Clear(void);


#ifdef __cplusplus
}
#endif /* extern "C" */

#endif

