#ifndef  APP_SENSORLESSBOX_C
#define  APP_SENSORLESSBOX_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================


//=====================================频率以HZ为单位========================================//
void vLPF_init(VLPF_STRU *pvl, Uint16 fs, float m)
{
    float32 tmp;

    tmp = (float32)((float32)fs * 30 / Param_Cfg_Data.str.max_speed / 3.141592653f / Param_Cfg_Data.str.motor_np);
    pvl->kc = 0;
    pvl->fs = ((tmp) * m);
    pvl->yk_1 = 0;
    pvl->ufc_min = (1.0);
}

__RAM_FUNC float vLPF_calc(VLPF_STRU *pvl, float fuk, float we)
//float vLPF_calc(VLPF_STRU *pvl, float fuk, float we)
{
    float k,y;

    if(we < 0)
    {
        we = - we;
    }

    k = (pvl->fs / (pvl->fs + we));
    pvl->kc = k;
    y = (((1)-k) * fuk) + (k * pvl->yk_1);
    pvl->yk_1 = y;

    return y;
}

/*============================原DF2nd_filter.c文件内容=================================================
 * CVG_Check
 * LPF_RC_1st
 * DF2nd_filter
 ====================================================================================================== */
void CVG_Check_Status_reset(CVG_CHECK_STRU* pcvg)
{
    pcvg->Flag       = FALSE;
    pcvg->cnt        = 0;
    pcvg->x0         = 0;
    pcvg->dxdt       = 0;
    pcvg->dx2dt2     = 0;
    pcvg->dlpf.yk_1  = 0;
    pcvg->ddlpf.yk_1 = 0;
}


//========================================重新修改的收敛判断函数==================================//
void CVG_Check_init(CVG_CHECK_STRU* pcvg, Uint16 fs, Uint16 fc, Uint16 Rqcnt, float dx)
{
	float32 fs_per;

	/*!!fs < 20K*/
	fs_per      = (float32)((float32)fs / FC_PER_UNIT);
	pcvg->fs    = (fs_per);

	pcvg->dth   = (dx * pcvg->fs);    //pcvg->dth = dx * fs;
	pcvg->RqCNT = Rqcnt;
	pcvg->ddth  = (pcvg->dth * pcvg->fs);     //ddth = dth * fs

	LPF_RC_1st_Init(&(pcvg->dlpf),  fs, fc);
	LPF_RC_1st_Init(&(pcvg->ddlpf), fs, fc);
	CVG_Check_Status_reset(pcvg);
}
//#pragma CODE_SECTION(CVG_Check,"ramfuncs")

Uint8 CVG_Check(CVG_CHECK_STRU* pcvg, float x)
{
	float ax;
	float dax;
	//
//	if(pcvg->Flag != TRUE)
//	{
		//ax = fabs(x - pcvg->x0) * pcvg->fs;
		ax  = (ABS(x - pcvg->x0) * pcvg->fs) ;
		ax  = LPF_RC_1st(&(pcvg->dlpf), ax);
		//dax = fabs(ax - pcvg->dxdt) * pcvg->fs;
		dax = (ABS(ax - pcvg->dxdt) * pcvg->fs);
		dax = LPF_RC_1st(&(pcvg->ddlpf), dax);

		if( (ax <= pcvg->dth) && (dax <= pcvg->ddth) )
		{
			pcvg->cnt ++;
			if(pcvg->cnt >= pcvg->RqCNT)
			{
				pcvg->Flag = TRUE;
			}
		}
		else
		{
			pcvg->cnt --;
			if(pcvg->cnt < 0)
			{
				pcvg->cnt = 0;
			}
		}
		// update
		pcvg->x0 = x;
		pcvg->dxdt = ax;
		pcvg->dx2dt2 = dax;
//	}
	return (pcvg->Flag);
}
//================================================================================================//
#if 0
/* 1st order RC LPF */
void LPF_RC_1st_IQ20_Init(LPF_RC_1ST_STRU *plpf, Uint16 fs, Uint16 fc )
{
	float32 fc_per;
	float32 fs_per;

	fc_per = (float32)((float32)fc / FC_PER_UNIT);
	fs_per = (float32)((float32)fs / FC_PER_UNIT);

	plpf->fc = _IQ20(fc_per);       //80 / 20000
	plpf->fs = _IQ20(fs_per);       //6000/20000
	//p->k = (float32)fs/((float32)fs+2.0f*PI*fc);   // 2000/(2000+2*pi*80)=0.799

	plpf->k    = _IQ20div(plpf->fs, plpf->fs+_IQ20mpy(PI2_Q20,plpf->fc));
	plpf->yk_1 = 0;      //0
}

