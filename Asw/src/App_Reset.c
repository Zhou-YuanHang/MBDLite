#ifndef APP_RESET_C
#define APP_RESET_C

// 头文件
//============================================
#include "main.h"
#include "App_Vd_Vq_Table.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Work_Enable,"ramfuncs");

// 内部函数定义
//============================================


/*********************************************************************
 * 功能描述：PID参数复位
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Clear_Pid_Single(PIDREG_T* ptr)
{
    ptr->Out       = 0;        //输出
    ptr->Ref       = 0;        //给定
    ptr->Fdb       = 0;        //反馈
    ptr->Ui        = 0;        //积分项
    ptr->Up1       = 0;        //输出
    ptr->SatErr    = 0;        //抗积分保护项
    ptr->OutPreSat = 0;
}

/*********************************************************************
 * 功能描述：核心算法数据复位
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Core_Reset(void)
{
    if (1 == work_state.u16_Core_Reset_Flag)
    {
        work_state.u16_Core_Reset_Flag = 0;

        Clear_Pid_Single(&pid_id);
        Clear_Pid_Single(&pid_iq);

        current_ctrl.mId_Give = 0;
        current_ctrl.mIq_Give = 0;

        current_ctrl.mId_Fliter = 0;
        current_ctrl.mIq_Fliter = 0;

        park.Alpha  = 0;
        park.Beta   = 0;
        clark.alpha = 0;
        clark.beta  = 0;

        park.Ds = 0;
        park.Qs = 0;

        park.Ds_Filter = 0;
        park.Qs_Filter = 0;

        decouple.mUd = 0;        //考虑到母线波动  并标幺
        decouple.mUq = 0;

        Vdq_limit.Ud_In = 0;
        Vdq_limit.Uq_In = 0;

        Vdq_limit.Ud_Out = 0;
        Vdq_limit.Uq_Out = 0;

        ipark.Ds = 0;
        ipark.Qs = 0;

        ipark.Alpha  = 0;
        ipark.Beta   = 0;
        svpwm.Ualpha = 0;
        svpwm.Ubeta  = 0;

        svpwm.Ta = 0;
        svpwm.Tb = 0;
        svpwm.Tc = 0;

        vdq_calc.mVdWeak = 0;
        vdq_calc.mVqWeak = 0;
        vdq_calc.mVdq    = 0;
        vdq_calc.mVdq1   = 0;

        vdq_calc.UdFilt = 0;
        vdq_calc.UqFilt = 0;

        voltloop.VMAP     = 0;
        voltloop.VMAPFilt = 0;

        volt.VAlpha = 0;
        volt.VBeta  = 0;

        dccurrent.CurOut = 0;

        theta_calc.mTheta     = 0;
        theta_calc.mTheta_Cur = 0;
        theta_calc.mTheta_Vol = 0;

        vvvf_ctrl.Cnt      = 0;
        vvvf_ctrl.Freq_Cmd = 0;
        vvvf_ctrl.Vsd      = 0;
        vvvf_ctrl.Vsq      = 0;

        sensorless_smo.EstEalphaRaw   = 0;
        sensorless_smo.EstEbetaRaw    = 0;
        sensorless_smo.EstEalpha      = 0;
        sensorless_smo.EstEbeta       = 0;
        sensorless_smo.EstIalpha      = 0;
        sensorless_smo.EstIbeta       = 0;
        sensorless_smo.theta_integral = 0;
        sensorless_smo.we             = 0;
        sensorless_smo.we2            = 0;

        sensorless_hfi.theta_hfi        = 0;
        sensorless_hfi.theta            = 0;
        sensorless_hfi.comp_theta       = 0;
        sensorless_hfi.comp_theta_tmp   = 0;
        sensorless_hfi.crosat_theta_tmp = 0;
        sensorless_hfi.crosat_theta     = 0;
        sensorless_hfi.crosat_we        = 0;
        sensorless_hfi.theta            = 0;
        sensorless_hfi.we               = 0;

        FOFEalpha.yk_1 = 0;
        FOFEbeta.yk_1  = 0;
        FOFwe.yk_1     = 0;

        LPF_ID.yk_1 = 0;
        LPF_IQ.yk_1 = 0;

        LPF_WeakId.yk_1 = 0;

        DF2nd_reset(&hfi_id_BPF);
        DF2nd_reset(&hfi_iq_BPF);
        DF2nd_reset(&id_BSF);
        DF2nd_reset(&iq_BSF);
        DF2nd_reset(&hfi_id_dtheta_LPF);
        DF2nd_reset(&hfi_iq_dtheta_LPF);
        DF2nd_reset(&hfi_we_LPF);

        hfi_smo_switch.w_hfi     = 0;
        hfi_smo_switch.w_smo     = 0;
        hfi_smo_switch.theta_hfi = 0;
        hfi_smo_switch.theta_smo = 0;
        hfi_smo_switch.theta_r   = 0;        //复合观测器输出 theta

        hfi_smo_switch.cnt            = 0;
        hfi_smo_switch.cnt2           = 0;
        hfi_smo_switch.cnt3           = 0;
        hfi_smo_switch.cnt4           = 0;
        hfi_smo_switch.err_cnt        = 0;
        hfi_smo_switch.start_wait_cnt = 0;
        hfi_smo_switch.start_flg      = 0;
        hfi_smo_switch.weight_alpha   = 0;                  //初始权重
        hfi_smo_switch.state          = EST_HFI_RUN;        //初始状态

        hfi_smo_switch.hfi_flg = 1;        //打开Hfi
        hfi_smo_switch.smo_flg = 0;        // close smo

        hfi_smo_switch.smo_valid_flg = 0;
        hfi_smo_switch.smo_valid_cnt = 0;

        hfi_smo_switch.switchTime = 0;

        hfi_smo_switch.w_l     = 0;
        hfi_smo_switch.w_h     = 0;
        hfi_smo_switch.w_r     = 0;
        hfi_smo_switch.w_r_old = 0;

        Clear_Pid_Single(&pid_pll);

        Clear_Pid_Single(&hfi_pid_iq);
        Clear_Pid_Single(&hfi_pid_id);
        Clear_Pid_Single(&cro_sat);

        // ClearEpwmCmpaValue(&Epwm_module,(PWM_Number_e)(PWM_MODULE_NUMBER));//清除比较寄存器
    }
}

/*********************************************************************
 * 功能描述：控制数据复位
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Ctrl_Reset(void)
{
    Work_Cmd_Init(&work_cmd);
    Work_Cmd_Init(&work_cmd_task);
    Work_Cmd_Init(&work_cmd_core);
    Torque_Ctrl_Init(&torque_ctrl);
    Speed_Ctrl_Init(&speed_ctrl);
    Clear_Pid_Single(&pid_spd);
    VoltLoop_Init();
    Clear_Pid_Single(&pid_weakid);
}

/*********************************************************************
 * 功能描述：VSD,VSQ电压表查询
 * 输入参数：转速
 * 输出参数：VSD,VSQ
 ********************************************************************/
