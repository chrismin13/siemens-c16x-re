// lib_sub_s8_u8_sat_s8 @ 0a4dec  (26 bytes)

/* s8 a - u8 b -> s8, clamp low -128 */

short lib_sub_s8_u8_sat_s8(char param_1,ushort param_2)

{
  short sVar1;
  
  sVar1 = (short)param_1 - (param_2 & 0xff);
  if (sVar1 < -0x80) {
    return 0x80;
  }
  return sVar1;
}


/* ---- disassembly ----
0a4dec  mov r4,r12
0a4dee  movbs r12,RL4
0a4df0  mov r4,r13
0a4df2  movbz r13,RL4
0a4df4  sub r12,r13
0a4df6  cmp r12,#0xff80
0a4dfa  jmpr cc_SLT,0x0a4e00
0a4dfc  mov r4,r12
0a4dfe  rets
0a4e00  LAB_0a4e00: movb RL4,#0x80
0a4e04  rets
*/
