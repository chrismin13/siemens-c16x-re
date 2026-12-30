// lib_mul_s8_u8_shr7_sat @ 098d9a  (48 bytes)

/* s8 a * u8 b >> 7 toward zero -> s8 saturated (128 = x1.0) */

ushort lib_mul_s8_u8_shr7_sat(ushort param_1,short param_2)

{
  ushort uVar1;
  
  if ((param_1 & 0x80) != 0) {
    uVar1 = -param_1 * param_2 >> 7;
    if ((uVar1 & 0x80) != 0) {
      return CONCAT11((byte)(-param_1 * param_2 >> 0xf),0x80);
    }
    return -uVar1;
  }
  uVar1 = param_1 * param_2 >> 7;
  if ((uVar1 & 0x80) != 0) {
    return CONCAT11((byte)(param_1 * param_2 >> 0xf),0x7f);
  }
  return uVar1;
}


/* ---- disassembly ----
098d9a  jnb r12.0x7,0x098db6
098d9e  neg r12
098da0  mulu r12,r13
098da2  mov r4,0xfe0e
098da6  shr r4,#0x7
098da8  jb r4.0x7,0x098db0
098dac  neg r4
098dae  rets
098db0  LAB_098db0: movb RL4,#0x80
098db4  rets
098db6  LAB_098db6: mulu r12,r13
098db8  mov r4,0xfe0e
098dbc  shr r4,#0x7
098dbe  jb r4.0x7,0x098dc4
098dc2  rets
098dc4  LAB_098dc4: movb RL4,#0x7f
098dc8  rets
*/
