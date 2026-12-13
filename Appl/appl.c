#include "appl.h"
#include "Stats.h"
#include "SYSTEM_STRUCTS.h"
#include "system.h"
#include "mag.h"
#include "EEvar.h"
#include "leds.h"
#include "dig_out.h"
#include "dig_in.h"
#include "buzzer.h"
#include "analog_input.h"
#include "MAIN_COMM.h"
#include "RFID_READER.h"

// ************************************************************
 
static u16 _timer1 = 0;

// ************************************************************
// ************************************************************
// ************************************************************

void APPL_Init(void)
{
  SYSTEM_STRUCTS_Init();
  System_Init();
  
  // **********************************************************
  
  // importante il delay iniziale
  // in questo caso circa 1.5 secondi --> proviamo con 0.5 secondi
  // se alimento solo la discovery non ho problemi
  // se alimento tutto capitava che perdava i dati in eeprom !!!  
  HAL_Delay(500);
  
  __disable_irq();
	EEvar_Init();
  __enable_irq();
  
  // **********************************************************
  
  DIG_OUT_Init();
 	DIG_IN_Init();

  BUZZER_Init();
  LEDS_Init();
  
  MAG_Init();
	POSX_Init();
	ANALOG_INPUT_Init();
  
  RFID_READER_Init();
  
  MAIN_COMM_Init();
   
  LEDS_SetMode(LDC__LED1, LDM__ON);  
  BUZZER_SetMode_ON();
  
  _timer1 = 500;  
}

// ************************************************************
// ************************************************************
// ************************************************************

void APPL_TaskMain(void)
{
  Stats.TaskMainCounter++;
  
  if (!_timer1)
  {
    _timer1 = 0xffff;
          
    LEDS_SetMode(LDC__LED1, LDM__OFF);    
    BUZZER_SetMode_OFF();
  }
  else if (_timer1 == 0xffff)
  {		
    if (POSXvar.Status.Outrange)
    {
      LEDS_SetMode(LDC__LED1, LDM__FAST_BLINK);				
    }
    else if (POSXvar.Status.OutrangeTime > 0)
		{
			LEDS_SetMode(LDC__LED1, LDM__OFF);				
		}
		else
    {
      LEDS_SetMode(LDC__LED1, LDM__ON);				
    }    
    if (RFID_READER_IsTagValid())
    {
      BUZZER_SetMode_ON();
    }
    else
    {
      BUZZER_SetMode_OFF();
    }
  }
  
  System_TaskMain();
  
  DIG_OUT_TaskMain();
	DIG_IN_TaskMain();

  ANALOG_INPUT_TaskMain();
  
  MAIN_COMM_TaskMain();
    
  // **********************************************************

  if (System_GET___SaveEE_Flag())
  {
    System_CLEAR_SaveEE_Flag();
    
    // salvo i dati in eeprom
    __disable_irq();
    EEvar_Save();  
    __enable_irq();  

    BUZZER_SetMode_ON();
    _timer1 = 500;
  }
  
  // **********************************************************
  
  if (System_GET___ResetCpu_Flag())
  {
    System_CLEAR_ResetCpu_Flag();
    
    System_Reset();
  }
}

// ************************************************************
// ************************************************************
// ************************************************************

static u8 _task_fast = 0;
#define TIMER_MAIN_EXEC_RELOAD 500

void APPL_Task1ms(void)
{
  static u16 m1000 = 0;
  static u16 m100 = 0;
  static u16 m4 = 0;
	
  static u32 d_sum = 0;
  static u32 prev_task_main_counter = 0;	
	static u16 timer_main_exec = TIMER_MAIN_EXEC_RELOAD;
	  
  if (_task_fast) 
  {
    Stats.SysTickReentering++;
    return;
  }
  _task_fast = 1;	
	
  // **********************************************************
  	
	d_sum += (Stats.TaskMainCounter - prev_task_main_counter);
	if (timer_main_exec) timer_main_exec--;
	else
	{
		timer_main_exec = TIMER_MAIN_EXEC_RELOAD;
		Stats.TaskMainExecEvery1ms = d_sum / TIMER_MAIN_EXEC_RELOAD;
		d_sum = 0;
	}
	prev_task_main_counter = Stats.TaskMainCounter;
	
  // **********************************************************
  
  if (_timer1 && (_timer1 != 0xffff)) _timer1--;
  
	Stats.TaskFastCounter++;
		
  DIG_OUT_Task1ms();
	DIG_IN_Task1ms();
	
  BUZZER_Task1ms();
  LEDS_Task1ms();

  MAG_Task1ms();
	POSX_Task1ms();
	ANALOG_INPUT_Task1ms();
  
  RFID_READER_Task1ms();
	
  MAIN_COMM_Task1ms();
	
	//LASERSCAN_Task1ms();
  
  // **********************************************************
  
	if (++m4 >= 4)
  {
    m4 = 0;
		// task 4ms
  }
  if (++m100 >= 100)
  {
    m100 = 0;
    // task 100ms
  }
	if (++m1000 >= 1000)
  {		
    m1000 = 0;
		// task 1s
		Stats.UpTime++;    
  }
	
  // **********************************************************
	
  _task_fast = 0;
} 

// ************************************************************
// ************************************************************
// ************************************************************

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *UartHandle)
{	
	if (UartHandle->Instance==USART1)
  { 
		MAIN_COMM_TxCompleted_IT();
	}
	else if (UartHandle->Instance==USART6)
  {
		RFID_READER_TxCompleted_IT();
	}	
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *UartHandle)
{
	if (UartHandle->Instance==USART1)
  {
		MAIN_COMM_RxCompleted_IT();
	}
	else if (UartHandle->Instance==USART6)
  {
    RFID_READER_RxCompleted_IT();
	}	
}
void HAL_UART_ErrorCallback(UART_HandleTypeDef *UartHandle)
{
	if (UartHandle->Instance==USART1)
  {
		MAIN_COMM_Error_IT();
	}
	else if (UartHandle->Instance==USART6)
  {
		RFID_READER_Error_IT();
	}	
}

void HAL_UART_AbortCpltCallback(UART_HandleTypeDef *UartHandle)
{
  if (UartHandle->Instance==USART1)
  {
    MAIN_COMM_Abort_IT();    
  }
  else if (UartHandle->Instance==USART6)
  {
    RFID_READER_Abort_IT();    
  }
}
