// crk_capture_stop @ 0e5ebc  (46 bytes)

/* Crank/cam capture HW stop: disables crank/cam/GPT2/T0/T7 interrupts & timers, sets standstill
   flags 0xFDD4.6..7, clears CCM7[7:4] and ESFR 0xF184 (S75 094396) */

void crk_capture_stop(void)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = S0EIC;
  S0EIC = uVar2 & 0xffbf;
  uVar2 = T6IC;
  T6IC = uVar2 & 0xffbf;
  uVar2 = S0TIC;
  S0TIC = uVar2 & 0xffbf;
  uVar2 = CC6IC;
  CC6IC = uVar2 & 0xffbf;
  uVar2 = CC15IC;
  CC15IC = uVar2 & 0xffbf;
  uVar2 = T5IC;
  T5IC = uVar2 & 0xffbf;
  uVar2 = T4IC;
  T4IC = uVar2 & 0xffbf;
  uVar2 = T4CON;
  T4CON = uVar2 & 0xffbf;
  uVar2 = T01CON;
  T01CON = uVar2 & 0xffbf;
  uVar2 = T78CON;
  T78CON = uVar2 & 0xffbf;
  uVar2 = v_crk_sync_flags;
  v_crk_sync_flags = uVar2 | 0x80;
  uVar2 = v_crk_sync_flags;
  v_crk_sync_flags = uVar2 | 0x40;
  sVar1 = DAT_00f99a;
  DAT_00f99a = sVar1 + 1;
  uVar2 = CCM7;
  CCM7 = uVar2 | 0xf0;
  CC6IC = 0;
  return;
}


/* ---- disassembly ----
0e5ebc  extr #0x1
0e5ebe  bclr 0xff70.0x6
0e5ec0  bclr 0xff68.0x6
0e5ec2  extr #0x1
0e5ec4  bclr 0xff6c.0x6
0e5ec6  extr #0x1
0e5ec8  bclr 0xff84.0x6
0e5eca  bclr 0xff96.0x6
0e5ecc  bclr 0xff66.0x6
0e5ece  bclr 0xff64.0x6
0e5ed0  bclr 0xff44.0x6
0e5ed2  bclr 0xff50.0x6
0e5ed4  bclr 0xff20.0x6
0e5ed6  bset 0xfdd4.0x7
0e5ed8  bset 0xfdd4.0x6
0e5eda  sub 0xf99a,0xff1e
0e5ede  bfldl 0xff28,#0x0,#0xf0
0e5ee2  extr #0x1
0e5ee4  mov 0xff84,#0x0
0e5ee8  rets
*/
