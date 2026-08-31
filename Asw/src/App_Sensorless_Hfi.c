#ifndef  APP_SENSORLESS_HFI_C
#define  APP_SENSORLESS_HFI_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================


void DirectionAngle(float32 id , float32 *angle)
{
	static  uint16_t i=0;
	static  float32 Id_Max=0;
	static  float32 Id_Min=0;
	if(i<500)
	{
		if(id>Id_Max)
		{
			id = Id_Max;
		}
		if(id<Id_Min)
		{
			id = Id_Min;
		}
		i++;
	}
	else
	{
		
	}
	
}

void SensorlessHfiParaInit(void)
{
//    float32 tmp;

    float32 voltMaxPUbase = (float32)Param_Cfg_Data.str.base_udc / 1.73205080757f;
    float32 outFreqMax = (float32)Param_Cfg_Data.str.max_speed * Param_Cfg_Data.str.motor_np / 60;
    float32 currMaxPUbase = (float32)Param_Cfg_Data.str.Is_Max;

    HfiPara.id_Kp = 0;
    HfiPara.id_Ki = 0;
    HfiPara.iq_Kp = 0;
    HfiPara.iq_Ki = 0;
    HfiPara.iq_Kp1 = 0;
    HfiPara.iq_Ki1 = 0;

    HfiPara.InjectUAmp = Param_Cfg_Data.str.rms_fault_set_rsv12;    /*注入电压幅值*/
    HfiPara.InjectUfrq = Param_Cfg_Data.str.rms_fault_set_rsv13;    /*注入频率*/
    //HfiPara.InjectUAmp = 60;    /*注入电压幅值*/
    //HfiPara.InjectUfrq = 250;    /*注入频率*/
    HfiPara.IdAmpLim = 100;      /*Id限幅,防止饱和造成Ld减小*/
    HfiPara.IdMin = 100;         /*Id最小值*/
    HfiPara.IqAmpLim = 300;      /*Id限幅,防止饱和造成Ld减小*/
    HfiPara.SpdLim = 0;
    HfiPara.UdAmpLim = 180;      /*Ud限幅,防止饱和*/
    HfiPara.UqAmpLim = 180;      /*Uq限幅,防止饱和*/
    HfiPara.ZeroSpdCali = 0;   /*高频注入零速补偿*/
    HfiPara.IdObs = 0;        /*初始角度观测时给定D轴电流*/


    /*Hfi Inject Freq*/
    sensorless_hfi.InjectFreq = HfiPara.InjectUfrq;

    /*380V输入，以最大相电压312V标幺*/
 //   tmp = (float32)((float32)HfiPara.InjectUAmp / voltMaxPUbase);
    sensorless_hfi.InjectVpkRef = (float32)((float32)HfiPara.InjectUAmp / voltMaxPUbase);
    sensorless_hfi.InjectVpk    = sensorless_hfi.InjectVpkRef;

    /*--------------------Hfi Pid Parameter Init----------------------*/
    /*----------------------Hfi Iq---------------------*/
    hfi_pid_iq.Kp  = ((float32)Param_Cfg_Data.str.hfi_id_kp);
    hfi_pid_iq.Ki  = ((float32)Param_Cfg_Data.str.hfi_id_ki);
    hfi_pid_iq.Kd = (0.0);
    hfi_pid_iq.Kc = (0.2f);

    hfi_pid_iq.OutMax = ((outFreqMax) * PI2);
    hfi_pid_iq.OutMin = -hfi_pid_iq.OutMax;
    hfi_pid_iq.Ref = 0;
    Pid_Ctrl_Init(&hfi_pid_iq);

    /*----------------------Hfi Id---------------------*/
    hfi_pid_id.Kp = hfi_pid_iq.Kp;
    hfi_pid_id.Ki = hfi_pid_iq.Ki;
    hfi_pid_id.Kd = (0.0);
    hfi_pid_id.Kc = (0.2f);

    hfi_pid_id.OutMax  =  hfi_pid_iq.OutMax;
    hfi_pid_id.OutMin  =  hfi_pid_iq.OutMin;
    hfi_pid_id.Ref = 0;
    Pid_Ctrl_Init(&hfi_pid_id);

//    tmp  = (float32)(HfiPara.IdObs);
//    tmp  = (float32)(HfiPara.IdObs);
    sensorless_hfi.id_obs = (float32)(HfiPara.IdObs);

    /*零速补偿*/
    //HfiZeroSpdCali.we_avg = HfiPara.ZeroSpdCali;
}

