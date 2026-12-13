#include "dig_in_conf.h"
#include "dig_in_types.h"
#include "system.h"

/**************************************************************************************************

default_level: � lo stato di default dell'ingresso digitale.                             
  Se c'� collegato un pulsante normalmente aperto che chiude a GND allora il default � HIGH e
  il debounce counter inizia a contare se il circuito si chiude (se l'ingresso diventa LOW).
  Un bumper � normalmente chiuso, quindi il default � LOW e
  il debounce counter inizia a contare se il circuito si apre (se l'ingresso diventa HIGH)

button_manager: mi dice se la macchina a stati "stato pulsanti" � abilitata.
  Questa macchina a stati in genere va abilitata con i pulsanti e serve per determinare se
  - il pulsante � stato premuto (premuto per almeno 100ms e poi rilasciato);
  - il pulsante � stato premuto a lungo (premuto per almeno 2 secondi).
  Funziona solo per default_level = HIGH.
  
**************************************************************************************************/

const t_DIG_IN_GPIO DIG_IN_GPIO[_DIG_IN_COUNT_] = {
	
	{ GPIOA, 			GPIO_PIN_5,  	GPIO_NOPULL, DEFAULT_DEBOUNCE_TIME, LEVEL__HIGH, ON},      
	{ GPIOA, 			GPIO_PIN_4, 	GPIO_NOPULL, DEFAULT_DEBOUNCE_TIME, LEVEL__HIGH, ON},       
	{ GPIOB, 			GPIO_PIN_10, 	GPIO_NOPULL, DEFAULT_DEBOUNCE_TIME, LEVEL__HIGH, ON},  
	{ GPIOB, 			GPIO_PIN_15, 	GPIO_NOPULL, DEFAULT_DEBOUNCE_TIME, LEVEL__LOW,  ON},  	
};

void DIG_IN_CLK(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();    
}
