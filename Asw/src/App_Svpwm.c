#ifndef	APP_SVPWM_C
#define	APP_SVPWM_C

// 头文件
//============================================
#include "main.h"
//#define CTROUL_LEVEL_SVPWM_TWO      2
//#define CTROUL_LEVEL_SVPWM_THREE      3
//#define CTROUL_LEVEL      CTROUL_LEVEL_SVPWM_THREE

// 代码关联定义
//============================================

// 内部函数定义
//============================================
inline	void Svpwm_Gener_Calc(SVPWMGEN * svpwm_h);
inline	void Sdpwm1_Gener_Calc(SVPWMGEN * svpwm_h);
inline	void Sdpwm2_Gener_Calc(SVPWMGEN * svpwm_h);

/*********************************************************************
 * 功能描述：PWM生成数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Svpwm_Gener_Init(SVPWMGEN * svpwm_h)
{
	svpwm_h->Ualpha = 0;
	svpwm_h->Ubeta  = 0;
	svpwm_h->Ta	    = 0;
	svpwm_h->Tb     = 0;
	svpwm_h->Tc     = 0;
	svpwm_h->dead_time = (DBFED_INIT_STATE1 * 0.5f / Pwm_Period_reg);
	svpwm_h->DPWMFlag = FALSE;
	svpwm_h->DPWMEN = FALSE;
	svpwm_h->DPWMChgSpd = (Param_Cfg_Data.str.base_speed);
	svpwm_h->TMin =  (1.0f * PWM_PERIOD_L / pwmprdchg.PwmPrdReg); //最小脉冲限制
	
}


	uint16_t CmapA_1=0;
	uint16_t CmapB_1=0;
	uint16_t CmapC_1=0;
//	uint16_t CmapA_3=0;
//	uint16_t CmapB_3=0;
//	uint16_t CmapC_3=0;

__RAM_FUNC void SvpwmCtrl(SVPWMGEN *svpwm_t, PWMPRDCHG_T *pwmprdchg_t)
{

		CmapA_1= (uint16_t)((svpwm_t->Ta) * pwmprdchg_t->PwmPrdReg);
		CmapB_1= (uint16_t)((svpwm_t->Tb) * pwmprdchg_t->PwmPrdReg);
		CmapC_1= (uint16_t)((svpwm_t->Tc) * pwmprdchg_t->PwmPrdReg);
		
		UP16LIMIT(CmapA_1,(pwmprdchg_t->PwmPrdRegH),PWM_PERIOD_L);
		UP16LIMIT(CmapB_1,(pwmprdchg_t->PwmPrdRegH),PWM_PERIOD_L);
		UP16LIMIT(CmapC_1,(pwmprdchg_t->PwmPrdRegH),PWM_PERIOD_L);


		Tmr4_1_PWMOutputPhaseUVW(CmapC_1,CmapB_1,CmapA_1);
}


/*********************************************************************
 * 功能描述：SVPWM计算
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
__RAM_FUNC void Svpwm_Calc(void)
//void Svpwm_Calc(void)
{
    if(work_cmd_core.Mode_Cmd == cVvvfOpenMode)
    {
        svpwm.Ualpha = (ipark.Alpha * SQRT3);
        svpwm.Ubeta  = (ipark.Beta * SQRT3);
    }
    else
    {
//        if(Param_Cfg_Data.str.sensor_speed == 0)
//        {
          //  svpwm.Ualpha = ipark.Alpha + sensorless_hfi.InjectUalfa;
          //  svpwm.Ubeta  = ipark.Beta + sensorless_hfi.InjectUbeta;
 //       }
 //       else
 //       {
            svpwm.Ualpha = ipark.Alpha;
            svpwm.Ubeta  = ipark.Beta;
  //      }
    }
	//占空比计算
	/****************************************************
	*调制方式判断
	*****************************************************/
	if(TRUE == svpwm.DPWMEN)
	{
		if((speed_calc.Speed_20ms_ABS >= svpwm.DPWMChgSpd) && (svpwm.DPWMFlag == FALSE))
		{
			svpwm.DPWMFlag = TRUE;
		}
		else if((speed_calc.Speed_20ms_ABS <= (svpwm.DPWMChgSpd - (200))) && (svpwm.DPWMFlag == TRUE))
		{
			svpwm.DPWMFlag = FALSE;
		}
	}
	else
	{
		svpwm.DPWMFlag = FALSE;
	}

	 //占空比计算
	if(FALSE == svpwm.DPWMFlag)
	{
		Svpwm_Gener_Calc(&svpwm);

		/****************************************************
		*PWM发波  变开关频率
		*****************************************************/
		SvpwmCtrl(&svpwm,&pwmprdchg);
		
	}
	else if(TRUE == svpwm.DPWMFlag )
	{
		svpwm.TMin = (1.0 * PWM_PERIOD_L / pwmprdchg.PwmPrdReg);

		Sdpwm2_Gener_Calc(&svpwm);
		SvpwmCtrl(&svpwm,&pwmprdchg);

	}
}


