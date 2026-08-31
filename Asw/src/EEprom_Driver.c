#ifndef EEPROM_DRIVER_C
#define EEPROM_DRIVER_C
//  
// 该驱动为 外部掉电可存储的eeprom芯片驱动
// M95256-W grade3
// 

//#include "EEprom_Driver.h"
//#include "F28x_SpiDriver.h"
//#include "F28x_CommonDriver.h"
#include"main.h"

// eeprom 写使能
void Eeprom_Wren(void)
{
 //   Spi_Select();
//	asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
	//Spi_DataSend(FRAM_WREN);
//	asm(" RPT #37 || NOP");//片选信号维持时间大于90ns
  //  Spi_Deselect();
	//asm(" RPT #75 || NOP");//片选信号释放维持时间大于100ns
}


// eeprom 禁止写入
void Eeprom_Wrdi(void)
{
 //   Spi_Select();
//	asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
//	Spi_DataSend(FRAM_WRDI);
//	asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
 //   Spi_Deselect();
//	asm(" RPT #75 || NOP");//片选信号不使能大于100ns

}


// eeprom 读状态寄存器
Uint16 Eeprom_Rdsr(void)
{
   Uint16 temp = 0;
 //   Spi_Select();
//	asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
//	Spi_DataSend(FRAM_RDSR);
//	temp = Spi_DataRecv();
//	asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
 //   Spi_Deselect();
//	asm(" RPT #75 || NOP");//片选信号不使能大于100ns
	return (temp);
}


// eeprom 写状态寄存器
void Eeprom_Wrsr(Uint16 data)
{
 //   Eeprom_Wren();
 //   Spi_Select();
	//asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
 //   Spi_DataSend(FRAM_WRSR);
//	Spi_DataSend(data);
//	asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
 //   Spi_Deselect();
//	asm(" RPT #75 || NOP");//片选信号不使能大于100ns

//	DELAY_US(4000L);

}


// 写入数据区 1Byte
void Eeprom_WriteByte (Uint16 address, Uint16 data)
{
 //   Eeprom_Wren() ; // 写使能
 //   Spi_Select();
//    asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
 //   Spi_DataSend(FRAM_WRITE); // 写数据存储区
 //   Spi_DataSend((address & 0xff00) >>8 );
 //   Spi_DataSend((address & 0x00FF));
 //   Spi_DataSend(data);
//	asm(" RPT #37 || NOP");//片选信号维持时间大于90ns
 //   Spi_Deselect();
 //   asm(" RPT #75 || NOP"); //片选信号不使能大于100ns

//	DELAY_US(5000L);
}


// 读出数据区 1Byte
Uint16 Eeprom_ReadByte (Uint16 address)
{
   Uint16 data = 0;   
 //   Spi_Select();
//    asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
 //   Spi_DataSend(FRAM_READ);  // 读数据存储区
 //   Spi_DataSend((address & 0xff00)>>8);
  //  Spi_DataSend((address & 0x00FF));
 //   data = Spi_DataRecv();
//	asm(" RPT #37 || NOP");//片选信号维持时间大于90ns
//    Spi_Deselect();
//	asm(" RPT #75 || NOP"); //片选信号不使能大于100ns
   return ( data );       
}


//连续写一个字 中间无延时
void Eeprom_WriteWord_Continue(Uint16 address,Uint16 data)
{
    Uint16  i = 0;
	if(address%2 != 0) // 偶地址对齐
	{
		address = address - 1;
	}

 //   Eeprom_Wren() ; // 写使能
//    Spi_Select();
  //  asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
 //   Spi_DataSend(FRAM_WRITE); // 写数据存储区
//	Spi_DataSend(((address) & 0xff00) >>8 );//写入FRAM的首地址 注意此地址最好是偶数
//	Spi_DataSend(((address) & 0x00FF));

	for(i=0;i<2;i++)
	{
	    if(i%2==0)
	    {
	//       Spi_DataSend(data&0x00ff);  //低地址位
		}
		else
		{
//			Spi_DataSend(data>>8);  //高地址位
		}
	}
	//asm(" RPT #37 || NOP");//片选信号维持时间大于90ns
   // Spi_Deselect();
  //  asm(" RPT #75 || NOP"); //片选信号不使能大于100ns

//	DELAY_US(4000L);  //写操作延迟
}


