#ifndef APP_CURRENTCTRL_C
#define APP_CURRENTCTRL_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
// #pragma CODE_SECTION(Current_Ctrl,"ramfuncs");

// 内部函数定义
//============================================

/*********************************************************
 *功能：电流控制数据初始化
 *输入：None
 *输出：None
 **********************************************************/
void Current_Ctrl_Init(CIRRENT_CTRL_T *current_ctrl_handle)
{
    current_ctrl_handle->mId_Give = 0;
    current_ctrl_handle->mIq_Give = 0;
    current_ctrl_handle->mId_Fliter = 0;
    current_ctrl_handle->mIq_Fliter = 0;

    current_ctrl_handle->mInverse_Max_Speed = 1.0 / Param_Cfg_Data.str.max_speed; // 最高转速的倒数
}

/*********************************************************
 *功能：电流环PI计算
 *输入：id，iq，isd，isq
 *输出：vd，vq
 **********************************************************/
__RAM_FUNC void Current_Ctrl(void)
// void Current_Ctrl(void)
{
    float Id_Step_1 = 0;
    float Id_Step_2 = 0;
    float Iq_Step = 0;

    float Id_Kp = 0;
    float Id_Ki = 0;
    float Iq_Kp = 0;
    float Iq_Ki = 0;

    if (TESTBED == Param_Cfg_Data.str.command_source)
    {
        Id_Kp = Param_Cfg_Data.str.id_kp;
        Id_Ki = Param_Cfg_Data.str.id_ki;
        Iq_Kp = Param_Cfg_Data.str.iq_kp;
        Iq_Ki = Param_Cfg_Data.str.iq_ki;
    }
    else if (ANALOG == Param_Cfg_Data.str.command_source)
    {
        Id_Kp = speed_calc.Speed_20ms_ABS * 2.0f;
        Id_Ki = 300;
        Iq_Kp = speed_calc.Speed_20ms_ABS * 2.0f;
        Iq_Ki = 300;

        if (Id_Kp < 500)
        {
            Id_Kp = 500;
        }
        // if (Id_Ki < 150)
        // {
        //     Id_Ki = 150;
        // }
        if (Iq_Kp < 500)
        {
            Iq_Kp = 500;
        }
        // if (Iq_Ki < 150)
        // {
        //     Iq_Ki = 150;
        // }
    }
		
		Param_Cfg_Data.str.rms_fault_set_rsv30 = Iq_Kp;

    pid_id.Kp = (Id_Kp * (0.000001f));
    pid_id.Ki = (Id_Ki * pwmprdchg.PwmPrd);

    pid_iq.Kp = (Iq_Kp * (0.000001f));
    pid_iq.Ki = (Iq_Ki * pwmprdchg.PwmPrd);

	if(cAgeingMode == work_cmd_source.Mode_Cmd)
	{
		Id_Step_1 = (0.02f);
		Id_Step_2 = (0.02f);
		Iq_Step = (0.02f);
	}
	else
	{
		if(TESTBED == Param_Cfg_Data.str.command_source)
		{
			Id_Step_1 = (((0.0001) * Param_Cfg_Data.str.id_step_1) * pwmprdchg.PwmPrdCoffe);  //id递增
			Id_Step_2 = (((0.0001) * Param_Cfg_Data.str.id_step_2) * pwmprdchg.PwmPrdCoffe);  //id递减
			Iq_Step = (((0.0001) * Param_Cfg_Data.str.iq_step) * pwmprdchg.PwmPrdCoffe);
		}
		else
		{
			Id_Step_2 = (10.0f); // id递增
			Iq_Step = (10.0f); // iq递增
			Id_Step_1 = (10.0f);
		}

    }

    GIVE_SLOPE_DOUBLE_DIR(current_ctrl.mId_Give, current_ctrl.mId_Fliter, Id_Step_1, Id_Step_2);
    pid_id.Ref = current_ctrl.mId_Fliter;
    pid_id.Fdb = park.Ds_Filter;
    PID_INTLIMIT_CALC(pid_id);

    GIVE_SLOPE(current_ctrl.mIq_Give, current_ctrl.mIq_Fliter, Iq_Step);
    pid_iq.Ref = current_ctrl.mIq_Fliter; //后台下发的iq电流
    pid_iq.Fdb = park.Qs_Filter;
    PID_INTLIMIT_CALC(pid_iq);
}

#endif
