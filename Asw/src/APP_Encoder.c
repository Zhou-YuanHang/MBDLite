#ifndef APP_ENCODER_C
#define APP_ENCODER_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================

uint16_t sinRAW = 0;
uint16_t cosRAW = 0;
uint16_t Angle  = 0;

void NORM_RAW_Init(NORM_RAW_Obj* obj)
{
    obj->RawValueMax = 2048;
    obj->RawValueMin = 2048;

    obj->offset = 0;
    obj->scale  = (1.0f);
}

void NORM_ENC_Init(NORM_ENC_Obj* obj)
{
    obj->ValueMax = 0;
    obj->ValueMin = 0;

    obj->offset = 0;
    obj->scale  = (1.0f);
}

// 这几个参数要做到参数表里面。。20240711
float32 SinAverage           = 2036.7f;
float32 CosAverage           = 2031.7f;
float32 SinAmplitude         = 1680.0f;
float32 CosAmplitude         = 1680.0f;
float32 SinAmplitude_Inverse = 0.0f;
float32 CosAmplitude_Inverse = 0.0f;

void Calib_Enc_Init(CALIB_ENC_Obj* obj)
{
    obj->RawSin = 0;
    obj->RawCos = 0;
    obj->Cnt    = Param_Cfg_Data.str.AvgCnt;
    obj->stage  = CALIB_ENC_Stage_CalibFinish;

    NORM_RAW_Init(&obj->SinNormObj);
    NORM_RAW_Init(&obj->CosNormObj);

    NORM_ENC_Init(&obj->SumNormObj);
    NORM_ENC_Init(&obj->DiffNormObj);

    obj->SumNormObj.offset  = -0.147091508f;
    obj->DiffNormObj.offset = 0.0000522732735f;
    obj->SinNormObj.offset  = 2045;
    obj->CosNormObj.offset  = 2043;

    obj->SumNormObj.scale  = 0.65300411f;
    obj->DiffNormObj.scale = 0.7219221f;
    obj->SinNormObj.scale  = 0.000903342385f;
    obj->CosNormObj.scale  = 0.00090497738f;

    obj->SinValue = 0;
    obj->CosValue = (1.0f);
}

void Enc_Angle_Init(ENC_ANGLE_Obj* obj)
{
    SinAverage   = Param_Cfg_Data.str.SinAvg * 0.1f;
    CosAverage   = Param_Cfg_Data.str.CosAvg * 0.1f;
    SinAmplitude = Param_Cfg_Data.str.SinAmp * 0.1f;
    CosAmplitude = Param_Cfg_Data.str.CosAmp * 0.1f;

    SinAmplitude_Inverse = 1 / SinAmplitude;
    CosAmplitude_Inverse = 1 / CosAmplitude;
    obj->sin_pu          = 0;
    obj->cos_pu          = 0;

    obj->error = 0;

    float freq_max     = (float)Param_Cfg_Data.str.max_speed * Param_Cfg_Data.str.motor_np / 60;
    obj->angleFactor   = (freq_max / Pwm_freq);        // TODO:这里是固定使用Pwm_freq，如果变频功能启用了，而且变频的频率变了，这里就会产生错误
    obj->polePairScale = 1;                            // 测试用，后面改回1;
    obj->reverseDir    = 0;

    obj->firstCalcStatus = TRUE;
    obj->filterSpd       = 0;
    obj->rawSpeed_pu     = 0;
    obj->currentAngle_pu = 0;
    obj->nextAngle_pu    = 0;

    obj->angle_pu = 0;
    obj->angle    = 0;
    obj->speed_pu = 0;

    obj->Ts = 1.0f / Pwm_freq;        // BUG:这里的频率是固定值，

    // PLL_PID控制初始化
    pid_enc_pll.Kp     = (0.001f * Param_Cfg_Data.str.smo_pll_kp);
    pid_enc_pll.Ki     = obj->Ts * Param_Cfg_Data.str.smo_pll_ki;
    pid_enc_pll.Kd     = 0;
    pid_enc_pll.Kc     = 0;
    pid_enc_pll.OutMax = ((Param_Cfg_Data.str.max_speed + 1000.0f) / Param_Cfg_Data.str.max_speed);
    pid_enc_pll.OutMin = -(pid_enc_pll.OutMax);
    Pid_Ctrl_Init(&pid_enc_pll);
}

/***************************************chang jia ling wei biao
 * ding********************************************************/
static inline void Amplitude(float* Output, Uint16 input)
{
    static Uint16 ValueMax = 2048;
    static Uint16 ValueMin = 2048;
    if (input > ValueMax)
    {
        ValueMax = input;
    }
    if (input < ValueMin)
    {
        ValueMin = input;
    }

    *Output = (ValueMax - ValueMin) * 0.5f;
}

