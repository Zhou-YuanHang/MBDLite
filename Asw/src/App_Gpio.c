#ifndef APP_GPIO_C
#define APP_GPIO_C

// 头文件
//============================================
#include "main.h"

void Gpio_Input_Init(GPIO_SIGNAL_STRUTE * gpio_handle)
{
    Uint16 i = 0;

    for(i = 0; i <= 9; i++)
    {
        gpio_handle->array[i].cnt = 0;
    }

    gpio_handle->str.Gpio_AntiTheftSignal.original_signal = 0;
    gpio_handle->str.Gpio_RepairSignal.original_signal = 0;
    gpio_handle->str.Gpio_ABSSignal.original_signal = 0;
    gpio_handle->str.Gpio_HDCSignal.original_signal = 0;
    gpio_handle->str.Gpio_BackSignal.original_signal = 0;
    gpio_handle->str.Gpio_CCSSignal.original_signal = 0;
    gpio_handle->str.Gpio_SportSignal.original_signal = 0;
    gpio_handle->str.Gpio_KGearSignal.original_signal = 0;
    gpio_handle->str.Gpio_BrakeSignal.original_signal = 0;

    gpio_handle->str.Gpio_AntiTheftSignal.signal = 0;
    gpio_handle->str.Gpio_RepairSignal.signal = 0;
    gpio_handle->str.Gpio_ABSSignal.signal = 0;
    gpio_handle->str.Gpio_HDCSignal.signal = 0;
    gpio_handle->str.Gpio_BackSignal.signal = 0;
    gpio_handle->str.Gpio_CCSSignal.signal = 0;
    gpio_handle->str.Gpio_SportSignal.signal = 0;
    gpio_handle->str.Gpio_KGearSignal.signal = 0;
    gpio_handle->str.Gpio_BrakeSignal.signal = 0;
}

/*********************************************************************
 * 功能描述：中断数字量数据读取
 * 输入参数：None
 * 输出参数：中断数字量输入数据
 ********************************************************************/

void Interrupt_TZ_Input_Get()
{
    if (check_self.u16_Over_Flag == 1)
    {
        if (PIN_SET == GPIOInput_DGI_OverCurrent_EMB_b())
        {
            System_Fault.bit.TZ_Fault = TRUE;
        }
    }
}

/*********************************************************************
 * 功能描述：数字量数据读取
 * 输入参数：None
 * 输出参数：数字量输入数据
 ********************************************************************/
void Gpio_Input_Get(GPIO_SIGNAL_STRUTE * gpio_handle)
{

    gpio_handle->str.Gpio_AntiTheftSignal.original_signal = GPIOInput_DGI_FD_b();
    gpio_handle->str.Gpio_RepairSignal.original_signal = GPIOInput_DGI_XH_b(); /// 修复   预留
    gpio_handle->str.Gpio_ABSSignal.original_signal = GPIOInput_DGI_ABS_b();   // abs  预留
    gpio_handle->str.Gpio_HDCSignal.original_signal = GPIOInput_DGI_DP_b();
    gpio_handle->str.Gpio_BackSignal.original_signal = GPIOInput_DGI_DC_b();
    gpio_handle->str.Gpio_CCSSignal.original_signal = GPIOInput_DGI_SG1_b();   // 定速巡航
    gpio_handle->str.Gpio_SportSignal.original_signal = GPIOInput_DGI_SG2_b(); // 超级加速
    gpio_handle->str.Gpio_KGearSignal.original_signal = GPIOInput_DGI_DW_b();
    gpio_handle->str.Gpio_BrakeSignal.original_signal = GPIOInput_DGI_BKL_b();
}

/*********************************************************************
 * 功能描述：数字量数据滤波
 * 输入参数：数字量输入数据
 * 输出参数：数字量滤波数据
 ********************************************************************/
void Gpio_Signal_Filter(void)
{
    Uint16 i = 0;

    for(i=0; i<=9; i++)
    {
        if ((Gpio_Input_Signal.array[i].original_signal ^ Gpio_Input_Signal.array[i].signal) == 1U)
        {
            Gpio_Input_Signal.array[i].cnt++;
            if (Gpio_Input_Signal.array[i].cnt >= 10U)
            {
                Gpio_Input_Signal.array[i].signal = Gpio_Input_Signal.array[i].original_signal;
                Gpio_Input_Signal.array[i].cnt = 0;
            }
        }
        else
        {
            Gpio_Input_Signal.array[i].cnt = 0;
        }
    }
}

#endif
