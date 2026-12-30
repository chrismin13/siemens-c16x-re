// lib_mul_s16_u8_shr8 @ 098e22  (34 bytes)

/* s16 a * u8 b >> 8 toward zero -> s16 */

short lib_mul_s16_u8_shr8(ushort param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  if ((param_1 & 0x8000) == 0) {
    uVar2 = DAT_00fe0f;
    uVar1 = MDH;
    return CONCAT11(uVar1,uVar2);
  }
  uVar2 = DAT_00fe0f;
  uVar1 = MDH;
  return -CONCAT11(uVar1,uVar2);
}


/* ---- disassembly ----
098e22  jnb r12.0xf,0x098e36
098e26  neg r12
098e28  mulu r12,r13
098e2a  movb RL4,0xfe0f
098e2e  movb RH4,0xfe0c
098e32  neg r4
098e34  rets
098e36  LAB_098e36: mulu r13,r12
098e38  movb RH4,RL5
098e3a  movb RL4,0xfe0f
098e3e  movb RH4,0xfe0c
098e42  rets
*/
