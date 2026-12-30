// lib_mul_s8_u8_shr8 @ 098b2c  (24 bytes)

/* s8 a * u8 b >> 8 toward zero -> s8 */

char lib_mul_s8_u8_shr8(ushort param_1)

{
  char cVar1;
  
  if ((param_1 & 0x80) == 0) {
    cVar1 = DAT_00fe0f;
    return cVar1;
  }
  cVar1 = DAT_00fe0f;
  return -cVar1;
}


/* ---- disassembly ----
098b2c  jnb r12.0x7,0x098b3c
098b30  neg r12
098b32  mulu r12,r13
098b34  movb RL4,0xfe0f
098b38  negb RL4
098b3a  rets
098b3c  LAB_098b3c: mulu r12,r13
098b3e  movb RL4,0xfe0f
098b42  rets
*/