/****************************************************************************************
  * @brief Hfi parameter Init
  *
  * @note:
  * @param
  * @retval
*****************************************************************************************/
void Sensorless_Hfi_Init(SENSORLESS_HFI_STRU * hfi_handle)
{
	float32 tmp;
	Uint16  u16InjectFreq;           //inject high frequency
	Uint16	fs;                     //sample frq
	// Uint16  fbw;                     //bandwidth
	float  theta_th;

	SensorlessHfiParaInit();

	hfi_handle->cnt = 0;              // cnt
	hfi_handle->Ud_limit = 0;
	hfi_handle->Uq_limit = 0;
	hfi_handle->CrossSatCompCoef = 0;

	u16InjectFreq  = hfi_handle->InjectFreq ;
	// fbw            = u16InjectFreq  >>  1;  //取中心频率的一半作为带阻滤波带宽

	fs = Pwm_freq;       //载波频率
	hfi_handle->fs = fs;
	hfi_handle->Ts = 1.0 / Pwm_freq;

	//dtheta = 2*pi*f*dt / 2pi ,range[-1,1]
	//hfi_handle->dtheta_hfi = ((hfi.Ts * (1.0)) * ((float)u16InjectFreq)); //角度积分
	tmp = (float32)((float32)u16InjectFreq / fs);
	hfi_handle->dtheta_hfi = (tmp);

	hfi_handle->InjectUd   = 0;           //inject voltage in d axis
	hfi_handle->InjectUq   = 0;           //inject voltage in q axis

	hfi_handle->cvgFlag     = FALSE;
	hfi_handle->theta_tmp   = 0;
	hfi_handle->theta_hfi   = 0;              // theta for inject high freq
	hfi_handle->theta       = (0);       // estimate electric theta
	hfi_handle->we          = 0;              // estimate we in rpm
	hfi_handle->InjectUalfa = 0;
	hfi_handle->InjectUbeta = 0;

	hfi_handle->comp_theta     = 0;
	hfi_handle->comp_theta_tmp = 0;
	hfi_handle->id_bpf         = 0;
	hfi_handle->iq_bpf         = 0;
	hfi_handle->id_lpf         = 0;
	hfi_handle->iq_lpf         = 0;

	hfi_handle->theta_offset = 0;            //补偿角

	hfi_handle->crosat_we = 0;
	hfi_handle->crosat_theta = 0;
	hfi_handle->crosat_theta_tmp = 0;

	//filter initial
	hfi_handle->fc_BPF  = u16InjectFreq;        // 400Hz  only inject frequency can pass ,pwm frq and  fundamental  frq can not
	hfi_handle->fbw_BPF = u16InjectFreq>>1;                  //bandwith 200Hz 300HZ~500HZ
//	hfi_handle->fbw_BPF = 50;                  //bandwith 200Hz 300HZ~500HZ
		
	
	hfi_handle->fc_BSF  = u16InjectFreq;        // 400Hz  inject frequency can not pass
	hfi_handle->fbw_BSF = u16InjectFreq>>1;                  //bandwith 200Hz 300HZ~500HZ
	
//	hfi_handle->fbw_BSF = 50;                  //bandwith 200Hz 300HZ~500HZ
	
	hfi_handle->fc_LPF  = u16InjectFreq * 1.0f;	//200hz  iq*-sin(wt) has 2nd harmonic need to filter

	hfi_handle->park.Alpha = 0;
	hfi_handle->park.Angle = 0;
	hfi_handle->park.Beta  = 0;
	hfi_handle->park.Ds    = 0;
	hfi_handle->park.Qs    = 0;
	hfi_handle->iq_bsf     = 0;
	hfi_handle->id_bsf     = 0;

	// DF init
	/*滤波器初始化*/
	DF2nd_init(&hfi_id_BPF			,TYPE_BPF, fs,hfi_handle->fc_BPF,hfi_handle->fbw_BPF);
	DF2nd_init(&hfi_iq_BPF			,TYPE_BPF, fs,hfi_handle->fc_BPF,hfi_handle->fbw_BPF);

	DF2nd_init(&id_BSF				,TYPE_BSF, fs,hfi_handle->fc_BSF,hfi_handle->fbw_BSF);
	DF2nd_init(&iq_BSF				,TYPE_BSF, fs,hfi_handle->fc_BSF,hfi_handle->fbw_BSF);

	DF2nd_init(&hfi_id_dtheta_LPF	,TYPE_LPF, fs,hfi_handle->fc_LPF,0);
	DF2nd_init(&hfi_iq_dtheta_LPF	,TYPE_LPF, fs,hfi_handle->fc_LPF,0);

	DF2nd_init(&hfi_we_LPF			,TYPE_LPF, fs,HFI_WE_CLPF_FC ,0);

	/*************CVG Init*********************************/
	//rsm_est.theta_est_th = ((1.0) / (360.0));// 标幺[0,360]
	//cvg init
	theta_th = ((1.0f) / (360.0f));// 标幺[0,360]
	CVG_Check_init(&cvg1,fs,80,2000,theta_th);
	hfi_handle->cvgFlag = FALSE;

	/*Pi Adjust*/
	hfi_handle->PiAdj.Iq0 = 0;
	hfi_handle->PiAdj.Iq1 = 0;

    /*!!fs < 20K*/
	tmp = (float32)(500.0 / FC_PER_UNIT);
	hfi_handle->PiAdj.fs = tmp;
	hfi_handle->PiAdj.Ax = 0;

    //交叉饱和补偿相关参数初始化位置移动
    cro_sat.Kp = hfi_pid_iq.Kp;
    cro_sat.Ki = hfi_pid_iq.Ki * sensorless_hfi.Ts;
    cro_sat.Kd = 0.0;
    cro_sat.Kc = 0.2f;
    cro_sat.OutMax = hfi_pid_iq.OutMax;
    cro_sat.OutMin = hfi_pid_iq.OutMin;
    cro_sat.Ref = 0;
    Pid_Ctrl_Init(&cro_sat);
			// phase update
	sensorless_hfi.dtheta_hfi = (float32)((float32)HfiPara.InjectUfrq / Pwm_freq);
	
}


