#ifndef APP_ADCAVERAGE_C
#define APP_ADCAVERAGE_C

// 头文件
//============================================
#include "main.h"
#include "App_Temp_Table.h"

#define ADC_OFFSET_AVRCLACNUM 7

void Adc_USER_Value_init(ADC_Handle adcHandle)
{
    ADC_Obj* adc = (ADC_Obj*)adcHandle;


    adc->Ia.Value  = 0;
    adc->Ib.Value  = 0;
    adc->Ic.Value  = 0;
    adc->Id.Value  = 0;
    adc->ISL.Value = 0;
    adc->ISH.Value = 0;

    adc->V_Temp_Motor1.Value = 0;
    adc->V_Temp_Motor2.Value = 0;
    adc->V_Temp_IGBT.Value   = 0;
    adc->V_Temp_HS.Value     = 0;
    adc->V_P5V.Value         = 0;
    adc->V_P12V.Value        = 0;
    adc->V_P15V.Value        = 0;
    adc->V_Acc1.Value        = 0;
    adc->V_Acc2.Value        = 0;
    adc->V_Brake.Value       = 0;
    //	adc->V_VKey.Value = 0;
    adc->Vdc.Value = 0;
    adc->Idc.Value = 0;
    //	adc->V_HalfVdc.Value = 0;

    adc->V_Encoder_Sin.Value = 0;
    adc->V_Encoder_Cos.Value = 0;

    adc->Ia.Digital_Value  = 2048;
    adc->Ib.Digital_Value  = 2048;
    adc->Ic.Digital_Value  = 2048;
    adc->Id.Digital_Value  = 2048;
    adc->ISL.Digital_Value = 0;
    adc->ISH.Digital_Value = 4096;


    adc->V_Temp_Motor1.Digital_Value = 0;
    adc->V_Temp_Motor2.Digital_Value = 0;
    adc->V_Temp_IGBT.Digital_Value   = 0;
    adc->V_Temp_HS.Digital_Value     = 0;
    adc->V_P5V.Digital_Value         = 0;
    adc->V_P12V.Digital_Value        = 0;
    adc->V_P15V.Digital_Value        = 0;
    adc->V_Acc1.Digital_Value        = 0;
    adc->V_Acc2.Digital_Value        = 0;
    adc->V_Brake.Digital_Value       = 0;
    //	adc->V_VKey.Digital_Value = 0;
    adc->Vdc.Digital_Value = 0;
    adc->Idc.Digital_Value = 0;
    //	adc->V_HalfVdc.Digital_Value = 0;

    adc->V_Encoder_Sin.Digital_Value = 0;
    adc->V_Encoder_Cos.Digital_Value = 0;
}

/*用户采样通道设置通*/
void Adc_USER_Chanle_init(ADC_Handle adcHandle)
{
    // ADC_Obj *adc = (ADC_Obj *)adcHandle;

    // 	adc->Ia.resultNumber =  ADC_ResultNumber_0;
    // 	adc->Ic.resultNumber =  ADC_ResultNumber_1 ;
    // 	adc->Ib.resultNumber =   ADC_ResultNumber_2;
    // 	adc->Vdc.resultNumber = ADC_ResultNumber_3;
    // 	adc->V_Temp_IGBT.resultNumber = ADC_ResultNumber_4;
    // 	adc->V_Acc1.resultNumber = ADC_ResultNumber_5;
    // 	adc->V_Encoder_Sin.resultNumber = ADC_ResultNumber_6;
    //     adc->V_Encoder_Cos.resultNumber = ADC_ResultNumber_7;
    // //	adc->V_P5V.resultNumber = ADC_ResultNumber_5;
    // //	adc->V_P15V.resultNumber = ADC_ResultNumber_6;
    // //	adc->V_VKey.resultNumber = ADC_ResultNumber_7;
    // //	adc->Ib.resultNumber = ADC_ResultNumber_8;
    // //	adc->Id.resultNumber = ADC_ResultNumber_9;
    // //	adc->Ia.resultNumber = ADC_ResultNumber_10;
    // //	adc->Idc.resultNumber = ADC_ResultNumber_11;
    // //	adc->V_Temp_HS.resultNumber = ADC_ResultNumber_12;
    // //	adc->V_Temp_Motor1.resultNumber = ADC_ResultNumber_13;
    // //	adc->V_P12V.resultNumber = ADC_ResultNumber_14;
}


