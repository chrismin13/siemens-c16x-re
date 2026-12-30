// lib_mul_u16_u8_shr8 @ 098bee  (12 bytes)

/* u16 a * u8 b >> 8 -> u16 (bits 8..23, no clamp) */

undefined2 lib_mul_u16_u8_shr8(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar1 = MDH;
  uVar2 = DAT_00fe0f;
  return CONCAT11(uVar1,uVar2);
}


/* ---- disassembly ----
098bee  mulu r12,r13
098bf0  movb RH4,0xfe0c
098bf4  movb RL4,0xfe0f
098bf8  rets
*/
