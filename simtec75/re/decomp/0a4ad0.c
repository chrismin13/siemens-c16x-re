// lib_mul_u8_shr8 @ 0a4ad0  (16 bytes)

/* u8 a * u8 b >> 8 -> u8 (truncated) */

undefined1 lib_mul_u8_shr8(void)

{
  return DAT_00fe0f;
}


/* ---- disassembly ----
0a4ad0  mov r4,r12
0a4ad2  movbz r12,RL4
0a4ad4  mov r4,r13
0a4ad6  movbz r13,RL4
0a4ad8  mulu r12,r13
0a4ada  movb RL4,0xfe0f
0a4ade  rets
*/
