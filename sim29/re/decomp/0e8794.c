// sys_tick_init @ 0e8794  (30 bytes)

/* Start 1 ms hardware tick: ESFR CC26IC (0xF174)=0x5B (ILVL 6, GLVL 3), CCM6[11:8]=0xD (compare
   mode 5 on T8), CC26=T1+0x177 (375 ticks = exact 1.000 ms @ 375 kHz), v_tick_div5 (0xF4F6)=5 (S75
   096538) */

void sys_tick_init(void)

{
  short sVar1;
  ushort uVar2;
  
  SSCRIC = 0x5b;
  uVar2 = CCM6;
  CCM6 = uVar2 & 0xf0ff | 0xd00;
  sVar1 = T1;
  CC26 = sVar1 + 0x177;
  v_tick_div5 = 5;
  return;
}


/* ---- disassembly ----
0e8794  extr #0x1
0e8796  mov 0xff74,#0x5b
0e879a  bfldh 0xff26,#0xf,#0xd
0e879e  mov r4,0xfe52
0e87a2  add r4,#0x177
0e87a6  mov 0xfe74,r4
0e87aa  movb RL4,#0x5
0e87ac  movb 0xf4f6,RL4
0e87b0  rets
*/
