#ifndef APP_PWMPRDCHG_C
#define APP_PWMPRDCHG_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
// #pragma CODE_SECTION(PwmPrdChg_Calc, "ramfuncs");

// 内部函数定义
//============================================
Uint16 Pwm_freq       = 0;
float  Pwm_Period     = 0;
Uint16 Pwm_Period_reg = 0;

Uint16 CmapA = 1000;
Uint16 CmapB = 5000;
Uint16 CmapC = 1000;

Uint16 CmapAPrd = 0;
Uint16 CmapBPrd = 0;
Uint16 CmapCPrd = 0;
/*********************************************************************
 * 功能描述：PWM周期初始化，根据变PWM周期使能为重新初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void PwmPrdChg_Init(PWMPRDCHG_T* pwmprdchgH)
{
    pwmprdchgH->Flag = 0;

    pwmprdchgH->PwmPrdEn = Param_Cfg_Data.str.PWMPrdChgEn;        // 后台参数可配置

    pwmprdchgH->PWMLowHz     = Param_Cfg_Data.str.pwm_freq_low;                                                    // 低开关频率
    pwmprdchgH->PWMHighHz    = Param_Cfg_Data.str.pwm_freq_high;                                                   // 高开关频率
    pwmprdchgH->PWMMidHz     = pwmprdchgH->PWMLowHz + ((pwmprdchgH->PWMHighHz - pwmprdchgH->PWMLowHz) / 2);        // 中间开关频率
    pwmprdchgH->PWMLockRotor = Param_Cfg_Data.str.pwm_low_speed;                                                   // 堵转开管频率


    pwmprdchgH->Spd_low       = (((float)pwmprdchgH->PWMLowHz / 25) * (60.0f / Param_Cfg_Data.str.motor_np));
    pwmprdchgH->Spd_high      = (((float)pwmprdchgH->PWMMidHz / 25) * (60.0f / Param_Cfg_Data.str.motor_np));
    pwmprdchgH->LockRotorFlag = FALSE;

    pwmprdchgH->Cont_2ms_low       = (0.002f * pwmprdchgH->PWMLowHz);            // 2ms定时数低频
    pwmprdchgH->Cont_4ms_low       = (0.004f * pwmprdchgH->PWMLowHz);            // 4ms定时数低频
    pwmprdchgH->Cont_2ms_mid       = (0.002f * pwmprdchgH->PWMMidHz);            // 2ms定时数低频
    pwmprdchgH->Cont_4ms_mid       = (0.004f * pwmprdchgH->PWMMidHz);            // 4ms定时数低频
    pwmprdchgH->Cont_2ms_high      = (0.002f * pwmprdchgH->PWMHighHz);           // 2ms定时数高频
    pwmprdchgH->Cont_4ms_high      = (0.004f * pwmprdchgH->PWMHighHz);           // 4ms定时数高频
    pwmprdchgH->Cont_2ms_LockRotor = (0.002f * pwmprdchgH->PWMLockRotor);        // 2ms定时数高频
    pwmprdchgH->Cont_4ms_LockRotor = (0.004f * pwmprdchgH->PWMLockRotor);        // 4ms定时数高频
    //-----------------------------------------------------------------初始化变量
    pwmprdchgH->Spd         = 0;
    pwmprdchgH->PwmStep     = 0;                                                                    // 变开关频率阶段
    pwmprdchgH->VFAnglestep = ((float)Param_Cfg_Data.str.base_freq / pwmprdchgH->PWMHighHz);        // VF角度给定步长

    // 变开关使能，则上电模式是低开关频率；若不使能，则默认是高开关频率
    if (pwmprdchgH->PwmPrdEn == TRUE)
    {
        pwmprdchgH->CurrPwmHz = pwmprdchgH->PWMLowHz;        // 上电为低开关频率
        pwmprdchgH->OldPwmHz  = pwmprdchgH->CurrPwmHz;
        pwmprdchgH->PwmState  = STATE_LOW;                       // 0
        pwmprdchgH->Cont_2ms  = pwmprdchgH->Cont_2ms_low;        // ROTATE_LOW_2MS;     //低频时2ms定时系数
        pwmprdchgH->Cont_4ms  = pwmprdchgH->Cont_4ms_low;        // ROTATE_LOW_20MS;     //低频时4ms定时系数
    }
    else
    {
        pwmprdchgH->CurrPwmHz = pwmprdchgH->PWMHighHz;        // 上电为高开关频率
        pwmprdchgH->OldPwmHz  = pwmprdchgH->CurrPwmHz;
        pwmprdchgH->PwmState  = STATE_HIGH;                       // 2
        pwmprdchgH->Cont_2ms  = pwmprdchgH->Cont_2ms_high;        // ROTATE_LOW_2MS;     //低频时2ms定时系数
        pwmprdchgH->Cont_4ms  = pwmprdchgH->Cont_4ms_high;        // ROTATE_LOW_20MS;     //低频时4ms定时系数
    }

    pwmprdchgH->U16_Cont_2ms  = (Uint16)pwmprdchgH->Cont_2ms;                                  // 取整
    pwmprdchgH->Cont_Rate_2ms = pwmprdchgH->Cont_2ms / (float)pwmprdchgH->U16_Cont_2ms;        // 计算补偿值
    pwmprdchgH->U16_Cont_4ms  = (Uint16)pwmprdchgH->Cont_4ms;                                  // 取整
    pwmprdchgH->Cont_Rate_4ms = pwmprdchgH->Cont_4ms / (float)pwmprdchgH->U16_Cont_4ms;        // 计算补偿值

    pwmprdchgH->PwmPrd     = Pwm_Period;                                  // PWM周期值1.0/pwmprdchgH->CurrPwmHz;//
    pwmprdchgH->PwmPrdReg  = Pwm_Period_reg;                              // 0.5*pwmprdchgH->PwmPrd*MAIN_CPU_FRE*1e6;//
    pwmprdchgH->PwmPrdRegH = pwmprdchgH->PwmPrdReg - PWM_PERIOD_H;        // 周期寄存器限幅值

    pwmprdchgH->PwmPrdCoffe    = ((float)pwmprdchgH->PWMHighHz / pwmprdchgH->CurrPwmHz);        // 低频时比例系数
    pwmprdchgH->PwmPrdchgCoffe = ((float)pwmprdchgH->OldPwmHz / pwmprdchgH->CurrPwmHz);

    pwmprdchgH->CurKi_q = (((float)Param_Cfg_Data.str.iq_ki * 0.0001f) * pwmprdchgH->PwmPrdCoffe);        // PI电流调节器系数计算
    pwmprdchgH->CurKi_d = (((float)Param_Cfg_Data.str.id_ki * 0.0001f) * pwmprdchgH->PwmPrdCoffe);        // PI电流调节器系数计算

    pwmprdchgH->SpdCoffe_2ms = (60.0f / (0.002f * Param_Cfg_Data.str.rotate_np * 4096));
    pwmprdchgH->SpdCoffe_4ms = (60.0f / (0.004f * Param_Cfg_Data.str.rotate_np * 4096));
}


/*********************************************************************
 * 功能描述：PWM周期计算，改变PWM周期寄存器
 * 输入参数：PWM频率
 * 输出参数：PWM周期，定时限值
 ********************************************************************/
