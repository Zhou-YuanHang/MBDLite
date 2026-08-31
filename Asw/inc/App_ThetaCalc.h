#ifndef APP_THETACALC_H
#define APP_THETACALC_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
//#pragma pack(push,4)
typedef struct
{
    float  mIDs   ;       // Input: Syn. rotating d-axis current (pu)
    float  mIQs   ;       // Input: Syn. rotating q-axis current (pu)
    float  mIMDs  ;       // Variable: Syn. rotating d-axis magnetizing current (pu)

    float  mCm_Kr ;       // Parameter: constant using in magnetizing current calculation
    float  mCm_Kt ;       // Parameter: constant using in slip calculation
    float  mCm_K  ;	   // Parameter: constant using in rotor flux angle calculation

    float   mCm_Speed      ;

    float   mCm_Pos_Sum  ;     //旋变累积量
	int32   mCm_Pos_Start  ;   //旋变初始数据

	float mCm_Pos_Delt   ;
    int32   mCm_Pos_Max    ;
    float mCm_Pos_Max_count ;//最大位置倒数

    float   motor_rotate_np_gain; //电机和旋变极对数之比
    float   motor_rotate_np_gain_count; //旋变和电机极对数之比

    float   mCm_Max_Spd       ;
    float mTheta_Offset_Gain  ;     //角度补偿增益
    float mTheta_Offset_Coffe ;
    float mTheta_Offset_Coffe_total ;//整个的系数
    float mTheta_Offset       ;

    float mTheta_Offset_Max   ;
    float mTheta_Offset_Min   ;

    float  mWslip      ;
    float  mTheta_Wr   ;   // pu
    float  mTheta_Ws   ;   // pu
    float  mTheta_Delt ;
    float  mTheta      ;   // Output: Rotor flux angle (pu)
    float  mTheta_Cur  ;
    float  mTheta_Vol  ;

    int32 pos_init ;

	Uint16 theta_num ;
	Uint16 change_rpm;  //高低速切换pos_delt的速度点
} THETA_CALC_T;
//#pragma pack(pop)
#ifdef	APP_THETACALC_C
    #define  APP_THETACALC_EXTERN
#else
    #define  APP_THETACALC_EXTERN    extern
#endif

APP_THETACALC_EXTERN    THETA_CALC_T  theta_calc;

/*===== 函数定义 =======================*/
APP_THETACALC_EXTERN    void Theta_Calc_Init(THETA_CALC_T * theta_handle);
APP_THETACALC_EXTERN    void Theta_Calc(void);
APP_THETACALC_EXTERN	void Current_Theta_Calc(void);
APP_THETACALC_EXTERN	void Voltage_Theta_Calc(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_THETACALC_H_*/
