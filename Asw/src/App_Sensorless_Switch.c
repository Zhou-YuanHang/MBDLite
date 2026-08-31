#ifndef  APP_SENSORLESS_SWITCH_C
#define  APP_SENSORLESS_SWITCH_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================
float GetDeltaTheta(float smo,float hfi);
//float ThetaCompObs(float smo,float hfi,float w_hfi);


/************************************************************/
/*
 * 对hfi和滑模估算角度误差做处理
 * hfi超前smo
 * hfi 0.1   smo  0.9
 * theta_err=-0.8  加1= 0.2   实际加权后角度估算值=hfi-WH*theta_err=RadSignedPU_Q20(0.1-0.2WH)
 * hfi滞后smo
 * hfi 0.9   smo  0.1
 * theta_err=0.8  减1= -0.2   实际加权后角度估算值=hfi-WH*theta_err=RadSignedPU_Q20(0.9+0.2WH)
 */

void  CompObsInit(COMP_OBSERVER_STRUCT *v)
{
    v->w_hfi        = 0;
    v->w_smo        = 0;
    v->theta_hfi    = 0;
    v->theta_smo    = 0;
    v->theta_r      = 0;       //复合观测器输出 theta
    v->delta_theta  = 0;

    v->Ts           = 1.0/Pwm_freq;

	v->cnt          = 0;
	v->cnt2         = 0;
	v->cnt3         = 0;
	v->cnt4         = 0;
	v->err_cnt      = 0;

	v->start_wait_cnt = 0;
	v->start_flg = 0;

	v->weight_flg   = 0;
	v->weight_alpha = (0);           //初始权重
	v->state        = EST_HFI_RUN;   //初始状态

	v->hfi_flg     = 1; //打开Hfi
	v->smo_flg     = 0; //close smo

	v->smo_valid_flg     = 0;
	v->smo_valid_cnt     = 0;

	v->switchTime = 0;

	v->w_l = 0;
	v->w_h = 0;
	v->w_r = 0;
	v->w_r_old = 0;

	v->delta_th2 = (0.0027);
}

///*高频滑模切换初始化*/
void Sensorless_Switch_Init()
{
    hfi_smo_switch.w0 = (300.0 / Param_Cfg_Data.str.max_speed);
    hfi_smo_switch.w1 = (600.0 / Param_Cfg_Data.str.max_speed);
    hfi_smo_switch.w_hfi_off = (700.0 / Param_Cfg_Data.str.max_speed);     //Hfi关闭点
    hfi_smo_switch.w_hfi_on = (650.0 / Param_Cfg_Data.str.max_speed);     //Hfi打开点
    hfi_smo_switch.hfiReOpenDelay = 200;
    hfi_smo_switch.w2 = (50.0 / Param_Cfg_Data.str.max_speed);
    hfi_smo_switch.mode = HFI_ONLY;

    hfi_smo_switch.start_w_range = (5.0 / Param_Cfg_Data.str.max_speed);

    CompObsInit(&hfi_smo_switch);
}


