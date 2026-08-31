#ifndef  APP_DECOUPLE_H
#define  APP_DECOUPLE_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define RIGHT  1  	//异步电机电压解耦公式是否正确 0为不正确

#define MOTOR_BASE_WR   0.1047197533f   //rpm转对应的角频率

/*===== 变量定义 =======================*/
typedef struct
{
    float mSpd ;
    float mUdc ;
    float mUdc_count;

    float mId  ;
    float mIq  ;

    float mLsd      ;  //同步电机 ：d轴电感  异步电机：定子电感
    float muLsq     ;  //同步电机 ：q轴电感  异步电机：定子漏感
    float mBase_Wr ;
    float mWs      ;
    Uint16 mNP;  //电机级数

    float mBase_Udc;

    float mBase_Udc_count ;
    float mRotor_Flux ;

    float mUd_coeff;//d轴电感解耦系数
    float mUq_coeff;//q轴电感解耦系数
    float mUe_coeff;//反电势解耦系数

    float mUd   ;
    float mUq   ;

}DECOUPLE_T;

#ifdef   APP_DECOUPLE_C
    #define  APP_DECOUPLE_EXTERN
#else
    #define  APP_DECOUPLE_EXTERN    extern
#endif

APP_DECOUPLE_EXTERN    DECOUPLE_T  decouple;

/*===== 函数定义 =======================*/
APP_DECOUPLE_EXTERN    void Motor_Decouple_Init(DECOUPLE_T * decouple_handle);
APP_DECOUPLE_EXTERN    void Motor_Decouple_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /* APP_DECOUPLE_H_ */
