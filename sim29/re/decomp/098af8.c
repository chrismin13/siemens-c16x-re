// lib_blend_u8_q5 @ 098af8  (52 bytes)

/* u8 b + (u8 a - b) * s8 c / 32 toward zero, clamp 0..255 (c=32 -> a) */

short lib_blend_u8_q5(short param_1,short param_2,short param_3)

{
  char cVar1;
  
  param_1 = param_1 - param_2;
  if (!(bool)((byte)((byte)((ushort)param_1 >> 8) & 0x80 ^ (byte)((ushort)param_3 >> 8)) >> 7)) {
    param_2 = ((ushort)(param_1 * param_3) >> 5) + param_2;
    cVar1 = (char)((ushort)param_2 >> 8);
    if (cVar1 != '\0') {
      return CONCAT11(cVar1,0xff);
    }
    return param_2;
  }
  param_2 = param_2 - ((ushort)(param_1 * -param_3) >> 5);
  if (param_2 < 0) {
    return ((ushort)(param_1 * -param_3) >> 0xd) << 8;
  }
  return param_2;
}


/* ---- disassembly ----
098af8  sub r12,r13
098afa  bcmp r12.0xf,r14.0xf
098afe  jmpr cc_N,0x098b16
098b00  mul r12,r14
098b02  mov r4,0xfe0e
098b06  shr r4,#0x5
098b08  add r4,r13
098b0a  orb RH4,RH4
098b0c  jmpr cc_NE,0x098b10
098b0e  rets
098b10  LAB_098b10: movb RL4,#0xff
098b14  rets
098b16  LAB_098b16: neg r14
098b18  mul r12,r14
098b1a  mov r4,0xfe0e
098b1e  shr r4,#0x5
098b20  sub r13,r4
098b22  jmpr cc_N,0x098b28
098b24  mov r4,r13
098b26  rets
098b28  LAB_098b28: movb RL4,#0x0
098b2a  rets
*/
