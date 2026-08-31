#ifndef APP_ADCAVERAGE_H
#define APP_ADCAVERAGE_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
// 电机温度传感器选择
enum
{
    NOTEMPSENSOR = 0,        // 无温度采样
    PT100        = 1,
    PT1000       = 2,
    KTY84_150    = 3,
    NTCE33150    = 4,
    NTC104GTA_2  = 5,
    NTC30k       = 6

};

enum
{
    CHANNEL_One = 0,        // 第一路温度采样
    CHANNEL_Two = 1         // 第二路温度采样
};

typedef struct
{
    Uint32 add_Digital_Value;        // 数字量累加
    float  Value;                    // AD平均值
    float  Digital_Value;            // 数字量平均值

} ADC_CHANNEL;

typedef struct
{
    ADC_CHANNEL V_Temp_Motor1;
    ADC_CHANNEL V_Temp_Motor2;
    ADC_CHANNEL V_Temp_IGBT;
    ADC_CHANNEL V_Temp_HS;
    ADC_CHANNEL V_P5V;
    ADC_CHANNEL V_P12V;
    ADC_CHANNEL V_P15V;
    ADC_CHANNEL V_Acc1;
    ADC_CHANNEL V_Acc2;
    ADC_CHANNEL V_Brake;
    //	ADC_CHANNEL	V_VKey;
    ADC_CHANNEL V_Vdc;
    //	ADC_CHANNEL V_HalfVdc;
    ADC_CHANNEL V_Idc;

    int16 Temp_IGBT;        // 实际的温度值
    int16 Temp_Motor1;
    int16 Temp_Motor_Big;
    int16 Temp_Motor2;
    int16 Temp_HS;
    float P5V;
    float P12V;
    float P15V;
    float Acc1;
    float Acc2;
    float Brake;
    float VKey;
    float Vdc;
    float HalfVdc;
    float Idc;

    Uint16 setVdc_flag;         // 假电压设定使能标识
    float  setVdc_value;        // 假电压设定值

    Uint16 AvrgCntNum;        // 平均值计算累加次数
    Uint16 read_flag;         // 任务中读累加标志1：正在读，0：已读完

    Uint16 fault_trig_num;        // 10ms任务,中断中计数次数  FAULT_TRIG_NUM

} ADC_AVERAGE_Obj;

typedef ADC_AVERAGE_Obj* ADC_AVERAGE_Handle;

// #pragma pack (push,4)
typedef struct ADC_USER_        // adc采样名称定义结构体
{
    float32 Value;                // 瞬时真实值
    Uint16  Digital_Value;        // 数字值

    float32 Gain;                  // 采样变比
    int32   Offset;                // 偏置值
    int32   Offset_Sum;            // 偏置值总和
    int32   Offset_default;        // 偏置默认值
    Uint16  MaxOffset;             // 偏置最大值
    Uint16  MinOffset;             // 偏置最小值
    float32 InitValue;             // 上电稳定后初始值，主要用于5V矫正，其他没有起作用
    //	ADC_ResultNumber_e resultNumber;  //采样通道
} ADC_USER;
// #pragma pack (pop)
typedef struct ADC_USER_* ADC_USER_Handle;

typedef struct _ADC_Obj_
{
    //************************************************************//采样变量名称定义

    ADC_USER Ia;                   // ch00 A相电流
    ADC_USER Ib;                   // ch02 B相电流
    ADC_USER Ic;                   // ch01 C相电流
    ADC_USER Idc;                  // ch01 C相电流
    ADC_USER Id;                   // 作电流采样零漂采样用
    ADC_USER V_Temp_Motor2;        // ch03 电机温度2
    ADC_USER V_VKey;               // ch04  开关电源信号
    ADC_USER V_Temp_HS;            // ch05  散热器温度
    ADC_USER V_Temp_IGBT;          // ch06 IGBT温度
    ADC_USER V_P5V;                // ch07 5v基准电压
    ADC_USER V_P12V;               // ch07 12V电压
    ADC_USER V_P15V;               // ch07 12V电压
    ADC_USER ISL;                  // ch08 过流低
    ADC_USER ISH;                  // ch09 过流高
    ADC_USER V_Temp_Motor1;        // ch10 电机温度1
    ADC_USER V_HalfVdc;            // ch11 对地电压
    ADC_USER Vdc;                  // ch12 母线电压
    ADC_USER V_Acc2;               // ch13  油门开度2
    ADC_USER V_Brake;              // ch14  刹车信号
    ADC_USER V_Acc1;               // ch15  油门开度1

    ADC_USER V_Encoder_Sin;
    ADC_USER V_Encoder_Cos;

    Uint16 udc_offset_flag;        // 母线电压手动校正标志
    Uint16 AvrCntNum;              // 启动较偏计数器
    //***********************************************************//DSP自带寄存器地址映射
    //	volatile struct ADC_REGS  *AdcRegs_handle; //控制寄存器地址 	volatile
    // Uint16	*AdcResult_handle; //result采样结果地址
} ADC_Obj;

typedef struct _ADC_Obj_* ADC_Handle;

#ifdef APP_ADCAVERAGE_C
#define APP_ADCAVERAGE_EXTERN
#else
#define APP_ADCAVERAGE_EXTERN extern
#endif

APP_ADCAVERAGE_EXTERN ADC_Obj ad_obj;

APP_ADCAVERAGE_EXTERN ADC_AVERAGE_Obj ad_avrg;

/*===== 函数定义 =======================*/

APP_ADCAVERAGE_EXTERN void   Adc_Para_init(ADC_Handle adcHandle);
APP_ADCAVERAGE_EXTERN void   Adc_Average_init(ADC_AVERAGE_Handle);
APP_ADCAVERAGE_EXTERN void   Adc_Average_calc(ADC_AVERAGE_Handle, ADC_Handle);
APP_ADCAVERAGE_EXTERN void   Adc_USER_Offset_AutosetOne(ADC_Handle adcHandle, ADC_USER_Handle adcUserHandle, Uint16 AvrCalcCnt);
APP_ADCAVERAGE_EXTERN Uint16 Adc_USER_Offset_WarnOne(ADC_USER_Handle adcUserHandle);
APP_ADCAVERAGE_EXTERN void   Adc_Value_calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_ADCVARCALC_H_*/
