#include "main.h"




void Max(uint16_t a,uint16_t *max,uint16_t *min)
{

	if(a>*max)
	{
		*max = a;
	}
	else if(a<*min)
	{
		*min = a;
	}
}



uint8_t Xor_VerifyData(uint8_t *Buff, uint8_t size)
{
	uint8_t datasize = 0;
	uint8_t VerifyData = 0;
	VerifyData = Buff[0];
	for(datasize = 1; datasize < size; datasize++)
	{
		VerifyData ^= Buff[datasize];
	}
	return VerifyData;
}


uint8_t SIF_VerifyData(uint8_t *Buff, uint8_t size)
{
	uint8_t datasize = 0;
	uint8_t VerifyData = 0;
	VerifyData = Buff[0];
	for(datasize = 1; datasize < size; datasize++)
	{
		VerifyData ^= Buff[datasize];
	}
	return VerifyData;
}


float RadSigned2PI(float x)
{
#if 1
    float tmp = x;
   // while( (tmp > PI2 ) || (tmp < (0)) )
    {
        tmp += (tmp > PI2 ) ? (-PI2) : ((tmp< (0)) ? PI2 : 0 );
    }
    return tmp;
#endif
}

float RadSignedPI(float x)
{
#if 1
    float tmp = x;
    while( (tmp > PI ) || (tmp < (-PI)) )
    {
        tmp += (tmp > PI ) ? (-PI2) : ((tmp< (-PI)) ? PI2 : 0 );
    }
    return tmp;
#endif
}

float RadSignedPU(float x)
{
#if 1
    float tmp = x;
    while( (tmp > (1.0f)) || (tmp < (0)) )
    {
        tmp += (tmp>(1.0f)) ? (-(1.0f)) : ((tmp< (0)) ? (1.0f) : 0 );
    }
    return tmp;
#endif

}



