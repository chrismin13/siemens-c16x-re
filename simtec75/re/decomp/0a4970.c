// lib_mul_s16_u8_shr8 @ 0a4970  (38 bytes)

/* s16 a * u8 b >> 8 toward zero -> s16 */

short lib_mul_s16_u8_shr8(ushort param_1)

{
  if ((param_1 & 0x8000) == 0) {
    return CONCAT11(MDH,DAT_00fe0f);
  }
  return -CONCAT11(MDH,DAT_00fe0f);
}


/* ---- disassembly ----
0a4970  mov r4,r13
0a4972  movbz r13,RL4
0a4974  jnb r12.0xf,0x0a4988
0a4978  neg r12
0a497a  mulu r12,r13
0a497c  movb RL4,0xfe0f
0a4980  movb RH4,0xfe0c
0a4984  neg r4
0a4986  rets
0a4988  LAB_0a4988: mulu r13,r12
0a498a  movb RH4,RL5
0a498c  movb RL4,0xfe0f
0a4990  movb RH4,0xfe0c
0a4994  rets
*/