/****************************************************************************************
  * @brief Hfi Inject
  *
  * @note:
  * @param
  * @retval
*****************************************************************************************/

Uint32  Cnt=0;
__RAM_FUNC void Hfi_Generate(void)
//void Hfi_Generate(void)
{
	float   f32tmp;
//	float   angle;
//	float   Sine,Cosine;
//	float   hfi_ud;

    HfiPara.InjectUAmp = Param_Cfg_Data.str.rms_fault_set_rsv12;    /*注入电压幅值*/
    HfiPara.InjectUfrq = Param_Cfg_Data.str.rms_fault_set_rsv13;    /*注入频率*/

    sensorless_hfi.InjectVpkRef = (float32)((float32)HfiPara.InjectUAmp / ((float32)Param_Cfg_Data.str.base_udc / 1.73205080757f));


	sensorless_hfi.InjectVpk = sensorless_hfi.InjectVpkRef;
	// Cnt++;
	// if(50000>Cnt)
	// {
	// 	sensorless_hfi.InjectUd = (float32)( 6 / ((float32)Param_Cfg_Data.str.base_udc / 1.73205080757f));
	// 	sensorless_hfi.InjectUq = 0;
	//   sensorless_hfi.theta = 0;
	// }else if(60000>Cnt){
	// 	sensorless_hfi.InjectUd = 0;
	// 	sensorless_hfi.InjectUq = 0;
	// 	sensorless_hfi.theta = 0;
	// 	cro_sat.Ui = 0;
	// 	cro_sat.Out =0;
	// 	sensorless_hfi.crosat_theta_tmp =0;
	// }else{
	//	Cnt=60001;
		sensorless_hfi.InjectUd = (sensorless_hfi.InjectVpk * _IQ20cosPU(sensorless_hfi.theta_hfi));
		sensorless_hfi.InjectUq = 0;
	// }

	f32tmp = sensorless_hfi.theta_hfi + sensorless_hfi.dtheta_hfi;   //高频注入角累加
	sensorless_hfi.theta_hfi = RadSignedPU(f32tmp);

#if 1
// 	/*高频注入*/
// 	/*Alfa Beta轴注入高频*/
// 	if((work_cmd_core.Mode_Cmd == cAgeingMode) || (work_cmd_core.Mode_Cmd == cVvvfOpenMode))
// 	{
// 	    angle = theta_calc.mTheta;
// 	}
// 	else
// 	{
// 	    angle = (sensorless_hfi.theta);                   //高频估算电角度
// 	    //angle = (hfi_smo_switch.theta_r);                   //高频估算电角度
// 	}
// 	//angle = (hfi_smo_switch1.theta_est);
// //	Sine   = _IQsinPU(sensorless_hfi.theta_hfi);
// //	Cosine = _IQcosPU(sensorless_hfi.theta_hfi);
// 	Sine   = _IQsinPU(angle);
// 	Cosine = _IQcosPU(angle);

	
// 	/*Inv Park*/
// 	hfi_ud =  (sensorless_hfi.InjectUd);
// 	//hfi_uq = 0
// 	sensorless_hfi.InjectUalfa = (hfi_ud * Cosine);
// 	sensorless_hfi.InjectUbeta = (hfi_ud * Sine);
#endif
}

