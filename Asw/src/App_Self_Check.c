#ifndef APP_SELF_CHECK_C
#define APP_SELF_CHECK_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：上电自检数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Check_Self_Init(CHECK_SELF_T* check_handle)
{
    check_handle->u16_Offset_Cnt      = 0;
    check_handle->u16_Check_Self_Ferq = 300;

    check_handle->u16_Over_Flag  = 0;
    check_handle->u16_Check_Flag = 0;

    check_handle->u16_Get_Offset_Flag = 0;
}

/*********************************************************************
 * 功能描述：传感器上电自检
 * 输入参数：电流ad采样数据
 * 输出参数：自检故障标志
 ********************************************************************/
void Sensor_Self_Check(void)
{
    Uint16 i = 0;

    if (check_self.u16_Offset_Cnt < check_self.u16_Check_Self_Ferq)
    {
        check_self.u16_Offset_Cnt += 1;
        if (check_self.u16_Offset_Cnt > (check_self.u16_Check_Self_Ferq - ad_obj.AvrCntNum))
        {
            ad_obj.Ia.Offset_Sum += ad_obj.Ia.Digital_Value;
            ad_obj.Ib.Offset_Sum += ad_obj.Ib.Digital_Value;
            ad_obj.Ic.Offset_Sum += ad_obj.Ic.Digital_Value;


            i = check_self.u16_Check_Self_Ferq - check_self.u16_Offset_Cnt;
            Adc_USER_Offset_AutosetOne(&ad_obj, &(ad_obj.Ia), i);
            Adc_USER_Offset_AutosetOne(&ad_obj, &(ad_obj.Ib), i);
            Adc_USER_Offset_AutosetOne(&ad_obj, &(ad_obj.Ic), i);
            Adc_USER_Offset_AutosetOne(&ad_obj, &(ad_obj.V_Acc1), i);
        }
    }
    else
    {
        if (check_self.u16_Check_Flag == 0)
        {
            check_self.u16_Check_Flag = 1;

            if ((Param_Cfg_Data.str.sample_mode == ABC_SAMPLE) || (Param_Cfg_Data.str.sample_mode == AB_SAMPLE) || (Param_Cfg_Data.str.sample_mode == AC_SAMPLE))
            {
                if (Adc_USER_Offset_WarnOne(&(ad_obj.Ia)))
                {
                    System_Fault.bit.Ia_Sensor_Fault = TRUE;
                }
            }
            if ((Param_Cfg_Data.str.sample_mode == ABC_SAMPLE) || (Param_Cfg_Data.str.sample_mode == AB_SAMPLE) || (Param_Cfg_Data.str.sample_mode == BC_SAMPLE))
            {
                if (Adc_USER_Offset_WarnOne(&(ad_obj.Ib)))
                {
                    System_Fault.bit.Ib_Sensor_Fault = TRUE;
                }
            }
            if ((Param_Cfg_Data.str.sample_mode == ABC_SAMPLE) || (Param_Cfg_Data.str.sample_mode == AC_SAMPLE) || (Param_Cfg_Data.str.sample_mode == BC_SAMPLE))
            {
                if (Adc_USER_Offset_WarnOne(&(ad_obj.Ic)))
                {
                    System_Fault.bit.Ic_Sensor_Fault = TRUE;
                }
            }

            if (Adc_USER_Offset_WarnOne(&(ad_obj.V_Acc1)))
            {
                System_Fault.bit.Acc_Sensor_Fault = FALSE;
            }

            // ClearTZFLG();

            check_self.u16_Over_Flag = 1;        //自检结束标志
        }
    }
}

/*********************************************************************
 * 功能描述：传感器offset获取
 * 输入参数：ad采样数据
 * 输出参数：offset值
 ********************************************************************/
void Get_Sensor_Offset(ADC_Handle adcHandle)
{
    // Uint16 Cnt = 0;
    Uint16 i = 0;
    Uint16 j = 0;

    ADC_Obj* adc = (ADC_Obj*)adcHandle;

    if ((speed_calc.Speed_20ms_ABS < (50.0f)) && (work_state.u16_Igbt_Work_Flag == 0) && (check_self.u16_Get_Offset_Flag == 0))
    {
        check_self.u16_Get_Offset_Flag = 1;

        for (j = 0; j < adc->AvrCntNum; j++)
        {

            i = adc->AvrCntNum - j - 1;

            ad_obj.Ia.Offset_Sum += ad_obj.Ia.Digital_Value;
            ad_obj.Ib.Offset_Sum += ad_obj.Ib.Digital_Value;
            ad_obj.Ic.Offset_Sum += ad_obj.Ic.Digital_Value;

            Adc_USER_Offset_AutosetOne(adc, &(adc->Ia), i);
            Adc_USER_Offset_AutosetOne(adc, &(adc->Ib), i);
            Adc_USER_Offset_AutosetOne(adc, &(adc->Ic), i);
        }

        //------------------------------------------------------------
        //传感器故障告警  考虑非三相传感器全部采样

        if ((Param_Cfg_Data.str.sample_mode == ABC_SAMPLE) || (Param_Cfg_Data.str.sample_mode == AB_SAMPLE) || (Param_Cfg_Data.str.sample_mode == AC_SAMPLE))
        {
            if (Adc_USER_Offset_WarnOne(&(ad_obj.Ia)))
            {
                System_Fault.bit.Ia_Sensor_Fault = TRUE;
            }
        }
        if ((Param_Cfg_Data.str.sample_mode == ABC_SAMPLE) || (Param_Cfg_Data.str.sample_mode == AB_SAMPLE) || (Param_Cfg_Data.str.sample_mode == BC_SAMPLE))
        {
            if (Adc_USER_Offset_WarnOne(&(ad_obj.Ib)))
            {
                System_Fault.bit.Ib_Sensor_Fault = TRUE;
            }
        }
        if ((Param_Cfg_Data.str.sample_mode == ABC_SAMPLE) || (Param_Cfg_Data.str.sample_mode == AC_SAMPLE) || (Param_Cfg_Data.str.sample_mode == BC_SAMPLE))
        {
            if (Adc_USER_Offset_WarnOne(&(ad_obj.Ic)))
            {
                System_Fault.bit.Ic_Sensor_Fault = TRUE;
            }
        }
    }
}

#endif
