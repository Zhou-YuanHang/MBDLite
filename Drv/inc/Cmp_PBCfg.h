#ifndef CMP_PBCFG
#define CMP_PBCFG


#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/


#ifdef  CMP_PBCFGG_DEFINE
    #define CMP_PBCFG_EXTERN
#else
    #define CMP_PBCFG_EXTERN  extern
#endif

/*===== 变量定义 =======================*/

/*===== 函数定义 =======================*/

CMP_PBCFG_EXTERN void CMP_config(void);
#ifdef __cplusplus
}
#endif /* extern "C" */

#endif
		
