// lib_add_u8_s8_sat_s8 @ 0a4256  (26 bytes)

/* u8 a + s8 b -> s8, clamp high to 127 (low cannot overflow) */

short lib_add_u8_s8_sat_s8(ushort param_1,char param_2)

{
  short sVar1;
  
  sVar1 = (param_1 & 0xff) + (short)param_2;
  if (0x7f < sVar1) {
    return 0x7f;
  }
  return sVar1;
}


/* ---- disassembly ----
0a4256  mov r4,r12
0a4258  movbz r12,RL4
0a425a  mov r4,r13
0a425c  movbs r13,RL4
0a425e  add r12,r13
0a4260  cmp r12,#0x7f
0a4264  jmpr cc_SGT,0x0a426a
0a4266  mov r4,r12
0a4268  rets
0a426a  LAB_0a426a: movb RL4,#0x7f
0a426e  rets
*/