void Adc_USER_Gain_init(ADC_Handle adcHandle, union PARAM_CFG_DATA* ParaDataHandle)        // 用户采样比例系数初始化
{
    ADC_Obj*              adc      = (ADC_Obj*)adcHandle;
    union PARAM_CFG_DATA* ParaData = (union PARAM_CFG_DATA*)ParaDataHandle;


    adc->Ia.Gain  = (0.00001f * ParaData->str.ad_ia_k);
    adc->Ib.Gain  = (0.00001f * ParaData->str.ad_ib_k);
    adc->Ic.Gain  = (0.00001f * ParaData->str.ad_ic_k);
    adc->Id.Gain  = (0.00001f * ParaData->str.ad_ic_k);
    adc->Idc.Gain = (0.00001f * ParaData->str.ad_ic_k);

    adc->ISL.Gain = (0.00001f * ParaData->str.ad_ia_k);
    adc->ISH.Gain = (0.00001f * ParaData->str.ad_ia_k);

    adc->V_Temp_Motor1.Gain = (0.25f);        // 0.000732421875;
    adc->V_Temp_Motor2.Gain = (0.25f);        // 0.000732421875;
    adc->V_Temp_IGBT.Gain   = (0.25f);        // 0.000732421875;
    adc->V_Temp_HS.Gain     = (0.25f);        // 0.000732421875;

    adc->V_P5V.Gain   = (0.000001f * ParaData->str.ad_p5v_k);
    adc->V_P12V.Gain  = (0.000001f * ParaData->str.ad_p12v_k);
    adc->V_P15V.Gain  = (0.000001f * ParaData->str.ad_p15v_k);
    adc->V_Acc1.Gain  = (0.000001f * ParaData->str.ad_acc1_k);
    adc->V_Acc2.Gain  = (0.000001f * ParaData->str.ad_acc2_k);
    adc->V_Brake.Gain = (0.000001f * ParaData->str.ad_brake_k);
    //	adc->V_VKey.Gain = (0.00001f * ParaData->str.ad_Key_k);
    adc->Vdc.Gain = (0.00001f * ParaData->str.ad_udc_k);
    //	adc->V_HalfVdc.Gain = (0.00001f * ParaData->str.ad_Von_k);
}

