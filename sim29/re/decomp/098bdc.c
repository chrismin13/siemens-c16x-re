// lib_mul_u8_shr7_sat @ 098bdc  (18 bytes)

/* u8 a * u8 b >> 7 -> u8, clamp 255 (128 = x1.0) */

ushort lib_mul_u8_shr7_sat(short param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = param_1 * param_2;
  if ((short)uVar1 < 0) {
    return CONCAT11((char)(uVar1 >> 8),0xff);
  }
  return uVar1 >> 7;
}


/* ---- disassembly ----
098bdc  mulu r12,r13
098bde  mov r4,0xfe0e
098be2  jmpr cc_N,0x098be8
098be4  shr r4,#0x7
098be6  rets
098be8  LAB_098be8: movb RL4,#0xff
098bec  rets
*/