/*********************************************************************
 * 功能描述：7段式SVPWM计算
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
__RAM_FUNC  void Svpwm_Gener_Calc(SVPWMGEN * svpwm_h)
//void Svpwm_Gener_Calc(SVPWMGEN * svpwm_h)
{
	float  Va=0,Vb=0,Vc=0,t1=0,t2=0;

	Uint32 Sector = 0;

// Inverse clarke transformation

	Va = svpwm_h->Ubeta;
    Vb = ((-0.5f) * svpwm_h->Ubeta) + ((0.8660254f) * svpwm_h->Ualpha);  // 0.8660254 = sqrt(3)/2
    Vc = ((-0.5f) * svpwm_h->Ubeta) - ((0.8660254f) * svpwm_h->Ualpha);  // 0.8660254 = sqrt(3)/2

// 60 degree Sector determination
    if (Va > 0)
	{
		Sector = 1;
    } 
	if (Vb > 0)
	{
		Sector = Sector + 2;
	}
    if (Vc > 0)
    {   
		Sector = Sector + 4;
	}       
// X,Y,Z (Va,Vb,Vc) calculations
	Va = svpwm_h->Ubeta;                                        // X = Va
    Vb = ((0.5f) * svpwm_h->Ubeta) + ((0.8660254f) * svpwm_h->Ualpha);   // Y = Vb
    Vc = ((0.5f) * svpwm_h->Ubeta) - ((0.8660254f) * svpwm_h->Ualpha);   // Z = Vc
     
    if (Sector == 0)  // Sector 0: this is special case for (Ualpha,Ubeta) = (0,0)
    {
    	svpwm_h->Ta = (0.5);
    	svpwm_h->Tb = (0.5);
    	svpwm_h->Tc = (0.5);
    }
	else if (Sector==1)  // Sector 1: t1=Z and t2=Y (abc ---> Tb,Ta,Tc)
    {
		t1 = Vc;
		t2 = Vb;
		if(t1 < 0)
		{		
			t1 = PWM_NZTIME ;
		}
		if(t2 < 0)
		{
			t2 = PWM_NZTIME ;
		}

		if((t1 + t2) > 1)
		{	
			if((t1 > 1) && (t1 > t2))
			{
				t1 = 1;
				t2 = 0;
			}
			else if((t2 > 1) && (t2 > t1))
			{
				t1 = 0;
				t2 = 1;
			}
			else
			{
				t1 = (t1/(t1 + t2)) ;
				t2 = 1 - t1; 
			}
		}
	
		svpwm_h->Tb = 0.5f * (1 - t1 - t2);        // tbon = (1-t1-t2)/2 该区间保持有效矢量不变的相
		svpwm_h->Ta = svpwm_h->Tb + t1;              // taon = tbon+t1
		svpwm_h->Tc = svpwm_h->Ta + t2;              // tcon = taon+t2
	}
    else if (Sector == 2)  // Sector 2: t1=Y and t2=-X (abc ---> Ta,Tc,Tb)
    {
		t1 = Vb;
		t2 = -Va;
		if(t1 < 0)
	    {		
			t1 = PWM_NZTIME ;
	    }
	    if(t2 < 0)
	    {
			t2 = PWM_NZTIME ;
	    }

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

	   svpwm_h->Ta = 0.5f * (1 - t1 - t2);          // taon = (1-t1-t2)/2
	   svpwm_h->Tc = svpwm_h->Ta + t1;                // tcon = taon+t1
	   svpwm_h->Tb = svpwm_h->Tc + t2;                // tbon = tcon+t2
    }      
    else if (Sector == 3)  // Sector 3: t1=-Z and t2=X (abc ---> Ta,Tb,Tc)
    {
        t1 = -Vc;
        t2 = Va;
		if(t1 < 0)
	    {		
			t1 = PWM_NZTIME ;
	    }
	    if(t2 < 0)
	    {
			t2 = PWM_NZTIME ;
	    }

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

        svpwm_h->Ta = 0.5f * (1 - t1 - t2);      // taon = (1-t1-t2)/2
        svpwm_h->Tb = svpwm_h->Ta + t1;            // tbon = taon+t1
        svpwm_h->Tc = svpwm_h->Tb + t2;            // tcon = tbon+t2
	}   
    else if (Sector == 4)  // Sector 4: t1=-X and t2=Z (abc ---> Tc,Tb,Ta)
    {
		t1 = -Va;
        t2 = Vc;
	    if(t1 < 0)
	    {		
			t1 = PWM_NZTIME ;
	    }
	    if(t2 < 0)
	    {
			t2 = PWM_NZTIME ;
	    }

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

        svpwm_h->Tc = 0.5f* (1 - t1 - t2);          // tcon = (1-t1-t2)/2
        svpwm_h->Tb = svpwm_h->Tc + t1;                // tbon = tcon+t1
        svpwm_h->Ta = svpwm_h->Tb + t2;                // taon = tbon+t2
    }   
    else if (Sector == 5)  // Sector 5: t1=X and t2=-Y (abc ---> Tb,Tc,Ta)
    {
		t1 = Va;
        t2 = -Vb;
	
	    if(t1 < 0)
	    {		
			t1 = PWM_NZTIME ;
	    }
	    if(t2 < 0)
	    {
			t2 = PWM_NZTIME ;
	    }

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

        svpwm_h->Tb = 0.5f * (1 - t1 - t2);          // tbon = (1-t1-t2)/2
        svpwm_h->Tc = svpwm_h->Tb + t1;                // tcon = tbon+t1
        svpwm_h->Ta = svpwm_h->Tc + t2;                // taon = tcon+t2
    }   
    else if (Sector == 6)  // Sector 6: t1=-Y and t2=-Z (abc ---> Tc,Ta,Tb)
    {
        t1 = -Vb;
        t2 = -Vc;
		if(t1 < 0)
	    {		
			t1 = PWM_NZTIME ;
	    }
	    if(t2 < 0)
	    {
			t2 = PWM_NZTIME ;
	    }

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

	   svpwm_h->Tc = 0.5f * (1 - t1 - t2);          // tcon = (1-t1-t2)/2
	   svpwm_h->Ta = svpwm_h->Tc + t1;                // taon = tcon+t1
	   svpwm_h->Tb = svpwm_h->Ta + t2;                // tbon = taon+t2
    }
}

/*********************************************************************
 * 功能描述：5段式SVPWM计算1
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Sdpwm1_Gener_Calc(SVPWMGEN * svpwm_h)
{
	float  Va=0,Vb=0,Vc=0,t1=0,t2=0;
	Uint32 Sector = 0;
	Uint16 sector_small_2 =0 ;
	float AAA=0,BBB=0,Vss_alfa=0,Vss_beta=0;

	Va = svpwm_h->Ubeta;
	Vb = ((-0.5f) * svpwm_h->Ubeta) + ((0.8660254f) * svpwm_h->Ualpha);  // 0.8660254 = sqrt(3)/2
	Vc = ((-0.5f) * svpwm_h->Ubeta) - ((0.8660254f) * svpwm_h->Ualpha);  // 0.8660254 = sqrt(3)/2
	// 60 degree Sector determination
	if (Va > 0)
	{
		Sector = 1;
	}
	if (Vb > 0)
	{
		Sector = Sector + 2;
	}
	if (Vc > 0)
	{
		Sector = Sector + 4;
	}
// X,Y,Z (Va,Vb,Vc) calculations
	Va = svpwm_h->Ubeta;                                        // X = Va
    Vb = ((0.5f) * svpwm_h->Ubeta) + ((0.8660254f) * svpwm_h->Ualpha);   // Y = Vb
    Vc = ((0.5f) * svpwm_h->Ubeta) - ((0.8660254f) * svpwm_h->Ualpha);   // Z = Vc
	/////////30度小扇区判断////////////////////
	if(Sector == 3)
	{
		Vss_alfa  = svpwm_h->Ualpha;
		Vss_beta  = svpwm_h->Ubeta;
	}
	else if(Sector == 1)
	{
		Vss_alfa  = ((0.8659668f) * svpwm_h->Ubeta) + ((0.5f) * svpwm_h->Ualpha);  //cos(theta-60)
		Vss_beta  = ((-0.8659668f) * svpwm_h->Ualpha) + ((0.5f) * svpwm_h->Ubeta);  //sin(theta-60)
	}
	else if(Sector == 5)
	{
		Vss_alfa  =  ((0.8659668f) * svpwm_h->Ubeta) - ((0.5f) * svpwm_h->Ualpha);  //cos(theta-120)
		Vss_beta  =  ((-0.8659668f) * svpwm_h->Ualpha) - ((0.5f) * svpwm_h->Ubeta);  //sin(theta-120)
	}
	else if(Sector == 4)
	{
		Vss_alfa  = -svpwm_h->Ualpha;
		Vss_beta  = -svpwm_h->Ubeta;
	}
	else if(Sector == 6)
	{
		Vss_alfa  = ((-0.8659668f) * svpwm_h->Ubeta) - ((0.5f) * svpwm_h->Ualpha);  //Vs_alfa = 0.5Vs_alfa  + 0.866Vs_beta
		Vss_beta  = ((0.8659668f) * svpwm_h->Ualpha) - ((0.5f) * svpwm_h->Ubeta);   //Vs_beta = 0.5Vs_beta  - 0.866Vs_alfa
	}
	else if(Sector == 2)
	{
		Vss_alfa  = ((-0.8659668f) * svpwm_h->Ubeta) + ((0.5f) * svpwm_h->Ualpha);  //Vs_alfa = 0.5Vs_alfa  + 0.866Vs_beta
		Vss_beta  = ((0.8659668f) * svpwm_h->Ualpha) + ((0.5f) * svpwm_h->Ubeta);   //Vs_beta = 0.5Vs_beta  - 0.866Vs_alfa
	}

	BBB = (Vss_beta * (1.73205f));
	AAA = Vss_alfa;

	if( AAA > BBB)
	{
		sector_small_2 = 2;
	}
	else
	{
		sector_small_2 = 1;
	}
	if (Sector == 0)  // Sector 0: this is special case for (Ualpha,Ubeta) = (0,0)
	{
		svpwm_h->Ta = (0.5f);
		svpwm_h->Tb = (0.5f);
		svpwm_h->Tc = (0.5f);
	}
	else if (Sector==1)  // Sector 1: t1=Z and t2=Y (abc ---> Tb,Ta,Tc)
	{
		t1 = Vc;
		t2 = Vb;
		if(t1 < 0)
		{
			t1 = PWM_NZTIME ;
		}
		if(t2 < 0)
		{
			t2 = PWM_NZTIME ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		if(sector_small_2 == 1)
		{
			 svpwm_h->Tb = 0;        // tbon = (1-t1-t2)/2
			 svpwm_h->Ta = svpwm_h->Tb + t1;              // taon = tbon+t1
			 svpwm_h->Tc = svpwm_h->Ta + t2;              // tcon = taon+t2

		}
		else
		{
			 svpwm_h->Tb = 1 - t1 - t2;        // tbon = (1-t1-t2)/2
			 svpwm_h->Ta = svpwm_h->Tb + t1;              // taon = tbon+t1
			 svpwm_h->Tc = 1;              // tcon = taon+t2
		}
	}
	else if (Sector == 2)  // Sector 2: t1=Y and t2=-X (abc ---> Ta,Tc,Tb)
	{
		t1 = Vb;
		t2 = -Va;
		if(t1 < 0)
		{
			t1 = PWM_NZTIME ;
		}
		if(t2 < 0)
		{
			t2 = PWM_NZTIME ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		if(sector_small_2 == 1)
		{
			 svpwm_h->Ta = 0;        // tbon = (1-t1-t2)/2
			 svpwm_h->Tc = svpwm_h->Ta + t1;              // taon = tbon+t1
			 svpwm_h->Tb = svpwm_h->Tc + t2;              // tcon = taon+t2

		}
		else
		{
			 svpwm_h->Ta = 1 - t1 - t2;        // tbon = (1-t1-t2)/2
			 svpwm_h->Tc = svpwm_h->Ta + t1;              // taon = tbon+t1
			 svpwm_h->Tb = 1;              // tcon = taon+t2
		}
	}
	else if (Sector == 3)  // Sector 3: t1=-Z and t2=X (abc ---> Ta,Tb,Tc)
	{
		t1 = -Vc;
		t2 = Va;
		if(t1 < 0)
		{
			t1 = PWM_NZTIME ;
		}
		if(t2 < 0)
		{
			t2 = PWM_NZTIME ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		if(sector_small_2 == 1)
		{
			 svpwm_h->Ta = 1 - t1 - t2;        // tbon = (1-t1-t2)/2
			 svpwm_h->Tb = svpwm_h->Ta + t1;              // taon = tbon+t1
			 svpwm_h->Tc = 1;              // tcon = taon+t2

		}
		else
		{
			 svpwm_h->Ta = 0;        // tbon = (1-t1-t2)/2
			 svpwm_h->Tb = svpwm_h->Ta + t1;              // taon = tbon+t1
			 svpwm_h->Tc = svpwm_h->Tb + t2;              // tcon = taon+t2
		}

	}
	else if (Sector == 4)  // Sector 4: t1=-X and t2=Z (abc ---> Tc,Tb,Ta)
	{
		t1 = -Va;
		t2 = Vc;
		if(t1 < 0)
		{
			t1 = PWM_NZTIME ;
		}
		if(t2 < 0)
		{
			t2 = PWM_NZTIME ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		if(sector_small_2 == 1)
		{
			 svpwm_h->Tc = 0;        // tbon = (1-t1-t2)/2
			 svpwm_h->Tb = svpwm_h->Tc + t1;              // taon = tbon+t1
			 svpwm_h->Ta = svpwm_h->Tb + t2;              // tcon = taon+t2

		}
		else
		{
			 svpwm_h->Tc = 1 - t1 - t2;                // tbon = (1-t1-t2)/2
			 svpwm_h->Tb = svpwm_h->Tc + t1;              // taon = tbon+t1
			 svpwm_h->Ta = 1;                          // tcon = taon+t2
		}

	}
	else if (Sector == 5)  // Sector 5: t1=X and t2=-Y (abc ---> Tb,Tc,Ta)
	{
		t1 = Va;
		t2 = -Vb;

		if(t1 < 0)
		{
			t1 = PWM_NZTIME ;
		}
		if(t2 < 0)
		{
			t2 = PWM_NZTIME ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		if(sector_small_2 == 1)
		{
			 svpwm_h->Tb = 1 - t1 - t2;        // tbon = (1-t1-t2)/2
			 svpwm_h->Tc = svpwm_h->Tb + t1;              // taon = tbon+t1
			 svpwm_h->Ta = 1;              // tcon = taon+t2

		}
		else
		{
			 svpwm_h->Tb = 0;                // tbon = (1-t1-t2)/2
			 svpwm_h->Tc = svpwm_h->Tb + t1;              // taon = tbon+t1
			 svpwm_h->Ta = svpwm_h->Tc + t2;                          // tcon = taon+t2
		}
	}
	else if (Sector == 6)  // Sector 6: t1=-Y and t2=-Z (abc ---> Tc,Ta,Tb)
	{
		t1 = -Vb;
		t2 = -Vc;
		if(t1 < 0)
		{
			t1 = PWM_NZTIME ;
		}
		if(t2 < 0)
		{
			t2 = PWM_NZTIME ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		if(sector_small_2 == 1)
		{
			 svpwm_h->Tc = 1 - t1 - t2;                // tbon = (1-t1-t2)
			 svpwm_h->Ta = svpwm_h->Tc + t1;              // taon = tbon+t1
			 svpwm_h->Tb = 1;                          // tcon = 1

		}
		else
		{
			 svpwm_h->Tc = 0;                          // tbon = 0
			 svpwm_h->Ta = svpwm_h->Tc + t1;              // taon = tbon+t1
			 svpwm_h->Tb = svpwm_h->Ta + t2;              // tcon = taon+t2
		}

	}
}


/*********************************************************************
 * 功能描述：5段式SVPWM计算2
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Sdpwm2_Gener_Calc(SVPWMGEN * svpwm_h)
{

	float  Va=0,Vb=0,Vc=0,t1=0,t2=0;
	Uint32 Sector = 0;
   
	if(svpwm_h->TMin < 0)
	{
	    svpwm_h->TMin = 0;
	}
	else if(svpwm_h->TMin > (0.05f))
	{
	    svpwm_h->TMin = (0.05f);
	}
//-------------------------------------------------

	Va = svpwm_h->Ubeta;
	Vb = ((-0.5f) * svpwm_h->Ubeta) + ((0.8660254f) * svpwm_h->Ualpha);  // 0.8660254 = sqrt(3)/2
	Vc = ((-0.5f) * svpwm_h->Ubeta) - ((0.8660254f) * svpwm_h->Ualpha);  // 0.8660254 = sqrt(3)/2
	// 60 degree Sector determination
	if (Va > 0)
	{
		Sector = 1;
	}
	if (Vb > 0)
	{
		Sector = Sector + 2;
	}
	if (Vc > 0)
	{
		Sector = Sector + 4;
	}
// X,Y,Z (Va,Vb,Vc) calculations
	Va = svpwm_h->Ubeta;                                        // X = Va
    Vb = ((0.5f) * svpwm_h->Ubeta) + ((0.8660254f) * svpwm_h->Ualpha);   // Y = Vb
    Vc = ((0.5f) * svpwm_h->Ubeta) - ((0.8660254f) * svpwm_h->Ualpha);   // Z = Vc
	/////////30度小扇区判断////////////////////

	if (Sector == 0)  // Sector 0: this is special case for (Ualpha,Ubeta) = (0,0)
	{
		svpwm_h->Ta = (0.5f);
		svpwm_h->Tb = (0.5f);
		svpwm_h->Tc = (0.5f);
	}
	else if (Sector==1)  // Sector 1: t1=Z and t2=Y (abc ---> Tb,Ta,Tc)B相全通010-110-111-110-010
	{
		t1 = Vc;//010作用时间
		t2 = Vb; //110作用时间
		if(t1 < 0)
		{
			t1 = svpwm_h->TMin ;
		}
		if(t2 < 0)
		{
			t2 = svpwm_h->TMin ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		svpwm_h->Tb = 0;        // tbon = (1-t1-t2)/2 一直开通
		svpwm_h->Ta = svpwm_h->Tb + t1;              // taon = tbon+t1 
		svpwm_h->Tc = svpwm_h->Ta + t2;              // tcon = taon+t2 
	}
	else if (Sector == 2)  // Sector 2: t1=Y and t2=-X (abc ---> Ta,Tc,Tb)A相全通100-101-111-101-100
	{
		t1 = Vb;
		t2 = -Va;
		if(t1 < 0)
		{
			t1 = svpwm_h->TMin ;
		}
		if(t2 < 0)
		{
			t2 = svpwm_h->TMin ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		svpwm_h->Ta = 0;        // tbon = (1-t1-t2)/2
		svpwm_h->Tc = svpwm_h->Ta + t1;              // taon = tbon+t1
		svpwm_h->Tb = svpwm_h->Tc + t2;              // tcon = taon+t2
	}
	else if (Sector == 3)  // Sector 3: t1=-Z and t2=X (abc ---> Ta,Tb,Tc)C相全关000-100-110-100-000
	{
		t1 = -Vc;
		t2 = Va;
		if(t1 < 0)
		{
			t1 = svpwm_h->TMin  ;
		}
		if(t2 < 0)
		{
			t2 = svpwm_h->TMin  ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }
	
		svpwm_h->Ta = 1 - t1 - t2;        // tbon = (1-t1-t2)/2
		svpwm_h->Tb = svpwm_h->Ta + t1;              // taon = tbon+t1
		svpwm_h->Tc = 1;              // tcon = taon+t2
	}
	else if (Sector == 4)  // Sector 4: t1=-X and t2=Z (abc ---> Tc,Tb,Ta)C相全通001-011-111-011-001
	{
		t1 = -Va;
		t2 = Vc;
		if(t1 < 0)
		{
			t1 = svpwm_h->TMin  ;
		}
		if(t2 < 0)
		{
			t2 = svpwm_h->TMin  ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		svpwm_h->Tc = 0;                // tbon = (1-t1-t2)/2
		svpwm_h->Tb = svpwm_h->Tc + t1;              // taon = tbon+t1
		svpwm_h->Ta = svpwm_h->Tb + t2; 

	}
	else if (Sector == 5)  // Sector 5: t1=X and t2=-Y (abc ---> Tb,Tc,Ta)A相全关000-010-011-010-000
	{
		t1 = Va;
		t2 = -Vb;

		if(t1 < 0)
		{
			t1 = svpwm_h->TMin  ;
		}
		if(t2 < 0)
		{
			t2 = svpwm_h->TMin  ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		svpwm_h->Tb = 1 - t1 - t2;                  // tbon = (1-t1-t2)/2
		svpwm_h->Tc = svpwm_h->Tb + t1;              // taon = tbon+t1
		svpwm_h->Ta = 1;                          // tcon = taon+t2
	}
	else if (Sector == 6)  // Sector 6: t1=-Y and t2=-Z (abc ---> Tc,Ta,Tb)B相全关000-001-110-001-000
	{
		t1 = -Vb;
		t2 = -Vc;
		if(t1 < 0)
		{
			t1 = svpwm_h->TMin  ;
		}
		if(t2 < 0)
		{
			t2 = svpwm_h->TMin  ;
		}

        if((t1 + t2) > 1)
        {
            if((t1 > 1) && (t1 > t2))
            {
                t1 = 1;
                t2 = 0;
            }
            else if((t2 > 1) && (t2 > t1))
            {
                t1 = 0;
                t2 = 1;
            }
            else
            {
                t1 = (t1/(t1 + t2));
                t2 = 1 - t1;
            }
        }

		svpwm_h->Tc = 1 - t1 - t2;                          // tbon = 0
		svpwm_h->Ta = svpwm_h->Tc + t1;              // taon = tbon+t1
		svpwm_h->Tb = 1;              // tcon = taon+t2
	}
	//default:
	//break;
}


#endif
