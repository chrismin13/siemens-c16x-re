// lib_mul_u16_u8_shr8 @ 0a4b1a  (16 bytes)

/* u16 a * u8 b >> 8 -> u16 (bits 8..23, no clamp) */

undefined2 lib_mul_u16_u8_shr8(void)

{
  return CONCAT11(MDH,DAT_00fe0f);
}


/* ---- disassembly ----
0a4b1a  mov r4,r13
0a4b1c  movbz r13,RL4
0a4b1e  mulu r12,r13
0a4b20  movb RH4,0xfe0c
0a4b24  movb RL4,0xfe0f
0a4b28  rets
*/