void Vsd_Vsq_Map(void)
{
    Uint16 u16_array_index = 0;
    u16_array_index        = (Uint16)(speed_calc.Speed_20ms_ABS / 150U);

    pid_id.Out = ((0.0f - (float)VSD_TABLE[u16_array_index]) * (1.732f)) / Param_Cfg_Data.str.base_udc;
    pid_iq.Out = ((float)(VSQ_TABLE[u16_array_index]) * (1.732f)) / Param_Cfg_Data.str.base_udc;
}

/*********************************************************************
 * 功能描述：强发PWM
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/

void Force_Pwm(void)
{
    svpwm.Ta = 1.0f * CmapA / Pwm_Period_reg;
    svpwm.Tb = 1.0f * CmapB / Pwm_Period_reg;
    svpwm.Tc = 1.0f * CmapC / Pwm_Period_reg;
    SvpwmCtrl(&svpwm, &pwmprdchg);
    Work_Enable();
}

/*********************************************************************
 * 功能描述：关闭PWM
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Work_Close(void)
{
    if (1U == work_state.u16_Igbt_Work_Flag)
    {
#if 0
        EALLOW;
        Epwm_module.EPWM[0]->TZFRC.bit.OST = 1;  /*Forces      TZFRC 错误区强制寄存器*/
        Epwm_module.EPWM[1]->TZFRC.bit.OST = 1;  /*Forces  此位OST功能：通过软件强制生成一次错误事件*/
        Epwm_module.EPWM[2]->TZFRC.bit.OST = 1;  /*Forces  0：写入0被忽略  1:强制生成一次性错误事件并设定TZCLR【OST】*/

        Epwm_module.EPWM[0]->TZCTL.bit.TZB = 2;            /*有错误时,有错误时,2  强制EPWMxB为低的状态*/
        Epwm_module.EPWM[0]->TZCTL.bit.TZA = 2;

        Epwm_module.EPWM[1]->TZCTL.bit.TZB = 2;            /*有错误时,有错误时,2  强制EPWMxB为低的状态*/
        Epwm_module.EPWM[1]->TZCTL.bit.TZA = 2;

        Epwm_module.EPWM[2]->TZCTL.bit.TZB = 2;            /*有错误时,有错误时,2  强制EPWMxB为低的状态*/
        Epwm_module.EPWM[2]->TZCTL.bit.TZA = 2;
        EDIS;
#endif
        work_state.u16_Igbt_Work_Flag = 0;
        DisablePWM();
    }
}

/*********************************************************************
 * 功能描述：使能PWM输出
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Work_Enable(void)
{
    if (0U == work_state.u16_Igbt_Work_Flag)
    {
        work_state.u16_Igbt_Work_Flag  = 1;
        work_state.u16_Core_Reset_Flag = 1;

#if 0
			EALLOW;
			Epwm_module.EPWM[0]->TZCLR.bit.OST = 1;                   /*Clears OST一次性错误（OST）锁存清除标志*/
			Epwm_module.EPWM[1]->TZCLR.bit.OST = 1;                    /*Clears    0：无效，总是读回0:；1：解除错误（设定）状态*/
			Epwm_module.EPWM[2]->TZCLR.bit.OST = 1;
			EDIS;
			Epwm_module.EPWM[0]->DBCTL.bit.POLSEL = DB_ACTV_HIC;       /*启用反相*/
			Epwm_module.EPWM[1]->DBCTL.bit.POLSEL = DB_ACTV_HIC;
			Epwm_module.EPWM[2]->DBCTL.bit.POLSEL = DB_ACTV_HIC;
			Epwm_module.EPWM[0]->AQCSFRC.bit.CSFB = 0;
			Epwm_module.EPWM[0]->AQCSFRC.bit.CSFA = 0;
			Epwm_module.EPWM[1]->AQCSFRC.bit.CSFB = 0;
			Epwm_module.EPWM[1]->AQCSFRC.bit.CSFA = 0;
			Epwm_module.EPWM[2]->AQCSFRC.bit.CSFB = 0;
			Epwm_module.EPWM[2]->AQCSFRC.bit.CSFA = 0;
#endif
        EnablePWM();
    }
}

#endif