void Adc_USER_Offset_init(ADC_Handle adcHandle, union PARAM_CFG_DATA* ParaDataHandle)        // 用户采样比例系数初始化
{
    ADC_Obj*              adc      = (ADC_Obj*)adcHandle;
    union PARAM_CFG_DATA* ParaData = (union PARAM_CFG_DATA*)ParaDataHandle;

    adc->Ia.Offset         = 0;
    adc->Ia.Offset_Sum     = 0;
    adc->Ia.MaxOffset      = ParaData->str.ia_up_limt;
    adc->Ia.MinOffset      = ParaData->str.ia_down_limt;
    adc->Ia.Offset_default = ParaData->str.ia_def_value;
    adc->Ia.InitValue      = 0;

    adc->Ib.Offset         = 0;
    adc->Ib.Offset_Sum     = 0;
    adc->Ib.MaxOffset      = ParaData->str.ib_up_limt;
    adc->Ib.MinOffset      = ParaData->str.ib_down_limt;
    adc->Ib.Offset_default = ParaData->str.ib_def_value;
    adc->Ib.InitValue      = 0;

    adc->Ic.Offset         = 0;
    adc->Ic.Offset_Sum     = 0;
    adc->Ic.MaxOffset      = ParaData->str.ic_up_limt;
    adc->Ic.MinOffset      = ParaData->str.ic_down_limt;
    adc->Ic.Offset_default = ParaData->str.ic_def_value;
    adc->Ic.InitValue      = 0;

    adc->Id.Offset         = 0;
    adc->Id.Offset_Sum     = 0;
    adc->Id.MaxOffset      = ParaData->str.ic_up_limt;
    adc->Id.MinOffset      = ParaData->str.ic_down_limt;
    adc->Id.Offset_default = ParaData->str.ic_def_value;
    adc->Id.InitValue      = 0;

    adc->Idc.Offset         = 0;
    adc->Idc.Offset_Sum     = 0;
    adc->Idc.MaxOffset      = ParaData->str.ic_up_limt;
    adc->Idc.MinOffset      = ParaData->str.ic_down_limt;
    adc->Idc.Offset_default = ParaData->str.ic_def_value;
    adc->Idc.InitValue      = 0;

    adc->ISL.Offset         = 0;
    adc->ISL.Offset_Sum     = 0;
    adc->ISL.MaxOffset      = ParaData->str.ia_up_limt;
    adc->ISL.MinOffset      = ParaData->str.ia_down_limt;
    adc->ISL.Offset_default = ParaData->str.ia_def_value;
    adc->ISL.InitValue      = 0;

    adc->ISH.Offset         = 0;
    adc->ISH.Offset_Sum     = 0;
    adc->ISH.MaxOffset      = ParaData->str.ia_up_limt;
    adc->ISH.MinOffset      = ParaData->str.ia_down_limt;
    adc->ISH.Offset_default = ParaData->str.ia_def_value;
    adc->ISH.InitValue      = 0;

    adc->V_Temp_Motor1.Offset         = 0;
    adc->V_Temp_Motor1.Offset_Sum     = 0;
    adc->V_Temp_Motor1.MaxOffset      = 0;
    adc->V_Temp_Motor1.MinOffset      = 0;
    adc->V_Temp_Motor1.Offset_default = 0;
    adc->V_Temp_Motor1.InitValue      = 0;

    adc->V_Temp_Motor2.Offset         = 0;
    adc->V_Temp_Motor2.Offset_Sum     = 0;
    adc->V_Temp_Motor2.MaxOffset      = 0;
    adc->V_Temp_Motor2.MinOffset      = 0;
    adc->V_Temp_Motor2.Offset_default = 0;
    adc->V_Temp_Motor2.InitValue      = 0;

    adc->V_Temp_IGBT.Offset         = 0;
    adc->V_Temp_IGBT.Offset_Sum     = 0;
    adc->V_Temp_IGBT.MaxOffset      = 0;
    adc->V_Temp_IGBT.MinOffset      = 0;
    adc->V_Temp_IGBT.Offset_default = 0;
    adc->V_Temp_IGBT.InitValue      = 0;

    adc->V_Temp_HS.Offset         = 0;
    adc->V_Temp_HS.Offset_Sum     = 0;
    adc->V_Temp_HS.MaxOffset      = 0;
    adc->V_Temp_HS.MinOffset      = 0;
    adc->V_Temp_HS.Offset_default = 0;
    adc->V_Temp_HS.InitValue      = 0;


    adc->V_P5V.Offset         = 0;
    adc->V_P5V.Offset_Sum     = 0;
    adc->V_P5V.MaxOffset      = 0;
    adc->V_P5V.MinOffset      = 0;
    adc->V_P5V.Offset_default = 0;
    adc->V_P5V.InitValue      = 0;

    adc->V_P12V.Offset         = 0;
    adc->V_P12V.Offset_Sum     = 0;
    adc->V_P12V.MaxOffset      = 0;
    adc->V_P12V.MinOffset      = 0;
    adc->V_P12V.Offset_default = 0;
    adc->V_P12V.InitValue      = 0;

    adc->V_P15V.Offset         = 0;
    adc->V_P15V.Offset_Sum     = 0;
    adc->V_P15V.MaxOffset      = 0;
    adc->V_P15V.MinOffset      = 0;
    adc->V_P15V.Offset_default = 0;
    adc->V_P15V.InitValue      = 0;

    adc->V_Acc1.Offset         = 655;
    adc->V_Acc1.Offset_Sum     = 0;
    adc->V_Acc1.MaxOffset      = 819;
    adc->V_Acc1.MinOffset      = 491;
    adc->V_Acc1.Offset_default = 0;
    adc->V_Acc1.InitValue      = 0;

    adc->V_Acc2.Offset         = 0;
    adc->V_Acc2.Offset_Sum     = 0;
    adc->V_Acc2.MaxOffset      = 0;
    adc->V_Acc2.MinOffset      = 0;
    adc->V_Acc2.Offset_default = 0;
    adc->V_Acc2.InitValue      = 0;

    adc->V_Brake.Offset         = 0;
    adc->V_Brake.Offset_Sum     = 0;
    adc->V_Brake.MaxOffset      = 0;
    adc->V_Brake.MinOffset      = 0;
    adc->V_Brake.Offset_default = 0;
    adc->V_Brake.InitValue      = 0;

    //	adc->V_VKey.Offset = ParaData->str.udc_def_value;  //母线电压零偏只在出厂时校正
    //	adc->V_VKey.Offset_Sum = 0;
    //	adc->V_VKey.MaxOffset = ParaData->str.udc_up_limt;
    //	adc->V_VKey.MinOffset = ParaData->str.udc_down_limt;
    //	adc->V_VKey.Offset_default = ParaData->str.udc_def_value;
    //	adc->V_VKey.InitValue = 0;

    adc->Vdc.Offset         = ParaData->str.udc_def_value;        // 母线电压零偏只在出厂时校正
    adc->Vdc.Offset_Sum     = 0;
    adc->Vdc.MaxOffset      = ParaData->str.udc_up_limt;
    adc->Vdc.MinOffset      = ParaData->str.udc_down_limt;
    adc->Vdc.Offset_default = ParaData->str.udc_def_value;
    adc->Vdc.InitValue      = 0;

    //	adc->V_HalfVdc.Offset    = ParaData->str.udc_def_value;  //母线电压零偏只在出厂时校正
    //	adc->V_HalfVdc.Offset_Sum = 0;
    //	adc->V_HalfVdc.MaxOffset = ParaData->str.udc_up_limt;
    //	adc->V_HalfVdc.MinOffset = ParaData->str.udc_down_limt;
    //	adc->V_HalfVdc.Offset_default = ParaData->str.udc_def_value;
    //	adc->V_HalfVdc.InitValue = 0;

    adc->V_Encoder_Sin.Offset         = 0;
    adc->V_Encoder_Sin.Offset_Sum     = 0;
    adc->V_Encoder_Sin.MaxOffset      = 0;
    adc->V_Encoder_Sin.MinOffset      = 0;
    adc->V_Encoder_Sin.Offset_default = 0;
    adc->V_Encoder_Sin.InitValue      = 0;

    adc->V_Encoder_Cos.Offset         = 0;
    adc->V_Encoder_Cos.Offset_Sum     = 0;
    adc->V_Encoder_Cos.MaxOffset      = 0;
    adc->V_Encoder_Cos.MinOffset      = 0;
    adc->V_Encoder_Cos.Offset_default = 0;
    adc->V_Encoder_Cos.InitValue      = 0;


    adc->udc_offset_flag = 0;
    adc->AvrCntNum       = 1 << ADC_OFFSET_AVRCLACNUM;
}

