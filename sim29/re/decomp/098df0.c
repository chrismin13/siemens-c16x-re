// lib_mul_u16_shr8_sat @ 098df0  (24 bytes)

/* u16 a * u16 b >> 8, clamp 0xFFFF */

undefined2 lib_mul_u16_shr8_sat(ushort param_1,ushort param_2)

{
  undefined1 uVar1;
  
  if ((char)((uint)param_1 * (uint)param_2 >> 0x18) != '\0') {
    return 0xffff;
  }
  uVar1 = DAT_00fe0f;
  return CONCAT11((char)((uint)param_1 * (uint)param_2 >> 0x10),uVar1);
}


/* ---- disassembly ----
098df0  mulu r12,r13
098df2  mov r4,0xfe0c
098df6  movb RH4,RH4
098df8  jmpr cc_NE,0x098e02
098dfa  movb RH4,RL4
098dfc  movb RL4,0xfe0f
098e00  rets
098e02  LAB_098e02: mov r4,#0xffff
098e06  rets
*/
