#include "dig_out_conf.h"
#include "dig_out_types.h"
#include "system.h"

const t_DIG_OUT_GPIO DIG_OUT_GPIO[_DIG_OUT_COUNT_] = {

	{ GPIOA, 			GPIO_PIN_1,	  0, 1}, 
	{ PORT_NULL,	0,  				 	0, 0},
	{ PORT_NULL,	0,  				 	0, 0},
	{ PORT_NULL,	0,  				 	0, 0},
	  
};

void DIG_OUT_CLK(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();	
}
