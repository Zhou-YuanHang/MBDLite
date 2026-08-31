#ifndef APP_GPIO_H
#define APP_GPIO_H

#ifdef __cplusplus
extern "C"
{
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct _GPIO_USER_        //GPIO采样名称定义结构体
{
    Uint16 original_signal  :1;
    Uint16 signal           :1;
    Uint16 cnt              :14;
} GPIO_USER;

    struct GPIO_SIGNAL_STR
    {
        GPIO_USER Gpio_AntiTheftSignal; /// 防盗
        GPIO_USER Gpio_RepairSignal;    /// 巡航/修复
        GPIO_USER Gpio_ABSSignal;       /// ABS
        GPIO_USER Gpio_HDCSignal;       /// 陡坡缓降
        GPIO_USER Gpio_BackSignal;      /// 倒车
        GPIO_USER Gpio_CCSSignal;       /// 定速巡航
        GPIO_USER Gpio_SportSignal;     /// 超级加速
        GPIO_USER Gpio_KGearSignal;     /// k挡
        GPIO_USER Gpio_BrakeSignal;     // 刹车
    };

    typedef volatile union
    {
        struct GPIO_SIGNAL_STR str;
        GPIO_USER array[9];
    } GPIO_SIGNAL_STRUTE;

#ifdef  APP_GPIO_C
#define APP_GPIO_EXTERN
#else
#define APP_GPIO_EXTERN extern
#endif

APP_GPIO_EXTERN GPIO_SIGNAL_STRUTE    Gpio_Input_Signal;     //IO口信号结构体

/*===== 函数定义 =======================*/
APP_GPIO_EXTERN void Gpio_Input_Init(GPIO_SIGNAL_STRUTE * gpio_handle);
APP_GPIO_EXTERN void Interrupt_TZ_Input_Get(void);
APP_GPIO_EXTERN void Gpio_Input_Get(GPIO_SIGNAL_STRUTE * gpio_handle);
APP_GPIO_EXTERN void Gpio_Signal_Filter(void);

#ifdef __cplusplus
}
#endif /* extern "C" */


#endif
