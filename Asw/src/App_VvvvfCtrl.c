#ifndef APP_VVVFCTRL_C
#define APP_VVVFCTRL_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Vvvf_Ctrl,"ramfuncs");

// 内部函数定义
//============================================


/*********************************************************
*功能：VVVF控制数据初始化
*输入：None
*输出：None
**********************************************************/
void Vvvf_Ctrl_Init(VVVF_CTRL_T * vvvf_ctrl_handle)
{
    vvvf_ctrl_handle->Freq_Base = 60.0f; //default
    vvvf_ctrl_handle->Freq_Max = 50.0f; //
    vvvf_ctrl_handle->Freq_Min = vvvf_ctrl_handle->Freq_Max / 10; 

    vvvf_ctrl_handle->VF_U_Max = 48.0f * 0.816496f;  // UDC*1.414/1.732
    vvvf_ctrl_handle->VF_U_Min = 4.0f;
    /*vvvf_ctrl_handle->K_VF_Factor = _IQmpy(_IQdiv((vvvf_ctrl_handle->VF_U_Max - vvvf_ctrl_handle->VF_U_Min) * 100, (_iq)(vvvf_ctrl_handle->Freq_Max - vvvf_ctrl_handle->Freq_Min) * (_iq)(vvvf_ctrl_handle->Freq_Max - vvvf_ctrl_handle->Freq_Min) )
                                        , _IQdiv(vvvf_ctrl_handle->Freq_Base * vvvf_ctrl_handle->Freq_Base, (_iq)3111240) );*/
    vvvf_ctrl_handle->K_VF_Factor = (((vvvf_ctrl_handle->VF_U_Max - vvvf_ctrl_handle->VF_U_Min) / (48.0f * SQRT2))
                                      * (vvvf_ctrl_handle->Freq_Base / (vvvf_ctrl_handle->Freq_Max - vvvf_ctrl_handle->Freq_Min)));

    vvvf_ctrl_handle->IQ_VF_U_Min = (vvvf_ctrl_handle->VF_U_Min / (48.0f * SQRT2));
    vvvf_ctrl_handle->IQ_VF_F_Min = (vvvf_ctrl_handle->Freq_Min / vvvf_ctrl_handle->Freq_Base);

    vvvf_ctrl_handle->Freq_Cmd = 0;
    vvvf_ctrl_handle->Cnt = 0;
    vvvf_ctrl_handle->Vsd = 0;
    vvvf_ctrl_handle->Vsq = 0;
}

/*********************************************************
*功能：VVVF控制计算
*输入：
*输出：vd，vq，theta
**********************************************************/
__RAM_FUNC void Vvvf_Ctrl(void)
//void Vvvf_Ctrl(void)
{
    float iqtmp_freq = 0;
    float iqtmp_V = 0;

    if(vvvf_ctrl.Cnt < 10000)
    {
        vvvf_ctrl.Cnt ++;
    }
    else
    {
        GIVE_SLOPE(work_cmd_task.Freq_Cmd, vvvf_ctrl.Freq_Cmd, (0.0001f));
    }

    iqtmp_freq = vvvf_ctrl.Freq_Cmd / vvvf_ctrl.Freq_Base;

    if(iqtmp_freq == 0)
    {
      vvvf_ctrl.Vsd = 0;
			vvvf_ctrl.Vsq = (0.07f);
    }
    else
    {
        iqtmp_freq = iqtmp_freq - vvvf_ctrl.IQ_VF_F_Min;
        if(iqtmp_freq < 0)
        {
            iqtmp_freq = 0;
        }
        //iqtmp_V = (iqtmp_freq * iqtmp_freq);
        iqtmp_V = iqtmp_freq;
       // vvvf_ctrl.Vsd = vvvf_ctrl.IQ_VF_U_Min + (iqtmp_V * vvvf_ctrl.K_VF_Factor);
		vvvf_ctrl.Vsq = vvvf_ctrl.IQ_VF_U_Min + (iqtmp_V * vvvf_ctrl.K_VF_Factor);
				
		// for test
		vvvf_ctrl.Vsd = 0.707f * vvvf_ctrl.Vsq;
		vvvf_ctrl.Vsq = 0.707f * vvvf_ctrl.Vsq;
    }

    if(vvvf_ctrl.Vsq > (0.2773672f))//0.5773672
    {
        vvvf_ctrl.Vsq = (0.2773672f);
			  vvvf_ctrl.Vsd = 0;
    }


}

#endif