SwRetVal CompObsCalc(COMP_OBSERVER_STRUCT *v)
{
	Uint16 sign_w = 0;
	SwRetVal retVal = S_REMAIN;
	float wr_abs = 0;

	float deltaTheta;
	float deltaTheta_abs;
	float deltaWe;

	switch(v->state)
	{

	case EST_HFI_RUN:{
	    v->w_r_old = v->w_r;
	    v->w_r     = v->w_hfi;
	    v->theta_r = v->theta_hfi;
	    wr_abs     = ABS(v->w_r);

	    if(v->start_flg == 0)
	    {
	        deltaWe = ABS(v->w_r - v->w_r_old);
            if(deltaWe <= v->start_w_range)
            {
                v->start_wait_cnt ++;
                if(v->start_wait_cnt > 10000)
                {
                    v->start_flg = 1;
                }
            }
            else
            {
                v->start_wait_cnt = 0;
            }
	    }

	    if(v->mode != HFI_ONLY)
	    {
	        //if(wr_abs > v->w2)
	        if((v->w_r > v->w2) && (v->start_flg == 1))
	        {
	            v->cnt ++;
	            if(v->cnt > HFI2SMO_CNT)
	            {

	                v->cnt     = 0;
	                v->cnt2    = 0;
	                v->err_cnt = 0;
	                v->smo_flg = 1;    //open smo
	                retVal  = S_NEXT;
	            }
	        }
	        else
	        {
	            v->cnt  = 0;
	        }
	    }

	}break;

	case EST_HFI_PLUS_SMO:{
	    //smo - hfi
	    deltaTheta = GetDeltaTheta(v->theta_smo,v->theta_hfi);
	    v->delta_theta = deltaTheta;

	    if(v->smo_valid_flg == 0)
	    {
	        deltaTheta_abs = ABS(deltaTheta);
            if(deltaTheta_abs <= (0.08f))
            {
                v->smo_valid_cnt ++;
                if(v->smo_valid_cnt > 480)
                {
                    v->smo_valid_flg = 1;
                }
            }
            else
            {
                v->smo_valid_cnt = 0;
            }
	    }

	    if(v->mode != HFI_ONLY)
	    {
#if 1
	        wr_abs = ABS(v->w_r);
#else
	        wr_abs = ABS(v->w_lpf);
#endif

	        v->weight_alpha = ((wr_abs - v->w0) / (v->w1 - v->w0)); //计算权重
	        // v->weight_alpha = _IQsat(v->weight_alpha,1,0);         //限幅
			UP16LIMIT(v->weight_alpha,1,0);
	        v->theta_r = (deltaTheta * v->weight_alpha) + v->theta_hfi;
	        v->theta_r = RadSignedPU(v->theta_r);

	        deltaWe =  v->w_smo - v->w_hfi;
	        v->w_r  = (deltaWe * v->weight_alpha) + v->w_hfi;

	        if(wr_abs > v->w_hfi_off)
	        {
	            v->cnt ++;
	            if(v->cnt > HFI2SMO_CNT)    // debounce
	            {
	                v->cnt     = 0;
	                v->cnt2    = 0;
	                v->err_cnt = 0;
	                v->hfi_flg = 0;         //clear hfi
	                retVal  = S_NEXT;
	            }
	        }
	        else
	        {
	            v->cnt  = 0;
	        }
	    }
	    else
	    {
	        v->w_r     = v->w_hfi;
	        v->theta_r = v->theta_hfi;
	    }

	    /*return to hfi only*/
	    if(wr_abs < v->w2)
	    {
	        v->cnt2 ++;
	        if(v->cnt2 > HFI2SMO_CNT)
	        {

	            v->cnt   = 0;
	            v->cnt2  = 0;
	            v->err_cnt = 0;
	            v->smo_flg = 0;    //close smo
	            retVal  = S_RETURN;
	        }
	    }
	    else
	    {
	        v->cnt2  = 0;
	    }

	}break;

	case EST_SMO_RUN_HFI_OFF:{   //smo only
		v->theta_r = v->theta_smo;
		v->w_r = v->w_smo;

#if 1
            wr_abs = ABS(v->w_r);
#else
            wr_abs = ABS(v->w_lpf);
#endif

		//sign_w = v->w_r > 0? 1:0;
		if(v->mode == HFI_PLUS_SMO_CYCLIC)
		{
#if 0
		    if(wr_abs < v->w_hfi_on)
		    {
		        retVal = S_NEXT;
		    }
#endif
		    if(wr_abs < v->w_hfi_on)
		    {
		        v->cnt ++;
		        if(v->cnt > SMO2HFI_CNT)    // debounce
		        {
		            v->cnt  = 0;
		            v->err_cnt = 0;
		            retVal  = S_NEXT;
		        }
		    }
		    else
		    {
		        v->cnt = 0;
		    }
		}

#if SMO_LOW_SPD_ERR_CHECK
		/*Err Statues*/
		if(wr_abs < v->w0)  //SMO Min Spd
		{
		    v->err_cnt ++;
		    if(v->err_cnt > SWITCH_ERR_CNT)
		    {
		        v->err_cnt  = 0;
		        retVal = S_ERROR;   //故障
		    }
		}
		else
		{
		    v->err_cnt  = 0;
		}
#endif
	}break;

	case EST_SMO_RUN_HFI_ON:{   //HFI On again
        v->theta_r = v->theta_smo;
        v->w_r = v->w_smo;
#if 1
            wr_abs = ABS(v->w_r);
#else
            wr_abs = ABS(v->w_lpf);
#endif

        sign_w = v->w_r > 0? 1:0;

#if 1
        if(sign_w)  //正向
        {
            if(v->theta_r < (0.0056f))
            {
                v->hfi_flg = 1;    //重新注入高频
                v->cnt     = 0;
                v->err_cnt = 0;
                retVal = S_NEXT;
            }
        }
        else       //反向
        {
            if(v->theta_r > (0.994f))
            {
                v->hfi_flg = 1;    //重新注入高频
                v->cnt     = 0;
                v->err_cnt = 0;
                retVal = S_NEXT;
            }
        }
#endif

#if SMO_LOW_SPD_ERR_CHECK
        /*Err Statues*/
        if(wr_abs < v->w0)  //SMO Min Spd
        {
            v->err_cnt ++;
            if(v->err_cnt > SWITCH_ERR_CNT)
            {
                v->err_cnt  = 0;
                retVal = S_ERROR;   //故障
            }
        }
        else
        {
            v->err_cnt  = 0;
        }
#endif

	}break;

	case EST_SMO_RUN_HFI_EST :{  //重新注入高频,等待高频角度收敛
		v->theta_r = v->theta_smo;
		v->w_r = v->w_smo;
#if 1
            wr_abs = ABS(v->w_r);
#else
            wr_abs = ABS(v->w_lpf);
#endif

		if(v->cnt > v->hfiReOpenDelay)  //注入后延时
		{
		    v->cnt     = 0;
		    v->err_cnt = 0;
		    retVal  = S_NEXT;   //进入加权区
		}
		else
		{
		    if(wr_abs < v->w0)  //SMO Min Spd
		    {
		        v->cnt     = 0;
		        v->err_cnt = 0;
		        retVal  = S_NEXT;   //进入加权区
		    }

		    v->cnt++;
		}

		/*判断速度*/
		if(wr_abs > v->w_hfi_off)   //进入纯滑模
		{
		    v->hfi_flg = 0;         //关闭高频注入
		    v->cnt     = 0;
		    v->err_cnt = 0;
		    retVal = S_RETURN;
		}
	}break;

	default:break;

	}
	return retVal;
}


