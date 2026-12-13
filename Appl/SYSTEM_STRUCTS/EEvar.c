#include "EEvar.h"
#include "SYSTEM_DATA.h"
#include "eeprom.h"
#include "utils.h"
#include "Checksum16.h"

t_EEvar EEvar __attribute__((section("ee_data")));

// ********************************************************

/* Virtual address defined by the user: 0xFFFF value is prohibited */
u16 EE_VirtualAddr[EE_VIRTUAL_ADDR_NUM];

static void _addr_init(void)
{
  u16 i;
  for (i = 0; i < EE_VIRTUAL_ADDR_NUM; i++) 
    EE_VirtualAddr[i] = i;  
}

// ********************************************************

typedef struct {
	u8 *p;
	u16 rev;
	u16 len;	
	void (*f_init)(void);
} t_EE_Item, *P_EE_Item;

const t_EE_Item EE_Items[] = {
	{ (u8*)&EEvar.SYSee, 	SYS_EE_REV,  sizeof(t_SYS_EE), 	SYS_EE_Init		},	
	{ (u8*)&EEvar.MAGee, 	MAG_EE_REV,  sizeof(t_MAG_EE), 	MAG_EE_Init 	},
	{ (u8*)&EEvar.POSXee, POSX_EE_REV, sizeof(t_POSX_EE), POSX_EE_Init 	},
};

__IO const u16 EE_Item_Size 	= sizeof(t_EE_Item);
__IO const u16 EE_Items_Size 	= sizeof(EE_Items);
__IO const u16 EE_Items_NUM 	= sizeof(EE_Items) / sizeof(t_EE_Item);

// ***

static void _ee_items_init(void)
{
	u16 i;
	for (i = 0; i < EE_Items_NUM; i++)
	{
		P_EE_Item item = (P_EE_Item)&EE_Items[i];		
		if (item->f_init != 0)
			item->f_init();		
	}	
}

static u8 _ee_item_check(__IO P_EE_Item item, __IO P_CTRL_EE ctrl)
{
	if (item->rev != ctrl->s_rev) return 0;
	if (item->len != ctrl->s_len) return 0;
	if (!Checksum16_VerifyBuffer((u8*)ctrl, sizeof(t_CTRL_EE))) return 0; 			// controllo il crc del record di controllo
	if (Checksum16_Calculate(item->p, item->len) != ctrl->s_crc) return 0; 	// controllo il crc dei dati
	return 1;
}

static void _ee_items_check(void) 
{
  u16 i; 
	for (i = 0; i < EE_Items_NUM; i++)
	{
		__IO P_EE_Item item = (P_EE_Item)&EE_Items[i];
		__IO P_CTRL_EE ctrl = (P_CTRL_EE)(item->p + item->len);
		if (!_ee_item_check(item, ctrl))
		{
			// rimetto a zero
			struct_to_zero(item->p, item->len);
			// se disponibile chiamo la f per rifare l'init
			if (item->f_init != 0)
				item->f_init();
		}
	}
}

// ***

static void _var_load(void)
{
  u8 *p = (u8*)&EEvar;
  u16 i = 0;
  
  while (i < EE_VAR_NUM)
  {
    u16 v, ret;
    ret = EE_ReadVariable(i, &v);
    if (!ret)
      write_u16_le(p + i, v);
    i += 2;
  }  
}

static void _var_checks(void)
{
  EEvar.SerialNumber[SERIAL_NUMBER_SIZE-1] = 0;
}

void EEvar_Init(void)
{    
  if ((EE_VAR_NUM % 4) != 0) 
  {
    // numero di byte occupati non multiplo di 4 !!!
    // non va bene
    while (1);      
  }  
  _addr_init();
  struct_to_zero((u8*)&EEvar, sizeof(EEvar));
  _ee_items_init();	
  HAL_FLASH_Unlock(); /* Unlock the Flash Program Erase controller */  
  EE_Init(); /* EEPROM Init */
  _var_load();  
  HAL_FLASH_Lock();
  _var_checks();
  _ee_items_check();
}

// ***

static void _ee_items_update(void) 
{
  __IO u16 i; 
	for (i = 0; i < EE_Items_NUM; i++)
	{
		__IO P_EE_Item item = (P_EE_Item)&EE_Items[i];
		__IO P_CTRL_EE ctrl = (P_CTRL_EE)(item->p + item->len);
		
		ctrl->s_rev = item->rev;
		ctrl->s_len = item->len;
		ctrl->s_crc = Checksum16_Calculate(item->p, item->len);
		Checksum16_Append((u8*)ctrl, sizeof(t_CTRL_EE) - 2);	
	}
}

// ***

void EEvar_Save(void)
{
  u8 *p = (u8*)&EEvar;
  u16 i = 0;
  __IO u16 v, v_read, ret, write;
  
  HAL_FLASH_Unlock();
  
	_ee_items_update();
	
  while (i < EE_VAR_NUM)
  {
    write = 1;
    v = read_u16_le(p + i);
    ret = EE_ReadVariable(i, (u16*)&v_read);
    if (!ret && (v_read == v)) write = 0; // var in eeprom uguale a quella da salvare
    if (write)
      ret = EE_WriteVariable(i, v);
    i += 2;
  }  
  
  HAL_FLASH_Lock();
}