/*AD零偏校正值求平均*/
void Adc_USER_Offset_AutosetOne(ADC_Handle adcHandle, ADC_USER_Handle adcUserHandle, Uint16 AvrCalcCnt)
{
    ADC_Obj*  adc     = (ADC_Obj*)adcHandle;
    ADC_USER* adcuser = (ADC_USER*)adcUserHandle;

    // adcuser->Offset_Sum += Adc_ResultRead(adc,adcuser);
    if (0 == AvrCalcCnt)
    {
        adcuser->Offset     = adcuser->Offset_Sum / adc->AvrCntNum;
        adcuser->Offset_Sum = 0;
    }
}

Uint16 Adc_USER_Offset_WarnOne(ADC_USER_Handle adcUserHandle)
{
    ADC_USER* adcuser = (ADC_USER*)adcUserHandle;

    if (adcuser->Offset > adcuser->MaxOffset)
    {
        adcuser->Offset = adcuser->MaxOffset;
        return 1;
    }
    else if (adcuser->Offset < adcuser->MinOffset)
    {
        adcuser->Offset = adcuser->MinOffset;
        return 1;
    }
    else
    {
        return 0;
    }
}


// 内部函数定义
//============================================
static void Adc_Av_Vaule_init(ADC_AVERAGE_Handle adcavrgH);         // 平均值初始化
static void Adc_Add_Vaule_init(ADC_AVERAGE_Handle adcavrgH);        // 累加值初始化

