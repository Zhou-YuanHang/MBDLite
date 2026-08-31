#include "VerNum.h"
//????__DATE__?????
uint8_t get_month(void)
{
  uint8_t month_val;
  switch(__DATE__[2])
  {
    case 'n':
	  if(__DATE__[1] == 'a')
        month_val = 1;
      else
        month_val = 6;
    break;
    case 'b':
      month_val = 2;
    break;
    case 'r':
      if(__DATE__[1] == 'a')
        month_val = 3;
      else
        month_val = 4;
    break;
    case 'y':
      month_val = 5;
    break;
    case 'l':
      month_val = 7;
    break;
    case 'g':
      month_val = 8;
    break;
    case 'p':
      month_val = 9;
    break;
    case 't':
      month_val = 10;
    break;
    case 'v':
      month_val = 11;
    break; 
    case 'c':
      month_val = 12;
    break; 
    default:
      month_val = 0;
      break;
  }
  return month_val;
}

float32_t NumTimer[6] ={0}; 
static uint64_t  VerNum_BuildTimer_u64=0;
uint64_t VerNum_BuildTimer(void)
{
			VerNum_BuildTimer_u64 = MDK_SEC + MDK_MIN *100 + MDK_HOUR * 10000 + MDK_DAY  * 1000000 + MDK_MONTH  * 100000000 + MDK_YEAR * 10000000000;
			NumTimer[0]=MDK_YEAR;
			NumTimer[1]=MDK_MONTH;
			NumTimer[2]=MDK_DAY;
			NumTimer[3]=MDK_HOUR;
			NumTimer[4]=MDK_MIN;
			NumTimer[5]=MDK_SEC;
			return VerNum_BuildTimer_u64;
}