/****************************************************************************************
  * @brief Hfi Inject
  *
  * @note:
  * @param
  * @retval
*****************************************************************************************/
float     iqmod=0;
float crosat_temp12=0;
__RAM_FUNC void Hfi_ThetaCalc(Uint16 comp_en,Uint16 cvg_flg)
//void Hfi_ThetaCalc(Uint16 comp_en,Uint16 cvg_flg)
{
	float     iq_diff=0;
	float    temp = 0;
//	float    temp1 = 0;
	float     iq_diff_bpf=0;

//	float     iq_dtheta=0;
//	float     iq_lpf=0;
	float     we_est=0;
//	float     idq_bpf_crosat=0;

	//float crosat_temp=0,crosat_temp1=0,crosat_lpf=0;
	float crosat_lpf=0;
	float crosat_out=0;

//	hfi.park.Angle = (sensorless_hfi.theta);
//	hfi.park.calc(&sensorless_hfi.park);

#if 1
    float id_diff,id_diff_bpf,idmod,id_dtheta,id_lpf;

    if(cvg_flg)    //hfi_theta is ok
    {
        /*Id Est*/
        id_diff     =  (sensorless_hfi.park.Ds - sensorless_hfi.id_bsf);  //求得差值  实际值-带阻值 得到高频电流值
//        id_diff_bpf = DF2nd_calc(&hfi_id_BPF,id_diff);      //BPF
        id_diff_bpf = id_diff;
        sensorless_hfi.id_bpf  =  id_diff_bpf;

        //idmod       =  -_IQ20cosPU(hfi.theta_hfi + hfi.comp_theta);   //-cos(wt+comp_theta)
        idmod       =  -_IQ20cosPU(RadSignedPU(sensorless_hfi.theta_hfi + sensorless_hfi.comp_theta));   //-cos(wt+comp_theta)

        id_dtheta   =  (idmod * id_diff_bpf);
        id_lpf      =  DF2nd_calc(&hfi_id_dtheta_LPF,id_dtheta);// LPF
        sensorless_hfi.id_lpf  =  id_lpf;

        //tmp_hfi_id = (long)(id_lpf);          //放大2^9
        //tmp_hfi_id = _IQsat(tmp_hfi_id ,(1),(-1));

        hfi_pid_id.Fdb = (id_lpf);
        hfi_pid_id.Ref = 0;
        PID_MACRO(hfi_pid_id);
        we_est = (hfi_pid_id.Out);

#if 0
        if(hfi_pid_id.OutMax != 0)
        {
            hfi_we_d = DF2nd_calc(&hfi_we_d_LPF,(we_est / (hfi_pid_id.OutMax)));    //对w标幺 至[-1,1]
        }
        else
        {
            hfi_we_d = 0;
        }
#endif

        sensorless_hfi.comp_theta_tmp += ((we_est * sensorless_hfi.Ts));   //对w积分
        sensorless_hfi.comp_theta_tmp =  RadSigned2PI(sensorless_hfi.comp_theta_tmp);
        //sensorless_hfi.comp_theta = RadSignedPU(_IQ20frac((sensorless_hfi.comp_theta_tmp / PI2)));  //标幺至[0,1]对应[0,2pi]
		temp  =(sensorless_hfi.comp_theta_tmp / PI2) - (int)(sensorless_hfi.comp_theta_tmp / PI2);
		sensorless_hfi.comp_theta = RadSignedPU(temp);  //标幺至[0,1]对应[0,2pi]
    }
    else
    {
        sensorless_hfi.comp_theta = 0;
        sensorless_hfi.comp_theta_tmp = 0;
    }
#endif


#if 1
    /*Iq Est*/
//    iq_diff     =  (sensorless_hfi.park.Qs - sensorless_hfi.iq_bsf);  //求得差值
		iq_diff = sensorless_hfi.park.Qs;
    iq_diff_bpf =  DF2nd_calc(&hfi_iq_BPF,iq_diff);      //BPF
//    iq_diff_bpf = iq_diff;
    sensorless_hfi.iq_bpf  = iq_diff_bpf;

	if(comp_en)//执行
	{
		//iqmod   =  _IQ20sinPU(hfi.theta_hfi + hfi.comp_theta);    //sin(wt + comp)
	    iqmod   =  _IQ20sinPU(RadSignedPU(sensorless_hfi.theta_hfi + sensorless_hfi.comp_theta));    //sin(wt + comp)
	}
	else
	{
		iqmod   =  _IQ20sinPU(sensorless_hfi.theta_hfi);   //sin(wt)
	}
/////////////////////////////////////////////////////////////////////
// #if 0
	
// 	iq_dtheta   =  (iqmod * iq_diff_bpf);
// 	iq_lpf      =  DF2nd_calc(&hfi_iq_dtheta_LPF,iq_dtheta);// LPF
// //	iq_lpf      =  DF1st_LPF_calc(&hfi_mod_iq_lpf,iq_dtheta);
// //	hfi.iq_lpf  =  iq_lpf;
// 		sensorless_hfi.iq_lpf  =  iq_lpf;

// 	//tmp_hfi_iq = (long)(iq_lpf);          //放大2^9
// 	//tmp_hfi_iq = _IQsat(tmp_hfi_iq ,(1),(-1));

// 	hfi_pid_iq.Fdb = (long)(iq_lpf);
// 	hfi_pid_iq.Ref = 0;
// 	//PID_Q20_MACRO(hfi.pid_iq);
// 	PID_MACRO(hfi_pid_iq);

// 	we_est = (hfi_pid_iq.Out);
// ///************************************
// // * **************************
// 	if(hfi_pid_iq.OutMax != 0)
// 	{
// 		sensorless_hfi.we = DF2nd_calc(&hfi_we_LPF,(we_est / (hfi_pid_iq.OutMax)));    //对w标幺 至[-1,1]
// 	}
// 	else
// 	{
// 		sensorless_hfi.we = 0;
// 	}
// //***********************************/
// 	/*****
// 	 * 调试时发现，在速度低或速度变化缓慢时，使用上面的二阶LPF后
// 	 * 再经过标幺计算，速度会出现直线现象，不能直接表现出速度真实
// 	 * 情况，影响速度的环反馈输入
// 	 */
// //    if(hfi.pid_iq.OutMax != 0)
// //    {
// //        hfi.we = ((hfi.pid_iq.Out) / (hfi.pid_iq.OutMax));    //对w标幺 至[-1,1]
// //        hfi.we = DF1st_LPF_calc(&hfi_spd_lpf,hfi.we);
// //    }
// //    else
// //    {
// //        hfi.we = 0;
// //    }

// 	sensorless_hfi.theta_tmp += ((we_est*sensorless_hfi.Ts));   //对w积分
// 	sensorless_hfi.theta_tmp = RadSigned2PI(sensorless_hfi.theta_tmp);
// 	sensorless_hfi.theta = RadSignedPU((sensorless_hfi.theta_tmp) - (Uint16)(sensorless_hfi.theta_tmp));  //标幺至[0,1]对应[0,2pi]
// #else


//	    crosat_temp = cross_sat_comp_coef(pid_iq.Ref);
//	    crosat_temp1 = (hfi.park.Ds * crosat_temp) + hfi.park.Qs;       //将iqh代替为(Ldq/Lqq*id + iq)
//	    crosat_temp1 = (sensorless_hfi.id_bpf * crosat_temp) + sensorless_hfi.iq_bpf;
//	    idq_bpf_crosat = DF2nd_calc(&hfi_iq_BPF,crosat_temp1);
//	    crosat_temp12 = (iqmod * idq_bpf_crosat);                       //调制
	    crosat_temp12 = (iqmod * sensorless_hfi.iq_bpf);

	    crosat_lpf = DF2nd_calc(&hfi_iq_dtheta_LPF,crosat_temp12);
	 //   cro_sat.Fdb = -crosat_lpf;
	    cro_sat.Fdb = -crosat_lpf;

			PID_MACRO(cro_sat);
/*
		cro_sat.Err = cro_sat.Ref-cro_sat.Fdb;
    cro_sat.Up = cro_sat.Kp * cro_sat.Err ;
    cro_sat.Ui= cro_sat.Ui+ sensorless_hfi.Ts*cro_sat.Ki * cro_sat.Up ;
    if(cro_sat.Ui > cro_sat.OutMax)
    {
        cro_sat.Ui = cro_sat.OutMax;
    }else if(cro_sat.Ui < cro_sat.OutMin)
    {
        cro_sat.Ui = cro_sat.OutMin;
    }else{
        cro_sat.Ui =  cro_sat.Ui;
    }
    cro_sat.Out = cro_sat.Up+cro_sat.Ui;
    if(cro_sat.Out > cro_sat.OutMax)
    {
       cro_sat.Out = cro_sat.OutMax;
    }else if(cro_sat.Out < cro_sat.OutMin)
    {
       cro_sat.Out = cro_sat.OutMin;
    }else{
       cro_sat.Out =  cro_sat.Out;
    }

*/
	    crosat_out = cro_sat.Out;

	    if(cro_sat.OutMax != 0)
	    {
	//      hfi.we = ((hfi.pid_iq.Out) / (hfi.pid_iq.OutMax));    //对w标幺 至[-1,1]
//	        sensorless_hfi.crosat_we = (crosat_out / cro_sat.OutMax) ;    //对w标幺 至[-1,1]
			sensorless_hfi.crosat_we = (crosat_out) ;    //对w标幺 至[-1,1]
	        sensorless_hfi.crosat_we = DF2nd_calc(&hfi_we_LPF,sensorless_hfi.crosat_we);    //对w标幺 至[-1,1]
	    }
	    else 
	    {
	        sensorless_hfi.crosat_we = 0;
	    }

	    sensorless_hfi.crosat_theta_tmp += (crosat_out * sensorless_hfi.Ts);   //对w积分
	    sensorless_hfi.crosat_theta_tmp = RadSigned2PI(sensorless_hfi.crosat_theta_tmp);
	   // sensorless_hfi.crosat_theta = RadSignedPU(_IQ20frac((sensorless_hfi.crosat_theta_tmp / PI2)));  //标幺至[0,1]对应[0,2pi]
	    sensorless_hfi.crosat_theta = sensorless_hfi.crosat_theta_tmp  * 0.1591549f;//1/2PI = 0.1591549f
	//	 sensorless_hfi.crosat_theta = RadSignedPU(temp1);  //标幺至[0,1]对应[0,2pi]

//			if(Cnt>60000)
//			{
			
			sensorless_hfi.theta = sensorless_hfi.crosat_theta;
				// sensorless_hfi.theta = sensorless_hfi.crosat_theta + 0.75f;
				// if (sensorless_hfi.theta > 1)
                // {
                //     sensorless_hfi.theta -= 1;
                // }
                // else if(sensorless_hfi.theta < 0)
                // {
                //     sensorless_hfi.theta += 1;
                // }
//			}

	  //   sensorless_hfi.crosat_we = (crosat_out / cro_sat.OutMax) ;    //对w标幺 至[-1,1]
		//	sensorless_hfi.we = crosat_out;
	    sensorless_hfi.we = (sensorless_hfi.crosat_we / cro_sat.OutMax) ;    //对w标幺 至[-1,1]
// #endif
///////////////////////////////////////////
#endif


}