/*********************************************************
 *功能：AD平均值采样初始化
 *输入：None
 *输出：None
 *********************************************************/
void Adc_Average_init(ADC_AVERAGE_Handle adcavrgH)
{
    Adc_Add_Vaule_init(adcavrgH);        // 累加值初始化
    Adc_Av_Vaule_init(adcavrgH);         // 平均值初始化
}


/*********************************************************
 *功能：AD平均值累加量初始化
 *输入：None
 *输出：None
 *********************************************************/
static void Adc_Add_Vaule_init(ADC_AVERAGE_Handle adcavrgH)
{
    adcavrgH->V_Temp_Motor1.add_Digital_Value = 0;
    adcavrgH->V_Temp_Motor2.add_Digital_Value = 0;
    adcavrgH->V_Temp_IGBT.add_Digital_Value   = 0;
    adcavrgH->V_Temp_HS.add_Digital_Value     = 0;
    adcavrgH->V_P5V.add_Digital_Value         = 0;
    adcavrgH->V_P12V.add_Digital_Value        = 0;
    adcavrgH->V_P15V.add_Digital_Value        = 0;
    adcavrgH->V_Acc1.add_Digital_Value        = 0;
    adcavrgH->V_Acc2.add_Digital_Value        = 0;
    adcavrgH->V_Brake.add_Digital_Value       = 0;
    //	adcavrgH->V_VKey.add_Digital_Value = 0;
    adcavrgH->V_Vdc.add_Digital_Value = 0;
    //	adcavrgH->V_HalfVdc.add_Digital_Value = 0;
    adcavrgH->V_Idc.add_Digital_Value = 0;
}

/*********************************************************
 *功能：AD平均值初始化
 *输入：None
 *输出：None
 *********************************************************/
