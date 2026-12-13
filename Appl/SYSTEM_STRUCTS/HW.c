#include "HW.h"



void HW_Init(void)
{
    u16 i;  
    u8 *p = (u8*)&HW;
    for (i = 0; i < sizeof(HW); i++) 
    {				
        p[i] = 0;                    
    }
}
