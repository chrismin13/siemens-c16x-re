// sys_timer_init @ 0e87b2  (38 bytes)

/* Init T1 & T8 free-running time bases: stops both, clears T1 & ESFR T8, sets T1IC=0x74 & ESFR
   T8IC=0x75, starts both at fcpu/64 (T1I=T8I=3 -> 375 kHz = 2.667 us/tick @ 24 MHz) (S75 096566) */

void sys_timer_init(void)

{
  ushort uVar1;
  
  uVar1 = T01CON;
  T01CON = uVar1 & 0xb0ff;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xb0ff;
  T1 = 0;
  T1 = 0;
  T1IC = 0x74;
  CC2IC = 0x75;
  uVar1 = T01CON;
  T01CON = uVar1 & 0xb0ff | 0x4300;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xb0ff | 0x4300;
  return;
}


/* ---- disassembly ----
0e87b2  bfldh 0xff50,#0x4f,#0x0
0e87b6  bfldh 0xff20,#0x4f,#0x0
0e87ba  mov 0xfe52,#0x0
0e87be  extr #0x1
0e87c0  mov 0xfe52,#0x0
0e87c4  mov 0xff9e,#0x74
0e87c8  extr #0x1
0e87ca  mov 0xff7c,#0x75
0e87ce  bfldh 0xff50,#0x4f,#0x43
0e87d2  bfldh 0xff20,#0x4f,#0x43
0e87d6  rets
*/