static Uint32 SinSum = 0;
static Uint32 CosSum = 0;
// static Uint16 Cnt=0;
void AngleAverageCalc(CALIB_ENC_Obj* obj)
{
    if (obj->Cnt < Param_Cfg_Data.str.AvgCnt)
    {
        Amplitude(&SinAmplitude, ad_obj.V_Encoder_Sin.Digital_Value);
        Amplitude(&CosAmplitude, ad_obj.V_Encoder_Cos.Digital_Value);
        SinSum += ad_obj.V_Encoder_Sin.Digital_Value;
        CosSum += ad_obj.V_Encoder_Cos.Digital_Value;
        obj->Cnt++;
    }
    else
    {
        SinAverage = SinSum / (obj->Cnt + 1);
        CosAverage = CosSum / (obj->Cnt + 1);

        SinAmplitude_Inverse = 1 / SinAmplitude;
        CosAmplitude_Inverse = 1 / CosAmplitude;

        Param_Cfg_Data.str.SinAvg = SinAverage * 10;
        Param_Cfg_Data.str.CosAvg = CosAverage * 10;
        Param_Cfg_Data.str.SinAmp = SinAmplitude * 10;
        Param_Cfg_Data.str.CosAmp = CosAmplitude * 10;

        obj->stage = CALIB_ENC_Stage_CalibFinish;
    }
}

/***********************************************************************************************/

//---------------------------旋变读取角度值处理
__RAM_FUNC void Calib_Enc_Calc(CALIB_ENC_Obj* obj)
// void Calib_Enc_Calc(CALIB_ENC_Obj *obj)
{
    sinRAW      = ad_obj.V_Encoder_Sin.Digital_Value;
    cosRAW      = ad_obj.V_Encoder_Cos.Digital_Value;
    obj->RawSin = ad_obj.V_Encoder_Sin.Digital_Value;
    obj->RawCos = ad_obj.V_Encoder_Cos.Digital_Value;
    obj->stage  = (CALIB_ENC_Stage_e)Param_Cfg_Data.str.stage;
    if (obj->stage == CALIB_ENC_Stage_NormlizeSinCos)
    {
        AngleAverageCalc(obj);
    }
    else if (obj->stage == CALIB_ENC_Stage_CompPhaseShift)
    {
        SinAverage           = Param_Cfg_Data.str.SinAvg * 0.1f;
        CosAverage           = Param_Cfg_Data.str.CosAvg * 0.1f;
        SinAmplitude_Inverse = 1 / (Param_Cfg_Data.str.SinAmp * 0.1f);
        CosAmplitude_Inverse = 1 / (Param_Cfg_Data.str.CosAmp * 0.1f);
    }
    else
    {
        obj->Cnt = 0;
        SinSum   = 0;
        CosSum   = 0;
    }
    obj->SinValue = ((float)obj->RawSin - SinAverage) * SinAmplitude_Inverse;
    obj->CosValue = ((float)obj->RawCos - CosAverage) * CosAmplitude_Inverse;
}

__RAM_FUNC void Enc_Angle_Calc(ENC_ANGLE_Obj* obj, CALIB_ENC_Obj* pcalib_enc)
{
    float eleAngle_pu = 0;

    obj->sin_pu = pcalib_enc->SinValue;        //[-1,1]
    obj->cos_pu = pcalib_enc->CosValue;
    // Calculate the phase of raw data
    if (obj->firstCalcStatus)
    {
        _IQ20atan_arm(obj->sin_pu, obj->cos_pu, obj->currentAngle_pu);
        obj->currentAngle_pu = obj->currentAngle_pu / PI;        //[-1,1]
        obj->firstCalcStatus = FALSE;
    }
    else
    {
        // Calculate the phase of estimated theta
        obj->currentAngle_pu = obj->nextAngle_pu;
    }

    float sinAngle = _IQsinPU(obj->currentAngle_pu);
    float cosAngle = _IQcosPU(obj->currentAngle_pu);

    // Phase-Lock Loop
    if (obj->reverseDir)
    {
        obj->error = (sinAngle * obj->sin_pu) - (cosAngle * obj->cos_pu);
    }
    else
    {
        obj->error = (sinAngle * obj->cos_pu) - (cosAngle * obj->sin_pu);
    }

    pid_enc_pll.Ki = obj->Ts * Param_Cfg_Data.str.smo_pll_ki;

    pid_enc_pll.Ref = 0;
    pid_enc_pll.Fdb = obj->error;
    PID_CALC(pid_enc_pll);
    obj->rawSpeed_pu = pid_enc_pll.Out;

    obj->nextAngle_pu = obj->currentAngle_pu + (obj->angleFactor * obj->rawSpeed_pu);

    // obj->nextAngle_pu = _IQfrac(obj->nextAngle_pu);
    obj->nextAngle_pu = obj->nextAngle_pu - (int)obj->nextAngle_pu;
    if (obj->nextAngle_pu < 0)
    {
        obj->nextAngle_pu += (1.0f);
    }

    // Mechanical angle to electrical angle
    eleAngle_pu = (obj->currentAngle_pu * obj->polePairScale);

    // eleAngle_pu = eleAngle_pu- (int)eleAngle_pu;
    if (eleAngle_pu > 1)
    {
        eleAngle_pu -= (1.0f);
    }
    else if (eleAngle_pu < 0)
    {
        eleAngle_pu += (1.0f);
    }

    obj->angle_pu = eleAngle_pu;        // range[-1~1]

    obj->angle = (Uint16)(obj->angle_pu * 4095);
    Angle      = obj->angle;
}

#endif
