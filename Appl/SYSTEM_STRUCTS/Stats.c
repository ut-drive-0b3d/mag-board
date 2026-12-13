#include "Stats.h"

void Stats_Init(void)
{
    u16 i;  
    u8 *p = (u8*)&Stats;
    for (i = 0; i < sizeof(Stats); i++) 
    {				
        p[i] = 0;                    
    }
}
