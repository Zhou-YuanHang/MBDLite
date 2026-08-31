#include "main.h"

/*******************
 *  GPIO Config
 *****************/
/***************
 * GPIO_Input
 ***************/

/****
 * 防盗
 * _PA15_P38
 */
en_pin_state_t GPIOInput_DGI_FD_b(void)
{
    en_pin_state_t PortStat = PIN_RESET;
    PortStat                = GPIO_ReadInputPins(GPIO_PORT_A, GPIO_PIN_15);
    return PortStat;
}

/****
 * 陡坡缓降
 * _PB2_P28
 */
en_pin_state_t GPIOInput_DGI_DP_b(void)
{
    en_pin_state_t PortStat = PIN_RESET;
    PortStat                = GPIO_ReadInputPins(GPIO_PORT_B, GPIO_PIN_02);
    return PortStat;
}

/****
 * 预留自适应巡航
 * _PB3_P55
 */
en_pin_state_t GPIOInput_DGI_XH_b(void)
{
    en_pin_state_t PortStat = PIN_RESET;
    PortStat                = GPIO_ReadInputPins(GPIO_PORT_B, GPIO_PIN_03);
    return PortStat;
}

/****
 * 预留开关2
 * _PB5_P41
 */
en_pin_state_t GPIOInput_DGI_SG2_b(void)
{
    en_pin_state_t PortStat = PIN_RESET;
    PortStat                = GPIO_ReadInputPins(GPIO_PORT_B, GPIO_PIN_05);
    return PortStat;
}

/****
 * 倒车
 * _PB6_P42
 */
en_pin_state_t GPIOInput_DGI_DC_b(void)
{
    en_pin_state_t PortStat = PIN_RESET;
    PortStat                = GPIO_ReadInputPins(GPIO_PORT_B, GPIO_PIN_06);
    return PortStat;
}

/****
 * K档调速
 * _PB8_P45
 */
en_pin_state_t GPIOInput_DGI_DW_b(void)
{
    en_pin_state_t PortStat = PIN_RESET;
    PortStat                = GPIO_ReadInputPins(GPIO_PORT_B, GPIO_PIN_08);
    return PortStat;
}

/****
 * 刹车
 * _PB10_P21
 */
en_pin_state_t GPIOInput_DGI_BKL_b(void)
{
    en_pin_state_t PortStat = PIN_RESET;
    PortStat                = GPIO_ReadInputPins(GPIO_PORT_B, GPIO_PIN_10);
    return PortStat;
}

/****
 * 预留ABS
 * _PB4_P40
 */
en_pin_state_t GPIOInput_DGI_ABS_b(void)
{
    en_pin_state_t PortStat = PIN_RESET;
    PortStat                = GPIO_ReadInputPins(GPIO_PORT_B, GPIO_PIN_04);
    return PortStat;
}

/****
 * SG1预留开关
 * _PH2_P01
 */
en_pin_state_t GPIOInput_DGI_SG1_b(void)
{
    en_pin_state_t PortStat = PIN_RESET;
    PortStat                = GPIO_ReadInputPins(GPIO_PORT_H, GPIO_PIN_02);
    return PortStat;
}

/****
 * Tz过流
 * _IN2_P25
 */
uint16_t GPIOInput_DGI_OverCurrent_EMB_b(void)
{
    uint16_t PortStat = PIN_RESET;
    //读寄存器
    PortStat = ReadPWMTz();
    return PortStat;
}


/***************
 * GPIO_Output
 ***************/
/****
 * YXT_OutPut
 * _PC15_P4
 */
void GPIOOutput_DGO_YXT_b(en_pin_state_t YXTState)
{
    if (YXTState == PIN_RESET)
    {
        GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_15);
    }
    else
    {
        GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_15);
    }
}
// /****
// * PD_OutPut
// * _PB9_P62
//*/
// void GPIOOutput_DGO_PD_b(en_pin_state_t PState)
// {
//	    if(PState == PIN_RESET)
//		{
//				GPIO_ResetPins(GPIO_PORT_B, GPIO_PIN_09);
//		}else
//		{
//				GPIO_SetPins(GPIO_PORT_B, GPIO_PIN_09);
//		}
// }
//
/****
 * ECPSC_OutPut 电涡流5V电源驱动
 * _PC13_P2
 */
void GPIOOutput_DGO_ECPSC_b(en_pin_state_t PState)
{
    if (PState == PIN_RESET)
    {
        GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_13);
    }
    else
    {
        GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_13);
    }
}

/****
 * DE_EN 485通讯使能
 * _PB07_P59
 */
void GPIOOutput_DGO_R_DE_b(en_pin_state_t PState)
{
    if (PState == PIN_RESET)
    {
        GPIO_ResetPins(GPIO_PORT_C, GPIO_PIN_14);
    }
    else
    {
        GPIO_SetPins(GPIO_PORT_C, GPIO_PIN_14);
    }
}

/***************
 * ADC_Input
 ***************/


/***************
 * PWM_Output  PWM输出，Value是占空比0~100%
 ***************/

// void PWM_Output_DGO_YB_TIMA_4_PWM5_P3(float32 Value)
// {
//	 SetPWMDutyCycle(Value);
// }