void HfiPiAdjust(HFI_PI_ADJUST_STRUCT *v)
{
    //v->Ax  = _IQmpy(_IQabs(v->Iq1 - v->Iq0),v->fs);
    v->Ax  = ABS(v->Iq1 - v->Iq0);
    v->Iq0 = v->Iq1;
}


float cross_sat_comp_coef(float iqr)
{
    float Ldq_div_Lqq;
    float temp,temp1,temp2;

    float Ldqdiv;
    /****  In/I_PUmax * sqrt(2)/0.2
     *     2.4/10*sqrt(2)/0.2=1.6968     ****/
    Ldqdiv = (1.6968f);

    //temp = 2/pi = 0.63661977
    temp = (0.63661977f);

    temp1 = atan2(iqr,Ldqdiv);

    temp2 = (temp * temp1);

    Ldq_div_Lqq = -(temp2 * K_CROSS_SAT);

    return(Ldq_div_Lqq);
}

#endif


Uint16 HFI_Signcnt_u16 = 0;
Uint16 HFI_SignFrq_u16 = 0;
int16 HFI_Signflg_I16 = 0;
void HFI_Injection(void)
{
	
		HfiPara.InjectUAmp = Param_Cfg_Data.str.rms_fault_set_rsv12;    /*注入电压幅值*/
    HfiPara.InjectUfrq = Param_Cfg_Data.str.rms_fault_set_rsv13;    /*注入频率*/

    sensorless_hfi.InjectVpkRef = (float32)((float32)HfiPara.InjectUAmp / ((float32)Param_Cfg_Data.str.base_udc / 1.73205080757f));

		HFI_Signcnt_u16++;
	if(HFI_SignFrq_u16+1 > HFI_Signcnt_u16)
	{
		HFI_Signflg_I16 = -1;
	}
	else if(2*HFI_SignFrq_u16+1 > HFI_Signcnt_u16)
	{
		HFI_Signflg_I16=1;
	}
	else
	{
		HFI_Signcnt_u16 = 0;
	}
	
	sensorless_hfi.InjectUd = (sensorless_hfi.InjectVpk * HFI_Signflg_I16);
	sensorless_hfi.InjectUq = 0;
	
}



//===========================================================================
// End of file.
//===========================================================================


