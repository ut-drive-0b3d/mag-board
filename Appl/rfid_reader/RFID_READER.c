#include "basetypes.h"
#include "RFID_READER.h"
#include "dig_in.h"
#include "system.h"

// *****************************************************************************

#define RFID_READER_TIME_BASE             1 // 1ms
extern UART_HandleTypeDef huart6;


__IO u32 err_counter = 0;

#define _RX_TIMEOUT      100 / RFID_READER_TIME_BASE //  100ms
#define _TAG_TIMEOUT    2000 / RFID_READER_TIME_BASE // 2000ms

// *****************************************************************************

static u16 _rx_timeout    = 0;
static u16 _tag_timeout   = 0;
static u8  _rx_pos        = 0;

#define B_SIZE   20
static u8 _b[B_SIZE];

// *****************************************************************************

__IO u8 _rfid_reader_uart_rx_byte;
t_RFID_READER_Status RFID_READER_Status;

// *****************************************************************************

// stringa di 1 solo byte
static u8 _sbyte_to_u8(u8 *b)
{
  u8 val = *b;
  if ((val >= '0') && (val <= '9')) 
  {
    val = val - '0';
  } 
  else if ((val >= 'A') && (val <= 'F')) 
  {
    val = 10 + val - 'A';
  }
  return val;
}

// stringa di 2 bytes
static u8 _sbytes_to_u8(u8 *b)
{
  u8 v0 = _sbyte_to_u8(&b[0]);
  u8 v1 = _sbyte_to_u8(&b[1]);
  u8 n = (u8)(v1 | (v0 << 4));
  return n;
}

u8 Process_ID12_Message(u8 *b, t_RFID_READER_Status *p_status)
{
  u8 s[RFID_READER_TAG_SIZE], i, j = 1, c_calc = 0, c_read;
  for (i = 0; i < RFID_READER_TAG_SIZE; i++)
  {
    s[i] = _sbytes_to_u8(&b[j]);
    j += 2;
    c_calc ^= s[i];
  }
  c_read = _sbytes_to_u8(&b[j]);
  if (c_read != c_calc) return 0;
  // dato valido
  for (i = 0; i < RFID_READER_TAG_SIZE; i++) p_status->Tag[i] = s[i];  
  // setto il flag di tag valido
  p_status->TagValid = 1;
  return 1;
}

#define ID12_MSG_LEN 16
static void _rx_byte(u8 b)
{
  if (!_rx_timeout) 
	{
		if (_rx_pos != 0)
			err_counter++;
		_rx_pos = 0;
	}
  
  _rx_timeout = _RX_TIMEOUT;
  
  _b[_rx_pos++] = b;
  
  if (_rx_pos == 1)
  {
    if (_b[0] != 0x02)
		{
			err_counter++;
      _rx_pos = 0;
		}
  }
  else if (_rx_pos >= ID12_MSG_LEN)
  {
    if ((_b[13] == 0x0D) &&
        (_b[14] == 0x0A) &&
        (_b[15] == 0x03))
    {
      if (Process_ID12_Message(&_b[0], &RFID_READER_Status))
      {
        // setto il timeout
        _tag_timeout = _TAG_TIMEOUT;
      }
      else
      {
			  err_counter++;
      }
    }
		else
		{
			err_counter++;
		}
    _rx_pos = 0;    
  }
}

// *****************************************************************************

u8 RFID_READER_IsTagValid(void)
{
  return RFID_READER_Status.TagValid;
}

u8 RFID_READER_IsTagInRange(void)
{
  return RFID_READER_Status.TagInRange;
}

void RFID_READER_CopyTagTo(u8 *tag)
{
  u8 i;
  for (i = 0; i < RFID_READER_TAG_SIZE; i++) 
    tag[i] = RFID_READER_Status.Tag[i];  
}

void RFID_READER_Init(void)
{
	u8 i;
	
  _rx_timeout = 0;
  _tag_timeout = 0;
  
  _rx_pos = 0;  
  
	for (i = 0; i < RFID_READER_TAG_SIZE; i++) 
    RFID_READER_Status.Tag[i] = 0;
	
	RFID_READER_Status.TagValid = 0;
	RFID_READER_Status.TagInRange = 0;	   
  
  HAL_UART_Receive_IT(&huart6, (u8*)&_rfid_reader_uart_rx_byte, 1);
}

void RFID_READER_Task1ms(void)
{
  if (_rx_timeout) _rx_timeout--;
  
	if (_tag_timeout) 
	{
		_tag_timeout--;
	}
	else
	{
		RFID_READER_Status.TagValid = 0;
	}
  
  RFID_READER_Status.TagInRange = DIG_IN_IsTriggered(DIG_IN__TAG_IN_RANGE);
}

// *****************************************************************************

void RFID_READER_TxCompleted_IT(void)
{
}

void RFID_READER_RxCompleted_IT(void)  
{  
  _rx_byte(_rfid_reader_uart_rx_byte);
  HAL_UART_Receive_IT(&huart6, (u8*)&_rfid_reader_uart_rx_byte, 1);  
}

void RFID_READER_Error_IT(void)
{
  // se si verifica un errore, chiamare Abort_IT
  // solo quando la callback parte allora posso far ripartire la ricezione
    
  _rx_pos = 0;  
  
  HAL_UART_Abort_IT(&huart6);  
}

void RFID_READER_Abort_IT(void)
{
  HAL_UART_Receive_IT(&huart6, (u8*)&_rfid_reader_uart_rx_byte, 1);      
}
