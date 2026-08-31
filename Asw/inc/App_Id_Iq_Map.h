#ifndef APP_ID_IQ_MAP_H
#define APP_ID_IQ_MAP_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/


/*===== 变量定义 =======================*/
typedef volatile struct
{
    Uint16 u16_Speed_Step;
    float u16_Torque_Step;

    float f32_Table_Speed;
    Uint16 u16_Base_Speed;
    Uint16 u16_Max_Speed;
    Uint16 u16_Max_Torque;

    Uint16 lowspd_flag;

    float  f32_Id_Ref;
    float  f32_Iq_Ref;
    float  f32_Id_Ref_Cal;
    float  f32_Iq_Ref_Cal;
    float  f32_Id_Ref_Last;
    float  f32_Iq_Ref_Last;

    float  f32_Isd_Max;
    float  f32_Isd_Min;
    float  mIsq_Neg_Out;
    float  mIsq_Pos_Out;
    float  f32_Is_Max;   //相电流最大值
} DQ_MAP_STRUTE;

#ifdef  APP_ID_IQ_MAP_C
#define APP_ID_IQ_MAP_EXTERN
#else
#define APP_ID_IQ_MAP_EXTERN  extern
#endif

APP_ID_IQ_MAP_EXTERN DQ_MAP_STRUTE      idq_map;

/*===== 函数定义 =======================*/
APP_ID_IQ_MAP_EXTERN void Idq_Map_Init(DQ_MAP_STRUTE * dq_map_handle);
APP_ID_IQ_MAP_EXTERN void Isd_Isq_Map(void);
APP_ID_IQ_MAP_EXTERN void Map_Spd_Calc(void);


#ifdef __cplusplus
}
#endif /* extern "C" */

#endif