// 读出数据区 1Word
Uint16 Eeprom_ReadWord_Continue(Uint16 address)
{
   	Uint16 data=0,i = 0;

	if(address%2 != 0) // 偶地址对齐
	{
		address = address - 1;
	}
 //   Spi_Select();//片选使能
//	asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
 //   Spi_DataSend(FRAM_READ);  // 读数据存储区
 //   Spi_DataSend((address & 0xff00)>>8);
 //   Spi_DataSend((address & 0x00FF));
	for(i=0;i<2;i++)
	{
	    if(i%2==0)
	    {
	 //      data = (Spi_DataRecv())&0x00ff;  //低地址位

		}
		else
		{
	//		data |=( Spi_DataRecv())<<8;//高地址位
		}
	}
//	asm(" RPT #37 || NOP");//片选信号维持时间大于90ns
 //   Spi_Deselect();
//	asm(" RPT #75 || NOP");//片选信号不使能大于100ns
   return ( data );       
}


// 连续写字到数据缓存区
//第一参量为eeprom起始地址，第二参量为数据写入的首地址，第三参量为写入的字个数
void Eeprom_WriteWordArray_Continue(Uint16 address, Uint16 *p_array, Uint16 length)
{
    Uint16  i = 0;
	Uint16  j = 0;
	Uint16  page = 0; //总写入页数
	Uint16  first_num = 0; //第一页剩余字节个数
	Uint16  byte_num  = 0; //当前页需要读写的字节个数
	Uint16  start_addr = 0; //起始地址
	int16   temp = 0;
    
	if(address%2 != 0) // 偶地址对齐
	{
		address = address - 1;
	}

	start_addr = address;
	length =length *2; //总字节个数
	
	first_num = 32 - address%32; //第一页剩余的字节个数

	temp = length-first_num;

	if(temp < 0)
	{
		page = 0;
	}else
	{
		page = (length-first_num)>>5;
	}

	
	if(length > (page*32 + first_num))
	{
		page= page+1;
	}

	if(first_num != 0)
	{
		page= page+1;
	}


	for(j=0; j<page; j++)
	{						
		p_array = p_array + byte_num/2;

		if(j != (page-1))
		{
			byte_num = 32 - address%32;
		}else
		{
			byte_num = length+start_addr - address;
		}	
			

	//	Eeprom_Wren() ; // 写使能
//	 	Spi_Select();
	//	asm(" RPT #37 || NOP");//片选信号建立时间大于90ns

//		Spi_DataSend(FRAM_WRITE); // 写数据存储区
	//	Spi_DataSend(((address) & 0xff00) >>8 );//写入FRAM的首地址 注意此地址最好是偶数
//		Spi_DataSend(((address) & 0x00FF));   

		address = address + byte_num;
		for(i=0; i<byte_num; i++)
		{
			if(i%2 == 0)
			{
	//		    Spi_DataSend((*(p_array + i/2))&0x00ff);  //低地址位
			}
			else
			{
	//			Spi_DataSend((*(p_array + i/2))>>8);  //高地址位
			}
		}

	//	asm(" RPT #37 || NOP");//片选信号维持时间大于90ns
	//	Spi_Deselect();
//		asm(" RPT #75 || NOP"); //片选信号不使能大于100ns
		
//		DELAY_US(4000L);  //写操作延迟						
	}		

}