float GetDeltaTheta(float smo,float hfi)
{
	float delta,delta_theta;

#if 1
	delta = smo - hfi;
	if(delta > (0.5f))
	    delta_theta = delta - (1);
	else if(delta < (-0.5f))
		delta_theta = delta + (1);
	else
		delta_theta = delta;
#endif

	//return (ABS(delta_theta));
	return (delta_theta);
}

void Sensorless_Switch_Deal(Uint16 sw)
{
    Uint16 state;
    state = (Uint16)hfi_smo_switch.state;
    switch(state)
    {
    case EST_HFI_RUN:
        if(sw == S_NEXT)                             //1：下一步
            hfi_smo_switch.state = EST_HFI_PLUS_SMO;
        else if((sw == S_RETURN) || (sw == S_ERROR))         //2：上一步，3：错误
            System_Fault.bit.Position_Fault = 1;
        else                                    //0：保持
        {;;}
        break;

    case EST_HFI_PLUS_SMO:
        if(sw == S_NEXT)
            hfi_smo_switch.state = EST_SMO_RUN_HFI_OFF;
        else if(sw == S_RETURN)
            hfi_smo_switch.state = EST_HFI_RUN;
        else if(sw == S_ERROR)
            System_Fault.bit.Position_Fault = 1;
        else
        {;;}
        break;

    case EST_SMO_RUN_HFI_OFF:                                         //EST_SMO_RUN_HFI_OFF
        if(sw == S_NEXT)
            hfi_smo_switch.state = EST_SMO_RUN_HFI_ON;   //next,HFI已经关闭，再下一步就error
        else if(sw == S_RETURN)                            //return??  已经关闭，应该不能上一步直接开启？？
            hfi_smo_switch.state = EST_SMO_RUN_HFI_ON;
        else if(sw == S_ERROR)
            System_Fault.bit.Position_Fault = 1;
        else
        {;;}
        break;

    case EST_SMO_RUN_HFI_ON:                                         //EST_SMO_RUN_HFI_ON,
        if(sw == S_NEXT)
            hfi_smo_switch.state = EST_SMO_RUN_HFI_EST;    //next,EST_SMO_RUN_HFI_EST
        else if(sw == S_RETURN)
            hfi_smo_switch.state = EST_SMO_RUN_HFI_OFF;       //return,EST_SMO_RUN_HFI_OFF
        else if(sw == S_ERROR)
            System_Fault.bit.Position_Fault = 1;
        else
        {;;}
        break;

    case EST_SMO_RUN_HFI_EST:                                         //EST_SMO_RUN_HFI_EST
        if(sw == S_NEXT)
            hfi_smo_switch.state = EST_HFI_PLUS_SMO;       //next,EST_HFI_PLUS_SMO
        else if(sw == S_RETURN)
            hfi_smo_switch.state = EST_SMO_RUN_HFI_OFF;     //return,EST_SMO_RUN_HFI_ON
        else if(sw == S_ERROR)
            System_Fault.bit.Position_Fault = 1;
        else
        {;;}
        break;

    default:
        break;

    }
}

///*高频滑模切换计算*/
void Sensorless_Switch_Calc()
{
    Uint16 test11;

    hfi_smo_switch.w_smo = sensorless_smo.we2;
    hfi_smo_switch.w_hfi = sensorless_hfi.we;

    hfi_smo_switch.theta_smo = sensorless_smo.theta_estPU;
    hfi_smo_switch.theta_hfi = sensorless_hfi.theta;

    test11 = (Uint16)CompObsCalc(&hfi_smo_switch);

    Sensorless_Switch_Deal(test11);
}

#if 0
float ThetaCompObs(float smo,float hfi,float w_hfi)
{
	float delta;
	float theta;

#if 0
	delta = smo - hfi;

	if(delta > (0.5))
		//theta = ((hfi+_IQ20(1)) * w_hfi) + (smo * ((1)-w_hfi));
		theta = (((1)-delta) * w_hfi)+smo;
	else if(delta < (-0.5))
		//theta = (hfi * w_hfi) + ((smo+(1)) * ((1)-w_hfi));
		theta = ((-(1)-delta) * w_hfi)+smo+(1);
	else
		//theta = (hfi * w_hfi) + (smo * ((1)-w_hfi));
		theta = ((-delta) * w_hfi)+smo;
#endif

	/*delta = hfi - smo;
	if(delta < (-0.5))
	{

	}*/



	return (theta);

}
#endif

#endif
//===========================================================================
// End of file.
//===========================================================================


