// lib_mul_u8_u16_shr8_sat @ 0a4abc  (20 bytes)

/* u8 a * u16 b >> 8 -> u8, clamp 255 */

undefined1 lib_mul_u8_u16_shr8_sat(ushort param_1,ushort param_2)

{
  if (0xffff < (uint)(param_1 & 0xff) * (uint)param_2) {
    return 0xff;
  }
  return DAT_00fe0f;
}


/* ---- disassembly ----
0a4abc  mov r4,r12
0a4abe  movbz r12,RL4
0a4ac0  mulu r12,r13
0a4ac2  movb RL4,0xfe0f
0a4ac6  jmpr cc_V,0x0a4aca
0a4ac8  rets
0a4aca  LAB_0a4aca: movb RL4,#0xff
0a4ace  rets
*/
