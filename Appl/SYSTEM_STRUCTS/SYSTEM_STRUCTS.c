#include "SYSTEM_STRUCTS.h"
#include "SYSTEM_DATA.h"
#include "Stats.h"
#include "HW.h"
#include "posx.h"

/* The linker orders these sections to keep the system data at fixed RAM addresses. */
t_SYSTEM_DATA SYSTEM_DATA __attribute__((section(".system_structs.1")));
t_Stats Stats __attribute__((section(".system_structs.2")));
t_HW HW __attribute__((section(".system_structs.3")));
t_POSXvar POSXvar __attribute__((section(".system_structs.4")));

void SYSTEM_STRUCTS_Init(void)
{
    SYSTEM_DATA_Init();
    Stats_Init();
    HW_Init();
}