static void Adc_Av_Vaule_init(ADC_AVERAGE_Handle adcavrgH)
{
    adcavrgH->V_Temp_Motor1.Digital_Value = 0;
    adcavrgH->V_Temp_Motor2.Digital_Value = 0;
    adcavrgH->V_Temp_IGBT.Digital_Value   = 0;
    adcavrgH->V_Temp_HS.Digital_Value     = 0;
    adcavrgH->V_P5V.Digital_Value         = 0;
    adcavrgH->V_P12V.Digital_Value        = 0;
    adcavrgH->V_P15V.Digital_Value        = 0;
    adcavrgH->V_Acc1.Digital_Value        = 0;
    adcavrgH->V_Acc2.Digital_Value        = 0;
    adcavrgH->V_Brake.Digital_Value       = 0;
    //	adcavrgH->V_VKey.Digital_Value = 0;
    adcavrgH->V_Vdc.Digital_Value = 0;
    //	adcavrgH->V_HalfVdc.Digital_Value = 0;
    adcavrgH->V_Idc.Digital_Value = 0;

    adcavrgH->V_Temp_Motor1.Value = 0;
    adcavrgH->V_Temp_Motor2.Value = 0;
    adcavrgH->V_Temp_IGBT.Value   = 0;
    adcavrgH->V_Temp_HS.Value     = 0;
    adcavrgH->V_P5V.Value         = 0;
    adcavrgH->V_P12V.Value        = 0;
    adcavrgH->V_P15V.Value        = 0;
    adcavrgH->V_Acc1.Value        = 0;
    adcavrgH->V_Acc2.Value        = 0;
    adcavrgH->V_Brake.Value       = 0;
    //	adcavrgH->V_VKey.Value = 0;
    adcavrgH->V_Vdc.Value = 0;
    //	adcavrgH->V_HalfVdc.Value = 0;
    adcavrgH->V_Idc.Value = 0;

    adcavrgH->Temp_IGBT      = 0;        // 实际的温度值
    adcavrgH->Temp_Motor1    = 0;
    adcavrgH->Temp_Motor_Big = 0;
    adcavrgH->Temp_Motor2    = 0;
    adcavrgH->Temp_HS        = 0;
    adcavrgH->P5V            = 0;
    adcavrgH->P12V           = 0;
    adcavrgH->P15V           = 0;
    adcavrgH->Acc1           = 0;
    adcavrgH->Acc2           = 0;
    adcavrgH->Brake          = 0;
    //	adcavrgH->VKey = 0;
    adcavrgH->Vdc     = 0;
    adcavrgH->HalfVdc = 0;
    adcavrgH->Idc     = 0;

    adcavrgH->setVdc_flag  = 0;
    adcavrgH->setVdc_value = 0;

    adcavrgH->read_flag  = CLEAR;
    adcavrgH->AvrgCntNum = 0;

    adcavrgH->fault_trig_num = Pwm_freq / 100;
}

/*********************************************************
 *功能：AD平均值计算
 *输入：AD值
 *输出：AD平均值
 *********************************************************/
