#include "MAIN_COMM.h"
#include "MAIN_COMM_User.h"
#include "Checksum32.h"
#include "usart.h"
#include "utils.h"

#define MAX_PAYLOAD      1024
#define FRAME_OVERHEAD   (MAIN_COMM_HEADER_SIZE + sizeof(u32))
#define RX_BYTE_TIMEOUT  100 // ms

typedef struct {
  u32 Tx;
  u32 Rx;
  u32 CrcErrors;
  u32 UartError;
} t_MainCommCounters;

__IO t_MainCommCounters MainCommCounters;

static u8 frame[MAX_PAYLOAD + FRAME_OVERHEAD] __attribute__((aligned(4)));
static u8 rx_byte;
static volatile u16 rx_timeout;
static volatile u16 rx_length;
static volatile u16 rx_pos;
static volatile u16 tx_length;
static volatile u8 tx_pending;
static volatile u8 rx_complete;

static void reset_rx(void)
{
  rx_length = 0;
  rx_pos = 0;
}

static void reset_tx(void)
{
  tx_pending = 0;
  tx_length = 0;
}

static void start_rx(void)
{
  HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
}

static void set_tx_mode(GPIO_PinState state)
{
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, state);
}

void MAIN_COMM_Init(void)
{
  reset_rx();
  reset_tx();
  rx_complete = 0;
  rx_timeout = 0;
  MAIN_COMM_User_Init();
  set_tx_mode(GPIO_PIN_RESET);
  start_rx();
}

void MAIN_COMM_TaskMain(void)
{
  if (!rx_complete)
    return;

  if (Checksum32_VerifyBuffer(frame, rx_length))
  {
    if (MAIN_COMM_User_MessageReceived(frame))
    {
      u16 data_len = read_u16_le(frame) + MAIN_COMM_HEADER_SIZE;
      Checksum32_Append(frame, data_len);
      tx_length = data_len + sizeof(u32);
      tx_pending = 1;
    }
    MainCommCounters.Rx++;
  }
  else
  {
    MainCommCounters.CrcErrors++;
  }

  reset_rx();
  rx_complete = 0;
}

static void receive_byte(u8 byte)
{
  // The buffer belongs to TaskMain or UART TX until the current frame is handled.
  if (rx_complete || tx_length)
    return;

  if (!rx_timeout)
    reset_rx();
  rx_timeout = RX_BYTE_TIMEOUT;

  frame[rx_pos++] = byte;
  if (rx_pos == sizeof(u16))
  {
    u16 payload_len = read_u16_le(frame);
    if (payload_len > MAX_PAYLOAD)
      reset_rx();
    else
      rx_length = payload_len + FRAME_OVERHEAD;
  }
  else if (rx_pos == rx_length)
  {
    rx_complete = 1;
  }
}

void MAIN_COMM_Task1ms(void)
{
  if (rx_timeout)
    rx_timeout--;

  if (tx_pending)
  {
    tx_pending = 0;
    set_tx_mode(GPIO_PIN_SET);
    HAL_UART_Transmit_IT(&huart1, frame, tx_length);
  }

  MAIN_COMM_User_Task1ms();
}

void MAIN_COMM_RxCompleted_IT(void)
{
  receive_byte(rx_byte);
  start_rx();
}

void MAIN_COMM_TxCompleted_IT(void)
{
  set_tx_mode(GPIO_PIN_RESET);
  MainCommCounters.Tx++;
  reset_tx();
}

void MAIN_COMM_Error_IT(void)
{
  MainCommCounters.UartError++;
  if (!rx_complete)
    reset_rx();
  reset_tx();
  HAL_UART_Abort_IT(&huart1);
}

void MAIN_COMM_Abort_IT(void)
{
  set_tx_mode(GPIO_PIN_RESET);
  start_rx();
}
