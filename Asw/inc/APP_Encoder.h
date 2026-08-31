#ifndef APP_ENCODER_H
#define APP_ENCODER_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/



/*===== 变量定义 =======================*/
typedef struct
{
	Uint16 RawValueMax;
	Uint16 RawValueMin;

    int32  offset;
    float    scale;

}NORM_RAW_Obj;

typedef struct
{
    float    ValueMax;
    float    ValueMin;

    float    offset;
    float    scale;

}NORM_ENC_Obj;

typedef enum
{
    CALIB_ENC_Stage_CalibFinish = 0,
    CALIB_ENC_Stage_NormlizeSinCos,
    CALIB_ENC_Stage_CompPhaseShift,
}CALIB_ENC_Stage_e;

typedef struct
{
	  Uint16          RawSin;  //raw value of sin single
    Uint16          RawCos;  //raw value of cos single
		Uint16          Cnt;
    CALIB_ENC_Stage_e   stage;

    NORM_RAW_Obj    SinNormObj;
    NORM_RAW_Obj    CosNormObj;

    NORM_ENC_Obj    SumNormObj;
    NORM_ENC_Obj    DiffNormObj;

    float             SinValue;
    float             CosValue;
}CALIB_ENC_Obj;

typedef struct
{
    float         sin_pu;             //!< Input: The sin value in P.U.
    float         cos_pu;             //!< Input: The cos value in P.U.

    float         error;              //!< Parameter:error to calculate angle from speed
    float         angleFactor;        //!< Parameter: Factor to calculate angle from speed
    float         polePairScale;      //!< Parameter: Pole pair of the motor / Pole pair of the resolver
    Uint16      reverseDir;         //!< Parameter: Set this value other than 0 will reverse the positive direction, default to use 0

    Uint16        firstCalcStatus;    //!< Internal variable: The PLL PID first calculate status
    float         filterSpd;          //!< Internal Variable: The filter for electric speed calculation
    float         rawSpeed_pu;        //!< Internal variable: The raw speed before filter in P.U.
    float         currentAngle_pu;    //!< Internal variable: The angle represented by input
    float         nextAngle_pu;       //!< Internal variable: The angle represented by input

    float         angle_pu;           //!< Output: The electrical angle in P.U.
	  Uint16         angle;           		//!< Output: The electrical angle in [0~4095].
    float         speed_pu;           //!< Output: The speed in P.U.

    float         Ts;
}ENC_ANGLE_Obj;


#ifdef APP_ENCODER_C
	#define APP_ENCODER_EXTERN
#else
	#define APP_ENCODER_EXTERN extern
#endif

APP_ENCODER_EXTERN CALIB_ENC_Obj calib_enc,calib_enc1;
APP_ENCODER_EXTERN ENC_ANGLE_Obj enc_angle,enc_angle1;


/*===== 函数定义=======================*/
APP_ENCODER_EXTERN void Calib_Enc_Init(CALIB_ENC_Obj *obj);
APP_ENCODER_EXTERN void Enc_Angle_Init(ENC_ANGLE_Obj *obj);

APP_ENCODER_EXTERN void Calib_Enc_Calc(CALIB_ENC_Obj *obj);
APP_ENCODER_EXTERN void Enc_Angle_Calc(ENC_ANGLE_Obj *obj,  CALIB_ENC_Obj *pcalib_enc);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /* APP_ENCODER_H */