void Adc_Average_calc(ADC_AVERAGE_Handle adcavrgH, ADC_Handle adcH)
{
    float cnt_inverse = 0;        // 累加次数的倒数

    adcavrgH->read_flag = SET;            // 防止被中断打断
    if (adcavrgH->AvrgCntNum == 0)        // 防止分母为0
    {
        adcavrgH->AvrgCntNum = adcavrgH->fault_trig_num;
    }
    cnt_inverse = (1.0 / adcavrgH->AvrgCntNum);

    adcavrgH->V_Vdc.Digital_Value     = adcavrgH->V_Vdc.add_Digital_Value * cnt_inverse;
    adcavrgH->V_Vdc.Value             = (adcH->Vdc.Gain * (adcavrgH->V_Vdc.Digital_Value - adcH->Vdc.Offset));
    adcavrgH->V_Vdc.add_Digital_Value = 0;

    //	adcavrgH->V_HalfVdc.Digital_Value = adcavrgH->V_HalfVdc.add_Digital_Value * cnt_inverse;
    //	adcavrgH->V_HalfVdc.Value = (adcH->V_HalfVdc.Gain * (adcavrgH->V_HalfVdc.Digital_Value - (adcH->V_HalfVdc.Offset)));
    //	adcavrgH->V_HalfVdc.add_Digital_Value = 0;

    //	adcavrgH->V_Idc.Digital_Value = adcavrgH->V_Idc.add_Digital_Value*cnt_inverse;
    //	adcavrgH->V_Idc.Value = (adcH->Idc.Gain * (adcavrgH->V_Idc.Digital_Value - (adcH->Idc.Offset)));
    //	adcavrgH->V_Idc.add_Digital_Value= 0;

    adcavrgH->V_Temp_Motor1.Digital_Value     = adcavrgH->V_Temp_Motor1.add_Digital_Value * cnt_inverse;
    adcavrgH->V_Temp_Motor1.Value             = (adcH->V_Temp_Motor1.Gain * (adcavrgH->V_Temp_Motor1.Digital_Value - (adcH->V_Temp_Motor1.Offset)));
    adcavrgH->V_Temp_Motor1.add_Digital_Value = 0;

    // adcavrgH->V_Temp_Motor2.Digital_Value = adcavrgH->V_Temp_Motor2.add_Digital_Value * cnt_inverse;
    // adcavrgH->V_Temp_Motor2.Value = (adcH->V_Temp_Motor2.Gain * (adcavrgH->V_Temp_Motor2.Digital_Value - (adcH->V_Temp_Motor2.Offset)));
    // adcavrgH->V_Temp_Motor2.add_Digital_Value = 0;

    adcavrgH->V_Temp_IGBT.Digital_Value     = adcavrgH->V_Temp_IGBT.add_Digital_Value * cnt_inverse;
    adcavrgH->V_Temp_IGBT.Value             = (adcH->V_Temp_IGBT.Gain * (adcavrgH->V_Temp_IGBT.Digital_Value - ((adcH->V_Temp_IGBT.Offset + 80))));
    adcavrgH->V_Temp_IGBT.add_Digital_Value = 0;

    //	adcavrgH->V_Temp_HS.Digital_Value = adcavrgH->V_Temp_HS.add_Digital_Value * cnt_inverse;
    //	adcavrgH->V_Temp_HS.Value = (adcH->V_Temp_HS.Gain * (adcavrgH->V_Temp_HS.Digital_Value - (adcH->V_Temp_HS.Offset)));
    //	adcavrgH->V_Temp_HS.add_Digital_Value = 0;
    //
    //	adcavrgH->V_P5V.Digital_Value = adcavrgH->V_P5V.add_Digital_Value * cnt_inverse;
    //	adcavrgH->V_P5V.Value = (adcH->V_P5V.Gain * (adcavrgH->V_P5V.Digital_Value - (adcH->V_P5V.Offset)));
    //	adcavrgH->V_P5V.add_Digital_Value = 0;
    //
    //	adcavrgH->V_P12V.Digital_Value = adcavrgH->V_P12V.add_Digital_Value * cnt_inverse;
    //	adcavrgH->V_P12V.Value = (adcH->V_P12V.Gain * (adcavrgH->V_P12V.Digital_Value - (adcH->V_P12V.Offset)));
    //	adcavrgH->V_P12V.add_Digital_Value = 0;
    //
    //	adcavrgH->V_P15V.Digital_Value = adcavrgH->V_P15V.add_Digital_Value * cnt_inverse;
    //	adcavrgH->V_P15V.Value = (adcH->V_P15V.Gain * (adcavrgH->V_P15V.Digital_Value - (adcH->V_P15V.Offset)));
    //	adcavrgH->V_P15V.add_Digital_Value = 0;

    adcavrgH->V_Acc1.Digital_Value     = adcavrgH->V_Acc1.add_Digital_Value * cnt_inverse;
    adcavrgH->V_Acc1.Value             = (adcH->V_Acc1.Gain * (adcavrgH->V_Acc1.Digital_Value - (adcH->V_Acc1.Offset)));
    adcavrgH->V_Acc1.add_Digital_Value = 0;

    // adcavrgH->V_Acc2.Digital_Value = adcavrgH->V_Acc2.add_Digital_Value * cnt_inverse;
    // adcavrgH->V_Acc2.Value = (adcH->V_Acc2.Gain * (adcavrgH->V_Acc2.Digital_Value - (adcH->V_Acc2.Offset)));
    // adcavrgH->V_Acc2.add_Digital_Value = 0;

    // adcavrgH->V_Brake.Digital_Value = adcavrgH->V_Brake.add_Digital_Value * cnt_inverse;
    // adcavrgH->V_Brake.Value = (adcH->V_Brake.Gain * (adcavrgH->V_Brake.Digital_Value - (adcH->V_Brake.Offset)));
    // adcavrgH->V_Brake.add_Digital_Value = 0;

    //	adcavrgH->V_VKey.Digital_Value = adcavrgH->V_VKey.add_Digital_Value * cnt_inverse;
    //	adcavrgH->V_VKey.Value = (adcH->V_VKey.Gain * (adcavrgH->V_VKey.Digital_Value - (adcH->V_VKey.Offset)));
    //	adcavrgH->V_VKey.add_Digital_Value = 0;

    adcavrgH->AvrgCntNum = 0;
    adcavrgH->read_flag  = CLEAR;
}