_iq LPF_RC_1st_IQ20(LPF_RC_1ST_STRU *plpf, _iq fuk)
{
	//float32 rev = ( (1-p->k)*fuk + p->k * p->yk_1 ) ;
	_iq rev;

	rev = _IQ20mpy((_IQ20(1)-plpf->k),fuk)+_IQ20mpy(plpf->k,plpf->yk_1);
	plpf->yk_1 = rev;
	return rev;
}
#endif

/**************************重新构建1阶RC低通滤波**************************************************/
/* 1st order RC LPF */
/*Q24格式*/
void LPF_RC_1st_Init(LPF_RC_1ST_STRU *v,Uint16 fs,Uint16 fc)
{
    float32 fc_pu;
    fc_pu = (float32)((float32)fc / fs);
    v->fc = (fc_pu);
    v->fs = (1.0f);
    v->k  = (v->fs / (v->fs+(PI2 * v->fc)));
    v->yk_1 = 0;
}
__RAM_FUNC float LPF_RC_1st(LPF_RC_1ST_STRU *v, float fuk)
//float LPF_RC_1st(LPF_RC_1ST_STRU *v, float fuk)
{
    float rev;
    rev         = (((1.0f)-v->k) * fuk) + (v->k * v->yk_1);
    v->yk_1 = rev;
    return rev;
}


//======================================陷波滤波器=========================================
/*void Filter_NotchF_init(FILTER_NOTCHF_STRU* ptnf, Uint16 fnf, float32 damp, float32 fs)
{
	float32 wnf;
	ptnf->fs = fs;		//unit:Hz
	ptnf->fnf = fnf;	//unit:Hz
	ptnf->damp =damp;

	wnf = 2*PI*fnf;
	ptnf->a0 = 4.0f*fs*fs + wnf*wnf;
	ptnf->a1 = -8.0f*fs*fs + 2.0f*wnf*wnf;
	ptnf->a2 = ptnf->a0;
	ptnf->b0 = 4.0f*fs*fs + 4*damp*wnf*fs + wnf*wnf;
	ptnf->b1 = ptnf->a1;
	ptnf->b2 = 4.0f*fs*fs - 4*damp*wnf*fs + wnf*wnf;
	ptnf->pb0= 1/ptnf->b0;
}
float32 Filter_NotchF(FILTER_NOTCHF_STRU* ptnf, float32 x)
{
	ptnf->x_k = x;
	ptnf->y_k = (ptnf->a0 * ptnf->x_k + ptnf->a1 * ptnf->x_k1 + ptnf->a2 * ptnf->x_k2 \
			- ptnf->b1 * ptnf->y_k1 - ptnf->b2 * ptnf->y_k2) * ptnf->pb0;
	ptnf->x_k2 = ptnf->x_k1;
	ptnf->x_k1 = ptnf->x_k;
	ptnf->y_k2 = ptnf->y_k1;
	ptnf->y_k1 = ptnf->y_k;
	return(ptnf->y_k);
}*/
//======================================

void DF2nd_reset(DF2nd_STRU* pdf2)
{
	Uint16 i;
	for(i = 0; i < 4; i ++)
	{
		pdf2->x[i] = 0;
		pdf2->y[i] = 0;
	}
}