// 连续出数据缓存区  
//第一参量为eeprom起始地址 第二参量为 数据存入的首地址，第三参量为读取的字个数
void Eeprom_ReadWordArray_Continue(Uint16 address, Uint16 * p_array, Uint16 length)
{

    Uint16  i = 0;
	Uint16  j = 0;
	Uint16  page = 0; //总写入页数
	Uint16  first_num = 0; //第一页剩余字节个数
	Uint16  byte_num  = 0; //当前页需要读写的字节个数
	Uint16  start_addr = 0; //起始地址
	int16   temp = 0;
    
	if(address%2 != 0) // 偶地址对齐
	{
		address = address - 1;
	}

	start_addr = address;
	length =length *2; //总字节个数
	
	first_num = 32 - address%32; //第一页剩余的字节个数

	temp = length-first_num;
	if(temp<0 )
	{
		page = 0;
	}else
	{
		page = (length-first_num)>>5;
	}


	if(length > (page*32 + first_num))
	{
		page= page+1;
	}

	if(first_num != 0)
	{
		page= page+1;
	}


	for(j=0; j<page; j++)
	{								
		p_array = p_array + byte_num/2;

		if(j != (page-1))
		{
			byte_num = 32 - address%32;
		}else
		{
			byte_num = length+start_addr - address;
		}

	    // Spi_Select();//片选使能
		// asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
	    // Spi_DataSend(FRAM_READ);  // 读数据存储区
	    // Spi_DataSend((address & 0xff00)>>8);
	    // Spi_DataSend((address & 0x00FF));

		address = address + byte_num;
		
		for(i=0;i<byte_num;i++)
		{
		    if(i%2==0)
		    {
		    //    *(p_array + i/2) = (Spi_DataRecv())&0x00ff;  //低地址位
			}
			else
			{
				// (*(p_array + i/2)) |=( Spi_DataRecv())<<8;//高地址位
			}
		}

		// asm(" RPT #37 || NOP");//片选信号维持时间大于90ns
	    // Spi_Deselect();
		// asm(" RPT #75 || NOP");
	}
}


// 连续写字到数据缓存区  
//第一参量为eeprom起始地址 第二参量为 数据存入的首地址，第三参量为读取的字节个数
void Eeprom_ReadByteArray_Continue(Uint16 address, Uint16 * p_array, Uint16 length)
{

    Uint16  i = 0;
	Uint16  j = 0;
	Uint16  page = 0; //总写入页数
	Uint16  first_num = 0; //第一页剩余字节个数
	Uint16  byte_num  = 0; //当前页需要读写的字节个数
	Uint16  start_addr = 0; //起始地址
	int16   temp = 0;
    
	if(address%2 != 0) // 偶地址对齐
	{
		address = address - 1;
	}

	start_addr = address;
	first_num = 32 - address%32; //第一页剩余的字节个数

	temp = length-first_num;
	if(temp<0 )
	{
		page = 0;
	}else
	{
		page = (length-first_num)>>5;
	}


	if(length > (page*32 + first_num))
	{
		page= page+1;
	}

	if(first_num != 0)
	{
		page= page+1;
	}

	for(j=0; j<page; j++)
	{						
		address = address + byte_num;
		
		if(j != (page-1))
		{
			byte_num = 32 - address%32;
		}else
		{
			byte_num = length+start_addr - address;
		}

	    // Spi_Select();//片选使能
		// asm(" RPT #37 || NOP");//片选信号建立时间大于90ns
	    // Spi_DataSend(FRAM_READ);  // 读存储区
	    // Spi_DataSend((address & 0xff00)>>8);
	    // Spi_DataSend((address & 0x00FF));

		for(i=0;i<byte_num;i++)
		{
		    // *(p_array + i) = Spi_DataRecv();  //低地址位

		}

		p_array = p_array + byte_num;
		// asm(" RPT #37 || NOP");//片选信号维持时间大于90ns
	    // Spi_Deselect();
		// asm(" RPT #75 || NOP");

	}
}


#endif
