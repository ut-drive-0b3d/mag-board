#include "posx.h"
#include "utils.h"
#include "system.h"
#include "mag.h"
#include "EEvar.h"

// ************************************************************

static s32 _interpola(s16 y0, s16 y1, s16 x0, s16 x1, s16 x)
{
  s32 dx1, dy1, dx, p0, p1, y;
  dy1 = (s32)y1 - (s32)y0;
  dx1 = (s32)x1 - (s32)x0;
  dx  = (s32)x  - (s32)x0;
  p0  = dy1 * dx;
  p1  = p0 / dx1;
  y = (s32)y0 + p1;
  return y;
}

static void _calc_area(s16 *z, t_PosxArea *a)
{
  s32 sum_center;
  
  // devo interpolare i punti vicini per trovare l'area
  // 2 punti adiacenti li divido in 10 parti
  // la larghezza dell'area sara' moltiplicata per 10
  if (a->i0 == a->i1)
  {
    a->value = z[a->i0] * 20 / 2; // considero il triangolo (i 2 punti ai lati pari a 0)
    a->center = a->i0 * 10;    
  }
  else
  {
    u16 i, j;
    s32 sum;
    // trovo l'area
    sum = z[a->i0];
    for (i = a->i0; i < a->i1; i++)
    {
      s16 y0 = z[i];
      s16 y1 = z[i + 1];
      s16 x0 = i * 10;
      s16 x1 = x0 + 10;
      for (j = 1; j <= 10; j++)
      {
        s16 x = x0 + j;
        s32 y = _interpola(y0, y1, x0, x1, x);
        sum += y;
      }
    }
    a->value = sum;
    // trovo il centro per approssimazione
    sum_center = sum / 2;
    sum = z[a->i0];
    for (i = a->i0; i < a->i1; i++)
    {
      s16 y0 = z[i];
      s16 y1 = z[i + 1];
      s16 x0 = i * 10;
      s16 x1 = x0 + 10;
      for (j = 1; j <= 10; j++)
      {
        s16 x = x0 + j;
        s32 y = _interpola(y0, y1, x0, x1, x);
        s32 d0 = sum   - sum_center;
        s32 d1 = sum+y - sum_center;
        if ((d0 >= 0) && (d1 <= 0))
        {
          if (d0 > -d1) 
          {
            // sono piu' vicino all'attuale x
            a->center = x;
          }
          else
          {
            // ero piu' vicino prima
            a->center = x - 1;
          }        
          return; // TROVATO IL CENTRO -> EXIT
        }
        sum += y;
      }
    }
  }
}

static void _aree_reset(t_PosxArea *aree)
{
  u8 i;
  for (i = 0; i < POSX_AREE_NUM; i++)
  {
    aree[i].value   = 0;
    aree[i].center  = 0;
    aree[i].i0      = 0;
    aree[i].i1      = 0;
  }
}

static void _aree_add(t_PosxArea *aree, t_PosxArea *a)
{
  u8 i, j = 0xff;
  s32 min = INT32_MIN;
  // guardo se ho un pos libera
  for (i = 0; i < POSX_AREE_NUM; i++)
  {
    if (aree[i].value == 0)
    {
      aree[i].value   = a->value;
      aree[i].center  = a->center;
      aree[i].i0      = a->i0;
      aree[i].i1      = a->i1;
      return;
    }
  }
  // non ho trovato un buco vuoto dove inserire la nuova area
  // -> cerco l'area meno importante
  for (i = 0; i < POSX_AREE_NUM; i++)
  {
    if (aree[i].value > min)
    {
      j = i;
      min = aree[i].value;
    }
  }
  // -> inserisco la nuova area al posto della meno importante
  //    solo se la nuova ha "area" minore
  if (j != 0xff)
  {
    if (a->value < aree[j].value)
    {
      aree[j].value   = a->value;
      aree[j].center  = a->center;
      aree[j].i0      = a->i0;
      aree[j].i1      = a->i1;
    }
  }
}

// le ordino in base a center !!!
// (e non in base al valore dell'area)
static void _aree_copy_sorted(t_PosxArea *dst, t_PosxArea *src)
{
  u8 i, j, pos = 0, trovato;
  s32 min;    
  // 
  j = 0;  
  do
  {
    // trovo l'area con center minore
    trovato = 0;
    min = 0x00ffffff;
    for (i = 0; i < POSX_AREE_NUM; i++)
    {
      if (src[i].value != 0)
      {
        trovato = 1;
        if (min > src[i].center)
        {
          min = src[i].center;
          pos = i;
        }
      }
    }
    // ricopio l'area trovata
    if (trovato)
    {
      dst[j].value   = src[pos].value;
      dst[j].center  = src[pos].center;
      dst[j].i0      = src[pos].i0;
      dst[j].i1      = src[pos].i1;
      //
      j++;
      // svalido l'area appena copiata
      src[pos].value = 0;
    }
  }
  while (trovato);
  // annullo le restanti
  for (i = j; i < POSX_AREE_NUM; i++)
  {
    dst[i].value = 0;    
  }
}

// ************************************************************

