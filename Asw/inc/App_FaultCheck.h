#ifndef APP_FAULTCHECK_H
#define APP_FAULTCHECK_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef volatile union
{
    struct
    {
        unsigned Ia_Instant_Fault    : 1;
        unsigned Ib_Instant_Fault    : 1;
        unsigned Ic_Instant_Fault    : 1;
        unsigned Speed_Instant_Fault : 1;
        unsigned Ace_Instant_Fault   : 1;
        unsigned rsvd0				 : 11;
    } bit;
    Uint16 all;
} INTERRUPT_FAULT_STRUCT;

typedef struct   //中断级故障限值设置
{
    float ia_limit  ;    //a相电流故障限值设置
    float ib_limit  ;    //b相电流故障限值设置
    float ic_limit  ;	  //c相电流限制

	float  rpm_limit  ; //目的-后台设置超速故障值，转换为pos_delt为浮点型
	float ace_limit ;

}FAULT_INTER_LIMIT_STRUCT;

typedef volatile union
{
    struct
    {
        unsigned Ibus_Fault          : 1;
        unsigned Fou_Fault           : 1;
        unsigned Fov_Fault           : 1;
        unsigned Fow_Fault           : 1;

        unsigned Ia_Fault            : 1;
        unsigned Ib_Fault            : 1;
        unsigned Ic_Fault            : 1;
        unsigned Vbus_Over_Fault     : 1;

        unsigned Tigbt_Over_Fault    : 1;
        unsigned Tmotor_Over_Fault   : 1;
        unsigned Tpcu_Over_Fault     : 1;
        unsigned Speed_Over_Fault    : 1;

        unsigned Vbus_Under_Fault    : 1;
        unsigned Can_Bus_Fault       : 1;
        unsigned Batter_12V_Fault    : 1;
        unsigned Position_Fault      : 1;

        unsigned Ibus_Sensor_Fault   : 1;
        unsigned Ia_Sensor_Fault     : 1;
        unsigned Ib_Sensor_Fault     : 1;
        unsigned Ic_Sensor_Fault     : 1;

        unsigned Acc_Sensor_Fault    : 1;
        unsigned LossPhase_Fault		 : 1;
        unsigned LowSpeed_Fault      : 1;
        unsigned Open_Protect_Fault  : 1;

        unsigned Discharge_Fault     : 1;
        unsigned TZ_Fault     		 : 1;
        unsigned rsvd1				 : 6;
    } bit;
    Uint32 all;
} SYSTEM_FAULT_STRUCT;

typedef volatile union
{
    struct
    {
        unsigned Ibus_Circuit_Fault          : 1;
        unsigned Ia_Circuit_Fault            : 1;
        unsigned Ib_Circuit_Fault            : 1;
        unsigned Ic_Circuit_Fault            : 1;

        unsigned Tigbt_Circuit_Fault         : 1;
        unsigned Tmotor_Circuit_Fault        : 1;
        unsigned Tpcu_Circuit_Fault          : 1;
        unsigned Vbus_Circuit_Fault          : 1;

        unsigned Iphase_Check_Fault          : 1;
        unsigned Trq_Check_Fault             : 1;
        unsigned Max_Trq_Check_Fault      	 : 1;
        unsigned Vol_12V_High_Fault          : 1;

        unsigned Vol_12V_Low_Fault           : 1;
        unsigned Vol_15V_Fault               : 1;
        unsigned Vol_5V_Fault                : 1;
        unsigned Vol_V_BAT_Fault             : 1;

        unsigned Eeprom_Fault                : 1;
        unsigned TwistGrip_Fault             : 1;

        unsigned rsvd0				 		 :14;
    } bit;
    Uint32 all;
} DIAGNOSE_FAULT_STRUCT;