void DF2nd_init(DF2nd_STRU* pdf2, Uint16 FiltType, Uint16 fs, Uint16 fc, Uint16 fbw)
{
	float32 T,OmegaC,BW,Q,cdf;
	float32 inv_fs2;
	float32 D,E,F,A,B,C;
	float32 Arg;
	float32 pdf2a[5]={0,0,0,0,0} ,pdf2b[5]={0,0,0,0,0};

    D = 0.0f;
    E = 0.0f;
    F = 1.0f;
    A = 1.0f;
    B = 1.414213562373f;
    C = 1.0f;

	pdf2->Num[0] = (D);
	pdf2->Num[1] = (E);
	pdf2->Num[2] = (F);
	pdf2->Den[0] = (A);
	pdf2->Den[1] = (B);
	pdf2->Den[2] = (C);


	pdf2->Type = FiltType;
	pdf2->fs = fs;
	pdf2->fc = fc;
	pdf2->fbw = fbw;

	inv_fs2 = 2.0f/((float32)fs);
	OmegaC = ((float32)fc)*inv_fs2;
	BW = ((float32)fbw)*inv_fs2;


	T = 2.0f * tan(OmegaC * PI_DIV2);
	Q = 1.0f + OmegaC;
	Q = (Q > 1.95f) ? 1.95f : Q;
	Q = 0.8f * tan(Q * PI_DIV4);
	Q = OmegaC / BW / Q;

/*	T = _IQ28toF(Q28tan(_IQ28mpy(_IQ28(OmegaC),_IQ28(PI_DIV2)))<<1);
	Q = 1.0 + OmegaC;
	Q = (Q > 1.95) ? 1.95 : Q;
	Q = _IQ28toF(_IQ28mpy(_IQ28(0.8),Q28tan(_IQ28mpy(_IQ28(Q),_IQ28(PI_DIV4)))));
	Q = OmegaC / BW / Q;*/


	cdf = C / F;

	switch(FiltType)
		{
		case TYPE_LPF:
			if((A == 0.0f) && (D == 0.0f)) //	1 pole case this equation could  have problem
			{
				Arg = 1.0f / (2.0f*B + C*T);

				pdf2a[2] = 0.0f;
				pdf2a[1] = (-2.0f*B + C*T) * Arg;
				pdf2a[0] = 1.0f;

				pdf2b[2] = 0.0f;
				pdf2b[1] = (-2.0f*E + F*T) * Arg * cdf;
				pdf2b[0] = ( 2.0f*E + F*T) * Arg * cdf;
			}
			else // 2 poles
			{
				Arg = 1.0f / (4.0f*A + 2.0f*B*T + C*T*T);

				pdf2a[2] = (4.0f*A - 2.0f*B*T + C*T*T) * Arg;
				pdf2a[1] = (2.0f*C*T*T - 8.0f*A) * Arg;
				pdf2a[0] = 1.0f;

				pdf2b[2] = (4.0f*D - 2.0f*E*T + F*T*T) * Arg * cdf;
				pdf2b[1] = (2.0f*F*T*T - 8.0f*D) * Arg * cdf;
				pdf2b[0] = (4*D + F*T*T + 2.0f*E*T) * Arg * cdf;
			}
			break;
		case TYPE_HPF:
			if((A == 0.0f) && (D == 0.0f)) // 1 pole
			{
				Arg = 1.0f / (2.0f*C + B*T);

				pdf2a[2] = 0.0f;
				pdf2a[1] = (B*T - 2.0f*C) * Arg;
				pdf2a[0] = 1.0f;

				pdf2b[2] = 0.0f;
				pdf2b[1] = (E*T - 2.0f*F) * Arg * cdf;
				pdf2b[0] = (E*T + 2.0f*F) * Arg * cdf;
			}
			else  // 2 poles
			{
				Arg = 1.0f / (A*T*T + 4.0f*C + 2.0f*B*T);

				pdf2a[2] = (A*T*T + 4.0f*C - 2.0f*B*T) * Arg;
				pdf2a[1] = (2.0f*A*T*T - 8.0f*C) * Arg;
				pdf2a[0] = 1.0f;

				pdf2b[2] = (D*T*T - 2.0f*E*T + 4.0f*F) * Arg * cdf;
				pdf2b[1] = (2.0f*D*T*T - 8.0f*F) * Arg * cdf;
				pdf2b[0] = (D*T*T + 4.0f*F + 2.0f*E*T) * Arg * cdf;
			}
			break;
		case TYPE_BPF:
			if((A == 0.0f) && (D == 0.0f)) // 1 pole
			{
			    Arg = 1.0f / (4.0f*B*Q + 2.0f*C*T + B*Q*T*T);

			    pdf2a[2] = (B*Q*T*T + 4.0f*B*Q - 2.0f*C*T) * Arg;
			    pdf2a[1] = (2.0f*B*Q*T*T - 8.0f*B*Q) * Arg ;
			    pdf2a[0] = 1.0f;

			    pdf2b[2] = (E*Q*T*T + 4.0f*E*Q - 2.0f*F*T) * Arg * cdf;
			    pdf2b[1] = (2.0f*E*Q*T*T - 8.0f*E*Q) * Arg * cdf;
			    pdf2b[0] = (4.0f*E*Q + 2.0f*F*T + E*Q*T*T) * Arg * cdf;
			}
			else //2 Poles
			{
				Arg = 1.0f / (16.0f*A*Q*Q + A*Q*Q*T*T*T*T + 8.0f*A*Q*Q*T*T + 2.0f*B*Q*T*T*T + 8.0f*B*Q*T + 4.0f*C*T*T);

				pdf2a[4] = (16.0f*A*Q*Q + A*Q*Q*T*T*T*T + 8.0f*A*Q*Q*T*T - 2.0f*B*Q*T*T*T - 8.0f*B*Q*T + 4.0f*C*T*T) * F * Arg;
				pdf2a[3] = (4.0f*T*T*T*T*A*Q*Q - 4.0f*Q*T*T*T*B + 16.0f*Q*B*T - 64.0f*A*Q*Q) * F * Arg;
				pdf2a[2] = (96.0f*A*Q*Q - 16.0f*A*Q*Q*T*T + 6.0f*A*Q*Q*T*T*T*T - 8.0f*C*T*T) * F * Arg;
				pdf2a[1] = (4.0f*T*T*T*T*A*Q*Q + 4.0f*Q*T*T*T*B - 16.0f*Q*B*T - 64.0f*A*Q*Q) * F * Arg;
				pdf2a[0] = 1.0f;

				pdf2b[4] = (8.0f*D*Q*Q*T*T - 8.0f*E*Q*T + 16.0f*D*Q*Q - 2.0f*E*Q*T*T*T + D*Q*Q*T*T*T*T + 4.0f*F*T*T) * C * Arg;
				pdf2b[3] = (16.0f*E*Q*T - 4.0f*E*Q*T*T*T - 64.0f*D*Q*Q + 4.0f*D*Q*Q*T*T*T*T) * C * Arg;
				pdf2b[2] = (96.0f*D*Q*Q - 8.0f*F*T*T + 6.0f*D*Q*Q*T*T*T*T - 16.0f*D*Q*Q*T*T) * C * Arg;
				pdf2b[1] = (4.0f*D*Q*Q*T*T*T*T - 64.0f*D*Q*Q + 4.0f*E*Q*T*T*T - 16.0f*E*Q*T) * C * Arg;
				pdf2b[0] = (16.0f*D*Q*Q + 8.0f*E*Q*T + 8.0f*D*Q*Q*T*T + 2.0f*E*Q*T*T*T + 4.0f*F*T*T + D*Q*Q*T*T*T*T) * C * Arg;
			}
			break;
		case TYPE_BSF:
			if(A == 0.0f && D == 0.0f) // 1 pole
			{
				Arg = 1.0f / (2.0f*B*T + C*Q*T*T + 4.0f*C*Q);

				pdf2a[2] = (4.0f*C*Q - 2.0f*B*T + C*Q*T*T) * Arg;
				pdf2a[1] = (2.0f*C*Q*T*T - 8.0f*C*Q) * Arg;
				pdf2a[0] = 1.0f;

				pdf2b[2] = (4.0f*F*Q - 2.0f*E*T + F*Q*T*T) * Arg * C/F;
				pdf2b[1] = (2.0f*F*Q*T*T - 8.0f*F*Q) * Arg *C/F;
				pdf2b[0] = (2.0f*E*T + F*Q*T*T +4.0f*F*Q) * Arg *C/F;
			}
			else	// 2 pole
			{
				Arg = 1.0f / (4.0f*A*T*T + 2.0f*B*T*T*T*Q + 8.0f*C*Q*Q*T*T + 8.0f*B*T*Q + C*Q*Q*T*T*T*T + 16.0f*C*Q*Q) * (-1);

				pdf2a[4] = (4.0f*A*T*T - 2.0f*B*T*T*T*Q + 8.0f*C*Q*Q*T*T - 8.0f*B*T*Q + C*Q*Q*T*T*T*T + 16.0f*C*Q*Q) * (-F) * Arg;
				pdf2a[3] = (16.0f*B*T*Q + 4.0f*C*Q*Q*T*T*T*T - 64.0f*C*Q*Q - 4.0f*B*T*T*T*Q) * (-F) * Arg;
				pdf2a[2] = (96.0f*C*Q*Q - 8.0f*A*T*T - 16.0f*C*Q*Q*T*T + 6.0f*C*Q*Q*T*T*T*T) * (-F) * Arg;
				pdf2a[1] = (4.0f*B*T*T*T*Q - 16.0f*B*T*Q - 64.0f*C*Q*Q + 4.0f*C*Q*Q*T*T*T*T) * (-F) * Arg;
				pdf2a[0] = 1.0f;

				pdf2b[4] = (2.0f*E*T*T*T*Q - 4.0f*D*T*T - 8.0f*F*Q*Q*T*T + 8.0f*E*T*Q - 16.0f*F*Q*Q - F*Q*Q*T*T*T*T) * C * Arg;
				pdf2b[3] = (64.0f*F*Q*Q + 4.0f*E*T*T*T*Q - 16.0f*E*T*Q - 4.0f*F*Q*Q*T*T*T*T) * C * Arg;
				pdf2b[2] = (8.0f*D*T*T - 96.0f*F*Q*Q + 16.0f*F*Q*Q*T*T - 6.0f*F*Q*Q*T*T*T*T) * C * Arg;
				pdf2b[1] = (16.0f*E*T*Q - 4.0f*E*T*T*T*Q + 64.0f*F*Q*Q - 4.0f*F*Q*Q*T*T*T*T) * C * Arg;
				pdf2b[0] = (-4.0f*D*T*T - 2.0f*E*T*T*T*Q - 8.0f*E*T*Q - 8.0f*F*Q*Q*T*T - F*Q*Q*T*T*T*T - 16.0f*F*Q*Q) * C * Arg;
			}
			break;
		default:
			break;
		}

	pdf2->a[4] = (pdf2a[4]);
	pdf2->a[3] = (pdf2a[3]);
	pdf2->a[2] = (pdf2a[2]);
	pdf2->a[1] = (pdf2a[1]);
	pdf2->a[0] = (pdf2a[0]);
	pdf2->b[4] = (pdf2b[4]);
	pdf2->b[3] = (pdf2b[3]);
	pdf2->b[2] = (pdf2b[2]);
	pdf2->b[1] = (pdf2b[1]);
	pdf2->b[0] = (pdf2b[0]);
	DF2nd_reset(pdf2);
}