void POSX_Update(void)
{
  static s16 sortz[MAG_ZEROS_MUX_NUM];
  static s16 zeros[MAG_ZEROS_MUX_NUM];
  static t_PosxArea aree[POSX_AREE_NUM];
  static t_PosxArea a;
  static u16 i;
  static s32 sum;
  static u8 trovato;
    
  // copio l'array, questo per evitare che si modifichino durante la lettura degli ad
  for (i = 0; i < MagZerosMuxNum; i++) 
  {
      sortz[i] = MAG_GetZero(i);
      zeros[i] = sortz[i];
  }
  
  // ordino sortz
  array_s16_sort(sortz, MagZerosMuxNum);
  
  // escludo i primi x (con valore + basso, nel caso specifico) -> su questi potrei averci la banda magnetica
  // escludo anche alcuni elementi anche alla fine ???
  // determino min e max
  POSXvar.Status.ZeroMin = sortz[EEvar.POSXee.CalcMeanZeros.Skip1St];
  POSXvar.Status.ZeroMax = sortz[MagZerosMuxNum - EEvar.POSXee.CalcMeanZeros.SkipEnd - 1];
  
  // calcolo una prima soglia, come media degli elementi nel range fra min e max sopra
  sum = 0;
  for (i = EEvar.POSXee.CalcMeanZeros.Skip1St; i < MagZerosMuxNum - EEvar.POSXee.CalcMeanZeros.SkipEnd; i++)
    sum += (s32)sortz[i];
  POSXvar.Status.ZeroMean = sum / i;
    
	POSXvar.Status.ZeroTh = POSXvar.Status.ZeroMean + EEvar.POSXee.ZeroThOffset;
	
  // resetto l'array locale delle aree
  _aree_reset(aree);
    
  // prendo gli elementi adiacenti sotto soglia per definire e calcolare le aree
  trovato = 0;
  for (i = EEvar.POSXee.CalcAreaZeros.Skip1St; i < MagZerosMuxNum - EEvar.POSXee.CalcAreaZeros.SkipEnd; i++)
  {
    if (zeros[i] < POSXvar.Status.ZeroTh) 
    {
      if (!trovato)
      {
        a.i0 = i;
        trovato = 1;
      }
      a.i1 = i;
    }
    else
    {
      if (trovato)
      {
        trovato = 0;
        // aggiorno array aree
        _calc_area(zeros, &a);
        if (a.value < EEvar.POSXee.AreaValueTh) _aree_add(aree, &a);
      }
    }
  }
  // guardo se avevo trovato l'inizio di un'area e sono arrivato alla fine del for senza collocarla nell'array
  if (trovato)
  {
    trovato = 0;
    // aggiorno array aree
    _calc_area(zeros, &a);
    if (a.value < EEvar.POSXee.AreaValueTh) _aree_add(aree, &a);
  }    
  
  // aggiorno l'array principale
  _aree_copy_sorted(POSXvar.Aree, aree);

  POSXvar.Status.UpdateTimer = POSX_UPDATE_TIMEOUT;
  POSXvar.Status.Updated = 1;
}

// ************************************************************

static u8 _is_outrange(void)
{
  u8 i = 0;
  for (i = 0; i < POSX_AREE_NUM; i++)
    if (POSXvar.Aree[i++].value < EEvar.POSXee.AreaValueTh)
      return 0;
  return 1;
}

// ************************************************************

void POSX_EE_Init(void)
{	
	EEvar.POSXee.CalcMeanZeros.Skip1St    = 16;
	EEvar.POSXee.CalcMeanZeros.SkipEnd    = 4;
	
	EEvar.POSXee.CalcAreaZeros.Skip1St    = 0;
	EEvar.POSXee.CalcAreaZeros.SkipEnd    = 0;
	
	EEvar.POSXee.ZeroThOffset 						= -4;
	EEvar.POSXee.AreaValueTh 							= -100;
	EEvar.POSXee.OutrangeTimeTh						= 500;
}

void POSX_Init(void)
{
  POSXvar.Status.OutrangeTime = 0xffff;
  POSXvar.Status.UpdateTimer = 0;

  POSXvar.Status.Outrange = 1;
  POSXvar.Status.Updated = 0;
}

void POSX_TaskMain(void)
{  
}

void POSX_Task1ms(void)
{
  static u16 m_step1 = 0;
    
  if (++m_step1 >= 100)
  {
    m_step1 = 0;
    // task 100ms
    // ...
  }

  if (POSXvar.Status.UpdateTimer)
  {
    POSXvar.Status.UpdateTimer--;    
  }
  else
  {
    POSXvar.Status.Updated = 0;
  }
   
  if (_is_outrange())
  {
    if (POSXvar.Status.OutrangeTime < 0xffff)
    {
      POSXvar.Status.OutrangeTime++;
    }
    if (POSXvar.Status.OutrangeTime >= EEvar.POSXee.OutrangeTimeTh)
    {
      POSXvar.Status.Outrange = 1;
    }
  }
  else
  {
    POSXvar.Status.OutrangeTime = 0;
    POSXvar.Status.Outrange = 0;    
  }
}

u8 POSX_IsUpdated(void)
{
	return POSXvar.Status.Updated;
}

u8 POSX_IsOutrange(void)
{
	return POSXvar.Status.Outrange;
}

#define _AREA_MAX_VALUE   24576
s16 POSX_GetAreaValue(u16 index)
{
  s32 v;
  if (index >= POSX_AREE_NUM) return 0;
  v = POSXvar.Aree[index].value;
  if (v < -_AREA_MAX_VALUE) return -_AREA_MAX_VALUE;
  if (v >  _AREA_MAX_VALUE) return  _AREA_MAX_VALUE;
  return (s16)v;
}

s16 POSX_GetAreaCenter(u16 index)
{
  if (index >= POSX_AREE_NUM) return 0;
  return POSXvar.Aree[index].center;  
}
