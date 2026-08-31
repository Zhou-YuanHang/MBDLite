#ifndef DSP_PBCFG
#define DSP_PBCFG

#ifdef __cplusplus
extern "C" {
#endif
/*===== 宏定义 =======================*/

#ifdef  DSP_PBCFG_DEFINE
    #define DSP_PBCFG_EXTERN
#else
    #define DSP_PBCFG_EXTERN  extern
#endif

/*===== 变量定义 =======================*/

/*===== 函数定义 =======================*/

DSP_PBCFG_EXTERN void DSP_Cfg(void);

#ifdef __cplusplus
}
#endif /* extern "C" */


#endif
		