typedef volatile union
{
    struct
    {
        unsigned Ibus_Warn   		: 1;
        unsigned Iphase_Warn 		: 1;
        unsigned Ia_Warn            : 1;
        unsigned Ib_Warn            : 1;

        unsigned Ic_Warn            : 1;
        unsigned Tigbt_Warn         : 1;
        unsigned Tmotor_Warn        : 1;
        unsigned Tpcu_Warn          : 1;

        unsigned Speed_Warn         : 1;
        unsigned Vbus_Under_Warn    : 1;
        unsigned Vbus_Over_Warn     : 1;
        unsigned TwistGrip_Warn     : 1;
        unsigned rsvd2              : 4;
    } bit;
    Uint16 all;
} SYSTEM_WARN_STRUCT;
typedef  struct
{
	float32_t InjectUAmp;
	float32_t InjectUfrq;
	float32_t InjectVpk;
	float32_t InjectUd;
	float32_t InjectUq;
	float32_t InjectId;
	float32_t InjectIq;
	float32_t theta_hfi;
	float32_t dtheta_hfi;
}FAULT_LOSSPHASE_STRUCT;

typedef struct
{
	Uint16 u16_Close_Pwm_Flag;
	Uint16 u16_Torque_Zero_Flag;
}FAULT_HANDLE_STRUCT;

#ifdef  APP_FAULTCHECK_C
#define APP_FAULTCHECK_EXTERN
#else
#define APP_FAULTCHECK_EXTERN  extern
#endif

APP_FAULTCHECK_EXTERN INTERRUPT_FAULT_STRUCT interrupt_Fault;
APP_FAULTCHECK_EXTERN FAULT_INTER_LIMIT_STRUCT  fault_inter_limit;
APP_FAULTCHECK_EXTERN SYSTEM_FAULT_STRUCT System_Fault, System_Fault_Can, System_Fault_Save;        //严重故障结构体
APP_FAULTCHECK_EXTERN DIAGNOSE_FAULT_STRUCT Diagnose_Fault, Diagnose_Fault_Can;
APP_FAULTCHECK_EXTERN SYSTEM_WARN_STRUCT  System_Warn, System_Warn_Can;          //报警故障结构体
APP_FAULTCHECK_EXTERN FAULT_HANDLE_STRUCT fault_handle;
APP_FAULTCHECK_EXTERN FAULT_LOSSPHASE_STRUCT Fault_LossPhase;
/*===== 函数定义 =======================*/
APP_FAULTCHECK_EXTERN void Inter_Fault_Init(INTERRUPT_FAULT_STRUCT * fault_handle);
APP_FAULTCHECK_EXTERN void Fault_Inter_Limit_Init(FAULT_INTER_LIMIT_STRUCT  *inter_limitH);
APP_FAULTCHECK_EXTERN void Sys_Fault_Init(SYSTEM_FAULT_STRUCT * fault_handle);
APP_FAULTCHECK_EXTERN void Diagnose_Fault_Init(DIAGNOSE_FAULT_STRUCT * fault_handle);
APP_FAULTCHECK_EXTERN void Sys_Warn_Init(SYSTEM_WARN_STRUCT * warn_handle);
APP_FAULTCHECK_EXTERN void Fault_handle_Init(FAULT_HANDLE_STRUCT * ptr);
APP_FAULTCHECK_EXTERN void Lost_Phase_Fault_Check(void);
APP_FAULTCHECK_EXTERN void Interrupt_Fault_Check(void);
APP_FAULTCHECK_EXTERN void Circuit_Fault_Check(void);
APP_FAULTCHECK_EXTERN void Low_Vol_Fault_Check(void);
APP_FAULTCHECK_EXTERN void Temp_Fault_Check(void);
APP_FAULTCHECK_EXTERN void Vol_Fault_Check(void);
APP_FAULTCHECK_EXTERN void Speed_Fault_Check(void);
APP_FAULTCHECK_EXTERN void Phase_Fault_Check(void);
APP_FAULTCHECK_EXTERN void Can_Fault_Check(void);
APP_FAULTCHECK_EXTERN void Resolver_Fault_Check(void);
APP_FAULTCHECK_EXTERN void Fault_Mode_Manage(void);


#ifdef __cplusplus
}
#endif /* extern "C" */


#endif
