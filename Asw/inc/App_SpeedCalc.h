#ifndef APP_SPEEDCALC_H
#define APP_SPEEDCALC_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
//#pragma pack(push,4)
typedef struct
{
    float Speed_20ms;
    float Speed_20ms_ABS;
    float Speed_2ms;
    float Speed_2ms_ABS;
    float Speed_Table;

    int64 Rotate_Delt_Add_4ms;
    int64 Rotate_Delt_Add_2ms; 
//    int32 Rotate_Delt_Add_4ms;  //for aligned
//    int32 Rotate_Delt_Add_2ms;

    Uint16 Count_4ms;

    Uint16 u16_High_Spd_Zero_Trq_Flag;

    float mInverse_Max_Speed;
} SPEED_CALC_T;
//#pragma pack(pop)
#ifdef	APP_SPEEDCALC_C
    #define  APP_SPEEDCALC_EXTERN
#else
    #define  APP_SPEEDCALC_EXTERN    extern
#endif

APP_SPEEDCALC_EXTERN    SPEED_CALC_T  speed_calc;

/*===== 函数定义 =======================*/
APP_SPEEDCALC_EXTERN    void Speed_Calc_Init(SPEED_CALC_T * speed_calc_handle);
APP_SPEEDCALC_EXTERN    void Speed_Calc_20ms(void);
APP_SPEEDCALC_EXTERN    void Speed_Calc_2ms(void);
APP_SPEEDCALC_EXTERN    void Speed_Zero_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_SPEEDCALC_H*/