//DF2nd_calc(&smo_we_LPF,(_IQ20div(we_raw,v->WePuBase)));
__RAM_FUNC float	DF2nd_calc(DF2nd_STRU* pdf2, float x)
//float	DF2nd_calc(DF2nd_STRU* pdf2, float x)
{
	float y;                     //输出id，iq，w
	float tmp1,tmp2;
	Uint16 i;
	//y = pdf2->b[0] * x;

	y=(pdf2->b[0] * x);

	for (i = 1; i < 5; i ++)
	{
		//y += (pdf2->b[i] * pdf2->x[i-1] - pdf2->a[i] * pdf2->y[i-1]);
		tmp1 = (pdf2->b[i] * pdf2->x[i-1]);
		tmp2 = (pdf2->a[i] * pdf2->y[i-1]);
		y += (tmp1-tmp2);
	}
	if(pdf2->a[0] != (1.0f))
	{
		//y = y / pdf2->a[0];
		y = (y / pdf2->a[0]);
	}
	// update the x and y regsiter
	for (i = 3; i > 0; i--)
	{
		pdf2->x[i] = pdf2->x[i-1];
		pdf2->y[i] = pdf2->y[i-1];
	}
	pdf2->x[0] = x;
	pdf2->y[0] = y;
	return y;
}


#endif
//===========================================================================
// End of file.
//===========================================================================





