// lib_mul_u16_shr8_sat @ 0a4b02  (24 bytes)

/* u16 a * u16 b >> 8, clamp 0xFFFF */

undefined2 lib_mul_u16_shr8_sat(ushort param_1,ushort param_2)

{
  if ((char)((uint)param_1 * (uint)param_2 >> 0x18) != '\0') {
    return 0xffff;
  }
  return CONCAT11((char)((uint)param_1 * (uint)param_2 >> 0x10),DAT_00fe0f);
}


/* ---- disassembly ----
0a4b02  mulu r12,r13
0a4b04  mov r4,0xfe0c
0a4b08  movb RH4,RH4
0a4b0a  jmpr cc_NE,0x0a4b14
0a4b0c  movb RH4,RL4
0a4b0e  movb RL4,0xfe0f
0a4b12  rets
0a4b14  LAB_0a4b14: mov r4,#0xffff
0a4b18  rets
*/
