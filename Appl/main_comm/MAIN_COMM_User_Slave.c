#include "MAIN_COMM_User.h"
#include "MAIN_COMM_Info.h"
#include "MAIN_COMM_Status.h"
#include "MAIN_COMM_StatusLegacy.h"
#include "EEvar.h"
#include "utils.h"

#define MAIN_COMM_SLAVE_ADDR 0x01
#define MAG_ZEROS_RESPONSE_SIZE 48 // Payload size of the existing 0x30 command.

#define CMD_STATUS_LEGACY         0x10
#define CMD_STATUS                0x11
#define CMD_INFO                  0x12
#define CMD_GET_VARS_MAG_ZEROS    0x30
#define CMD_MAGS_LEGACY           0x40
#define CMD_UPDATE_OFFSET         0x41
#define CMD_SAVE_PARAMS           0x50
#define CMD_SET_MAG_PARAMS_LEGACY 0x51
#define CMD_SET_USER_CORR_LEGACY  0x52
#define CMD_GET_PARAMS_SYS        0x55
#define CMD_SET_PARAMS_SYS        0x56
#define CMD_GET_PARAMS_POSX       0x57
#define CMD_SET_PARAMS_POSX       0x58
#define CMD_GET_PARAMS_MAG_USER   0x59
#define CMD_SET_PARAMS_MAG_USER   0x5A

typedef struct {
  s16 Zeros[MAG_ZEROS_MUX_NUM];
  u8 _dummy[8];
} t_MAGvarLegacy;

static t_MAGvarLegacy _MAGvarLegacy;

void MAIN_COMM_User_Init(void)
{
  MAIN_COMM_Info_Init();
  MAIN_COMM_Status_Init();
  MAIN_COMM_StatusLegacy_Init();
}

void MAIN_COMM_User_Task1ms(void)
{
  MAIN_COMM_Status_Update();
}

u8 MAIN_COMM_User_MessageReceived(u8 *frame)
{
  if (frame[2] != MAIN_COMM_SLAVE_ADDR)
    return 0;

  u8 *payload = frame + MAIN_COMM_HEADER_SIZE;
  u16 response_len = 0;
  switch (frame[3])
  {
    case CMD_STATUS_LEGACY:
      MAIN_COMM_StatusLegacy_Update();
      response_len = MAIN_COMM_StatusLegacy_GetSize();
      copy_struct(payload, MAIN_COMM_StatusLegacy_GetP(), response_len);
      break;

    case CMD_STATUS:
      response_len = MAIN_COMM_Status_GetSize();
      copy_struct(payload, MAIN_COMM_Status_GetP(), response_len);
      break;

    case CMD_INFO:
      response_len = MAIN_COMM_Info_GetSize();
      copy_struct(payload, MAIN_COMM_Info_GetP(), response_len);
      break;

    case CMD_MAGS_LEGACY:
      for (u16 i = 0; i < MagZerosMuxNum; i++)
        _MAGvarLegacy.Zeros[i] = MAG_GetZero(i);
      response_len = sizeof(_MAGvarLegacy);
      copy_struct(payload, (const u8 *)&_MAGvarLegacy, response_len);
      break;

    case CMD_GET_VARS_MAG_ZEROS:
      response_len = MAG_ZEROS_RESPONSE_SIZE;
      copy_struct(payload, (const u8 *)MAGvar.Zeros, response_len);
      break;

    case CMD_UPDATE_OFFSET:
      MAG_SetUpdateOffsetFlag();
      break;

    case CMD_SAVE_PARAMS:
      System_SET___SaveEE_Flag();
      break;

    case CMD_SET_MAG_PARAMS_LEGACY:
      EEvar.MAGee.User.kFilter.MuxCentral = payload[0];
      EEvar.MAGee.User.kFilter.MuxOuter = payload[1];
      EEvar.POSXee.CalcAreaZeros.Skip1St = payload[2];
      EEvar.POSXee.CalcAreaZeros.SkipEnd = payload[3];
      break;

    case CMD_SET_USER_CORR_LEGACY:
      response_len = MagZerosMuxNum * sizeof(s16);
      copy_struct((u8 *)EEvar.MAGee.User.Offset, payload, response_len);
      break;

    case CMD_GET_PARAMS_SYS:
      response_len = sizeof(EEvar.SYSee);
      copy_struct(payload, (const u8 *)&EEvar.SYSee, response_len);
      break;

    case CMD_SET_PARAMS_SYS:
      copy_struct((u8 *)&EEvar.SYSee, payload, sizeof(EEvar.SYSee));
      break;

    case CMD_GET_PARAMS_POSX:
      response_len = sizeof(EEvar.POSXee);
      copy_struct(payload, (const u8 *)&EEvar.POSXee, response_len);
      break;

    case CMD_SET_PARAMS_POSX:
      copy_struct((u8 *)&EEvar.POSXee, payload, sizeof(EEvar.POSXee));
      break;

    case CMD_GET_PARAMS_MAG_USER:
      response_len = sizeof(EEvar.MAGee.User);
      copy_struct(payload, (const u8 *)&EEvar.MAGee.User, response_len);
      break;

    case CMD_SET_PARAMS_MAG_USER:
      copy_struct((u8 *)&EEvar.MAGee.User, payload, sizeof(EEvar.MAGee.User));
      break;

    default:
      return 0;
  }

  write_u16_le(frame, response_len);
  return 1;
}
