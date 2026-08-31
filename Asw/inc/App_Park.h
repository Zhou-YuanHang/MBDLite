#ifndef APP_PARK_H
#define APP_PARK_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/

//#pragma pack(push,4)
typedef struct 
{  
	float  Alpha;  	// Input: stationary d-axis stator variable
	float  Beta;	// Input: stationary q-axis stator variable
	float  Angle;	// Input: rotating angle (rad)
	float  Ds;		// Output: rotating d-axis stator variable
	float  Qs;		// Output: rotating q-axis stator variable
  float  Ds_Filter;        // Output: rotating d-axis stator variable after filted
  float  Qs_Filter;        // Output: rotating q-axis stator variable after filted
} PARK;	            
//#pragma pack(pop)
#ifdef APP_PARK_C
	#define APP_PARK_EXTERN
#else
	#define APP_PARK_EXTERN  extern
#endif

APP_PARK_EXTERN   PARK park;

/*===== 函数定义 =======================*/
APP_PARK_EXTERN   void Park_Init(PARK *park_handle);
APP_PARK_EXTERN   void Current_Park_Calc(void);

#define PARK_CALC(v)                  \
		if( (v.Angle > 1) || (v.Angle < 0) )\
		{v.Angle = 0 ;}               \
		v.Ds = (v.Alpha * _IQcosPU(v.Angle)) + (v.Beta * _IQsinPU(v.Angle))  ;\
		v.Qs = (v.Beta * _IQcosPU(v.Angle)) - (v.Alpha * _IQsinPU(v.Angle)) ;


/***********************************************************
功能描述： 2s/2r变换初始化
返回值：   None
参数：     None
************************************************************/
//inline void Park_Calc(PARK *park_handle)
//{
//	float32 Sine	= 0 ;
//	float32 Cosine  = 0 ;
//	float32 Ds	    = 0 ;
//	float32 Qs      = 0 ;
//	if( (park_handle->Angle>1)||(park_handle->Angle<0) )
//  	{
//		park_handle->Angle = 0 ;
//	}
//	Sine   = _IQsinPU(park_handle->Angle);
//    Cosine = _IQcosPU(park_handle->Angle);
//
//    Ds = park_handle->Alpha * Cosine + park_handle->Beta * Sine  ;
//    Qs = park_handle->Beta * Cosine  - park_handle->Alpha * Sine ;
//
//    park_handle->Ds = Ds  ;
//    park_handle->Qs = Qs ;
//}

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_PARK_H_*/
