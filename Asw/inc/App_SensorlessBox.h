#ifndef APP_SENSORLESSBOX_H
#define APP_SENSORLESSBOX_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

#define PI_HALF ((1.570796326f))

#define PI2             (6.283185307f)

#define PIby2               (1.570796327f)
#define PIby4               (0.7853981635f)
#define PI_DIV2		        ((float32)1.570796326794897f)
#define PI_DIV4		        ((float32)0.785398163397448f)
#define Q28tan(x)           (_IQ28div(_IQ28sin((long)x),_IQ28cos((long)x)))
#define WE_BOX_CNT_MAX	    (4)

#define FC_PER_UNIT          (Uint16)20000  //对采样频率和截止频率进行标幺

#define K_CROSS_SAT         (0.4f)

/*滤波器类型枚举*/
enum ENUM_DF_TYPE_	{
	TYPE_LPF,
	TYPE_HPF,
	TYPE_BPF,
	TYPE_BSF
	};


/*===== 变量定义 =======================*/
typedef struct VLPF_STRU_ {
    float   kc;     // kc = fc / fe;
    float   fs;     // fs
    float   yk_1;
    float   ufc_min;
}VLPF_STRU;

//1阶RC低通滤波器结构体变量
typedef struct LPF_RC_1ST_STRU_ {
    float fc;     // cut off freq of LPF
    float fs;     // sampling freq of LPF
    float k;      // k = fs/(fs+2*pi*fc) = 1/(1+Ts*wc)
    float yk_1;
}LPF_RC_1ST_STRU;

// convergence 收敛判断结构体变量
typedef struct CVG_CHECK_STRU_ {
    float fs;           // sampling freq
    Uint16 Flag;        // 0, false; 1, ture
    Uint16 RqCNT;       // required convergence cnt
    int16 cnt;          // convergence cnt register
    float dth;          // threshold of dxdt
    float ddth;         // threshold of dx^2d^2t
    float x0;           // x0
    float dxdt;         // dxdt
    float dx2dt2;       //dx2dt2
    LPF_RC_1ST_STRU     dlpf;
    LPF_RC_1ST_STRU     ddlpf;
}CVG_CHECK_STRU;

typedef struct DF2nd_STRU_ {
		Uint16	Type;	//LPF,HPF,BPF,BSF
		Uint16 fs;		//sample rate Hz
		Uint16 fc;		//middle or cut off frq Hz
		Uint16 fbw;	//bandwidth Hz
		float   Num[3];		//分子  传递函数
		float   Den[3];  //分母
		float	  b[5];
		float	  a[5];
		float   x[4];	// input reg
		float   y[4];	// output reg
}DF2nd_STRU;


#ifdef  APP_SENSORLESSBOX_C
#define APP_SENSORLESSBOX_EXTERN
#else
#define APP_SENSORLESSBOX_EXTERN  extern
#endif

APP_SENSORLESSBOX_EXTERN VLPF_STRU                     FOFEalpha;
APP_SENSORLESSBOX_EXTERN VLPF_STRU                     FOFEbeta;
APP_SENSORLESSBOX_EXTERN VLPF_STRU                     FOFwe;

APP_SENSORLESSBOX_EXTERN VLPF_STRU                     FOFencspd;

APP_SENSORLESSBOX_EXTERN LPF_RC_1ST_STRU                LPF_ID;
APP_SENSORLESSBOX_EXTERN LPF_RC_1ST_STRU                LPF_IQ;

APP_SENSORLESSBOX_EXTERN LPF_RC_1ST_STRU                LPF_WeakId;

APP_SENSORLESSBOX_EXTERN CVG_CHECK_STRU  cvg1  ;//=   CVG_CHECK_STRU_DEFAULTS;  //收敛判断结构体

/*滤波器变量*/
APP_SENSORLESSBOX_EXTERN DF2nd_STRU hfi_id_BPF                ;//= DF2nd_STRU_DEFAULTS;//position estimate
APP_SENSORLESSBOX_EXTERN DF2nd_STRU hfi_iq_BPF                ;//= DF2nd_STRU_DEFAULTS;//position estimate
APP_SENSORLESSBOX_EXTERN DF2nd_STRU id_BSF                    ;//= DF2nd_STRU_DEFAULTS;//vector control
APP_SENSORLESSBOX_EXTERN DF2nd_STRU iq_BSF                    ;//= DF2nd_STRU_DEFAULTS;//vector control
APP_SENSORLESSBOX_EXTERN DF2nd_STRU hfi_id_dtheta_LPF         ;//= DF2nd_STRU_DEFAULTS;//position estimate
APP_SENSORLESSBOX_EXTERN DF2nd_STRU hfi_iq_dtheta_LPF         ;//= DF2nd_STRU_DEFAULTS;//position estimate
APP_SENSORLESSBOX_EXTERN DF2nd_STRU hfi_we_LPF                ;//= DF2nd_STRU_DEFAULTS;//SPEED LOOP

/*===== 函数定义 =======================*/
APP_SENSORLESSBOX_EXTERN void   vLPF_init(VLPF_STRU *pvl, Uint16 fs, float m);
APP_SENSORLESSBOX_EXTERN float    vLPF_calc(VLPF_STRU *pvl, float fuk, float we);

APP_SENSORLESSBOX_EXTERN void   CVG_Check_init(CVG_CHECK_STRU* pcvg, Uint16 fs, Uint16 fc, Uint16 Rqcnt, float dx);
APP_SENSORLESSBOX_EXTERN void   CVG_Check_Status_reset(CVG_CHECK_STRU* pcvg);
APP_SENSORLESSBOX_EXTERN Uint8  CVG_Check(CVG_CHECK_STRU* pcvg, float x);

#if 0
APP_SENSORLESSBOX_EXTERN void   LPF_RC_1st_IQ20_Init(LPF_RC_1ST_STRU *plpf, Uint16 fs, Uint16 fc);
APP_SENSORLESSBOX_EXTERN _iq    LPF_RC_1st_IQ20(LPF_RC_1ST_STRU *plpf, _iq fuk);
#endif

APP_SENSORLESSBOX_EXTERN void   LPF_RC_1st_Init(LPF_RC_1ST_STRU *v,Uint16 fs,Uint16 fc);
APP_SENSORLESSBOX_EXTERN float    LPF_RC_1st(LPF_RC_1ST_STRU *v, float fuk);

APP_SENSORLESSBOX_EXTERN void   DF2nd_reset(DF2nd_STRU* pdf2);
APP_SENSORLESSBOX_EXTERN float    DF2nd_calc(DF2nd_STRU* pdf2, float x);
APP_SENSORLESSBOX_EXTERN void   DF2nd_init(DF2nd_STRU* pdf2, Uint16 FiltType, Uint16 fs, Uint16 fc, Uint16 fbw);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_SENSORLESSBOX_H*/