/*********************************************************
 *功能：AD实际值计算
 *输入：AD平均值
 *输出：AD实际值
 *********************************************************/
void Adc_Value_calc(void)
{
    ad_avrg.P5V  = ad_avrg.V_P5V.Value;
    ad_avrg.P12V = ad_avrg.V_P12V.Value;
    ad_avrg.P15V = ad_avrg.V_P15V.Value;

    if (ad_avrg.V_Acc1.Value > 1.0f)
    {
        ad_avrg.Acc1 = 1.0f;
    }
    else
    {
        ad_avrg.Acc1 = ad_avrg.V_Acc1.Value;
    }

    // ad_avrg.Acc2 = ad_avrg.V_Acc2.Value;
    // ad_avrg.Brake = ad_avrg.V_Brake.Value;
    //	ad_avrg.VKey = ad_avrg.V_VKey.Value;
    ad_avrg.Vdc = ad_avrg.V_Vdc.Value;
    //	ad_avrg.HalfVdc = ad_avrg.V_HalfVdc.Value;
    ad_avrg.Idc = ad_avrg.V_Idc.Value;

    if (ad_avrg.Vdc <= 0)
    {
        ad_avrg.Vdc = 1.0f;        // Param_Cfg_Data.str.base_udc;
    }
    decouple.mUdc_count = (SQRT3) / (ad_avrg.Vdc);

    sensorless_smo.VoltPuBase = (ad_avrg.Vdc * (0.577350269189f));

    ad_avrg.Temp_IGBT = Tigbt_Table[(Uint16)(ad_avrg.V_Temp_IGBT.Value)];

    if (1 == Param_Cfg_Data.str.sensor_hs)
    {
        ad_avrg.Temp_HS = Tpcu_Table[(Uint16)(ad_avrg.V_Temp_HS.Value)];
    }
    else
    {
        ad_avrg.Temp_HS = 25;
    }

    if (1 == Param_Cfg_Data.str.sensor_motor1)
    {
        ad_avrg.Temp_Motor1 = Tmotor_Table[(Uint16)(ad_avrg.V_Temp_Motor1.Value)];
    }
    else
    {
        ad_avrg.Temp_Motor1 = 25;
    }

    if (1 == Param_Cfg_Data.str.sensor_motor2)
    {
        ad_avrg.Temp_Motor2 = Tmotor_Table[(Uint16)(ad_avrg.V_Temp_Motor2.Value)];
    }
    else
    {
        ad_avrg.Temp_Motor2 = 25;
    }

    if ((1 == Param_Cfg_Data.str.sensor_motor1) && (1 == Param_Cfg_Data.str.sensor_motor2))
    {
        ad_avrg.Temp_Motor_Big = (ad_avrg.Temp_Motor1 > ad_avrg.Temp_Motor2) ? ad_avrg.Temp_Motor1 : ad_avrg.Temp_Motor2;
    }
    else if ((1 == Param_Cfg_Data.str.sensor_motor1) && (0 == Param_Cfg_Data.str.sensor_motor2))
    {
        ad_avrg.Temp_Motor_Big = ad_avrg.Temp_Motor1;
    }
    else if ((0 == Param_Cfg_Data.str.sensor_motor1) && (1 == Param_Cfg_Data.str.sensor_motor2))
    {
        ad_avrg.Temp_Motor_Big = ad_avrg.Temp_Motor2;
    }
    else
    {
        ad_avrg.Temp_Motor_Big = 25;
    }
}


/**********************************************************
 *功能：实现adc应用层配置
 ***********************************************************/
void Adc_Para_init(ADC_Handle adcHandle)
{
    ADC_Obj* adc = (ADC_Obj*)adcHandle;
    Adc_USER_Value_init(adc);
    Adc_USER_Chanle_init(adc);
    Adc_USER_Gain_init(adc, &Param_Cfg_Data);
    Adc_USER_Offset_init(adc, &Param_Cfg_Data);
}


#endif