__RAM_FUNC void PwmPrdChg_Calc(void)
// void PwmPrdChg_Calc(void)
{
    if (TRUE == pwmprdchg.PwmPrdEn)
    {
        if (FALSE == pwmprdchg.Flag)
        {
            //------------------------------------------------------------------根据转速判断开关频率切换
            if (FALSE == pwmprdchg.LockRotorFlag)
            {
                switch (pwmprdchg.PwmState)
                {
                case STATE_LOW:
                    if (pwmprdchg.Spd > pwmprdchg.Spd_low)
                    {
                        pwmprdchg.PwmState = STATE_MID;        // 1;
                    }
                    break;
                case STATE_MID:
                    if (pwmprdchg.Spd > pwmprdchg.Spd_high)
                    {
                        pwmprdchg.PwmState = STATE_HIGH;        // 2;
                    }
                    else if (pwmprdchg.Spd < (pwmprdchg.Spd_low - (SPDDELT)))
                    {
                        pwmprdchg.PwmState = STATE_LOW;        // 0;
                    }
                    break;
                case STATE_HIGH:
                    if (pwmprdchg.Spd < (pwmprdchg.Spd_high - (SPDDELT)))
                    {
                        pwmprdchg.PwmState = STATE_MID;        // 1;
                    }
                    break;
                case STATE_LOCKROTOR:
                    pwmprdchg.PwmState = STATE_LOW;
                    break;

                default:
                    break;
                }
            }
            else
            {
                pwmprdchg.PwmState = STATE_LOCKROTOR;        // 1;
            }

            //----------------------------------------------------------------判断低开关频率周期数
            switch (pwmprdchg.PwmState)
            {
            case STATE_LOW:
                pwmprdchg.CurrPwmHz = pwmprdchg.PWMLowHz;
                break;
            case STATE_MID:
                pwmprdchg.CurrPwmHz = pwmprdchg.PWMMidHz;
                break;
            case STATE_HIGH:
                pwmprdchg.CurrPwmHz = pwmprdchg.PWMHighHz;
                break;
            case STATE_LOCKROTOR:
                pwmprdchg.CurrPwmHz = pwmprdchg.PWMLockRotor;
                break;
            default:
                break;
            }
        }

        //-----------------------------------------------------------------计算变开关频率阶段
        if (pwmprdchg.OldPwmHz != pwmprdchg.CurrPwmHz)        // 变开关频率
        {
            if (FALSE == pwmprdchg.Flag)
            {
                pwmprdchg.PwmStep = STEP_0;        // 变开关频率的周期为第一阶段
                pwmprdchg.Flag    = TRUE;
            }
        }
        if (TRUE == pwmprdchg.Flag)
        {
            pwmprdchg.PwmStep++;
            if (pwmprdchg.PwmStep > STEP_4)        // 变开关频率后第三个周期，清零阶段复位
            {
                pwmprdchg.PwmStep  = STEP_0;
                pwmprdchg.Flag     = FALSE;
                pwmprdchg.OldPwmHz = pwmprdchg.CurrPwmHz;
            }
        }

        //---------------------------------------------------------------------PWM
        switch (pwmprdchg.PwmStep)
        {
        case STEP_1:        // 修改比较值加载方式
                            //				PWMA_LDMD = PWM_CMPCTL_LOADAMODE_ZRO;        //设置比较值更新为过零点更新
                            //				PWMB_LDMD = PWM_CMPCTL_LOADAMODE_ZRO;
                            //				PWMC_LDMD = PWM_CMPCTL_LOADAMODE_ZRO;
            break;

        case STEP_2:        // 改变周期值

            pwmprdchg.PwmPrd = 1.0 / pwmprdchg.CurrPwmHz;

            //-------------------------------------------根据开关频率标志为周期值赋值
            pwmprdchg.PwmPrdReg = ((pwmprdchg.PwmPrd * 0.5f) * MAIN_CPU_FRE * 1000000);
            // PWMA_PRD = pwmprdchg.PwmPrdReg;
            // PWMB_PRD = pwmprdchg.PwmPrdReg;
            // PWMC_PRD = pwmprdchg.PwmPrdReg;
            // TMR4_SetPeriodValue(TMR4_UNIT,pwmprdchg.PwmPrdReg);
            PWMOutputPhasePrd(pwmprdchg.PwmPrdReg);
            break;

        case STEP_3:        // 修改加载方式，修改步长类参数。
                            //				PWMA_LDMD = PWM_CMPCTL_LOADAMODE_ZRO_PRD;   //设置比较值过零点与等于周期值都更新
                            //				PWMB_LDMD = PWM_CMPCTL_LOADAMODE_ZRO_PRD;
                            //				PWMC_LDMD = PWM_CMPCTL_LOADAMODE_ZRO_PRD;

            //----------------------------------------------------------------赋值2ms，20ms定时
            pwmprdchg.PwmPrdCoffe = ((float)pwmprdchg.PWMHighHz / pwmprdchg.CurrPwmHz);        // 低开关频率时增大步长类参数

            pwmprdchg.PwmPrdchgCoffe = ((float)pwmprdchg.OldPwmHz / pwmprdchg.CurrPwmHz);
            //----------------------------------------------------------------

            // pwmprdchg.CurKi_q =  (float)Param_Cfg_Data.str.iq_ki * 0.0001f * pwmprdchg.PwmPrdCoffe; // PI电流调节器系数计算
            // pwmprdchg.CurKi_d =  (float)Param_Cfg_Data.str.id_ki * 0.0001f * pwmprdchg.PwmPrdCoffe;
            pwmprdchg.PwmPrdRegH = pwmprdchg.PwmPrdReg - PWM_PERIOD_H;        // PWM周期最大限幅值
            break;

        case STEP_4:        // 速度计算相关
            pwmprdchg.Cont_2ms = (0.002f * pwmprdchg.CurrPwmHz);
            pwmprdchg.Cont_4ms = (0.004f * pwmprdchg.CurrPwmHz);

            pwmprdchg.U16_Cont_2ms  = (Uint16)(pwmprdchg.Cont_2ms);                              // 取整
            pwmprdchg.Cont_Rate_2ms = pwmprdchg.Cont_2ms / (float)pwmprdchg.U16_Cont_2ms;        // 计算补偿值
            pwmprdchg.U16_Cont_4ms  = (Uint16)(pwmprdchg.Cont_4ms);                              // 取整
            pwmprdchg.Cont_Rate_4ms = pwmprdchg.Cont_4ms / (float)pwmprdchg.U16_Cont_4ms;        // 计算补偿值
            break;

        default:
            break;
        }
    }
}

#endif
