
/****************************************************************************************************
* Copyright(c) 2025 Shenzhen AnniuSmart Innovation CO., LTD. All right reserved. * History Information
| Author	| 	 Date	   |   Version	|				Description						|
|-----------|--------------|------------|-----------------------------------------------|
| bin.chen  | 2025/10/17   |	V1.0	|				CRC16							|
|-----------|--------------|------------|-----------------------------------------------|
| bin.chen 	| 2025/		   |	V1.1	|	Add CRC16 high byte and low byte judgment	|
****************************************************************************************************/
#include <stdio.h>											//CRC16校验
#include <stdlib.h>
#include <string.h> 

#pragma warning(once: C4098 C4083)

#define ISHORL 1


unsigned char Reverse8(unsigned char Data)					// 8位反转函数
{
    unsigned char Value = 0;
	int i = 0;

    for (i = 0; i < 8; i++) 
	{
        Value = (Value << 1) | (Data & 1);
        Data >>= 1;
    }

    return Value;
}


unsigned short Reverse16(unsigned short Data)				// 16位反转函数
{
	unsigned char Value = 0;
	int i = 0;

    for (i = 0; i < 16; i++) 
	{
        Value = (Value << 1) | (Data & 1);
        Data >>= 1;
    }

    return Value;
}

unsigned short CRC16(const unsigned char* pData, int Length) 
{
	unsigned short CRC = 0xFFFF;
	int i=0, j=0;

	for(i=0; i<Length; i++)
	{
		#if ISHORL	//低位优先

			CRC ^= Reverse8(pData[i]);

			for(j=0; j<8; j++)					//1个字节8个BIT位
			{
				if(CRC & 0x0001)
				{
					CRC	= (CRC >> 1)^0xA001;	// 右移一位并异或生成多项式
				}
				else
				{
					CRC >>= 1;
				}
			}

		#else //高位优先

			CRC ^= (unsigned short)(pData[i] << 8);

			for(j=0; j<8; j++)					//1个字节8个BIT位
			{
				if(CRC & 0x8000)
				{
					CRC	= (CRC << 1)^0x8005;	// 右移一位并异或生成多项式
				}
				else
				{
					CRC <<= 1;
				}
			}
		#endif
	}

	return CRC;
}


int main(void)
{
	unsigned char Arr[] = {0x12, 0x34, 0x56, 0x78};
	int Length = sizeof(Arr)/sizeof(Arr[0]);
	unsigned short Result =	CRC16(Arr, Length);

	printf("CRC16: 0x%04X \n", Result);

	return 0;
}