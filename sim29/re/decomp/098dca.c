// lib_mul_u8_shr8 @ 098dca  (8 bytes)

/* u8 a * u8 b >> 8 -> u8 (truncated) */

undefined1 lib_mul_u8_shr8(void)

{
  undefined1 uVar1;
  
  uVar1 = DAT_00fe0f;
  return uVar1;
}


/* ---- disassembly ----
098dca  mulu r12,r13
098dcc  movb RL4,0xfe0f
098dd0  rets
*/
