// lib_s16_shr2_to_u8_sat @ 0a4c7a  (26 bytes)

/* s16 x >> 2 -> u8, clamp 0..255 (x<0 -> 0) */

ushort lib_s16_shr2_to_u8_sat(ushort param_1)

{
  if ((param_1 & 0x8000) != 0) {
    return 0;
  }
  if (0x3ff < param_1) {
    return 0xff;
  }
  return param_1 >> 2;
}


/* ---- disassembly ----
0a4c7a  jb r12.0xf,0x0a4c90
0a4c7e  cmp r12,#0x400
0a4c82  jmpr cc_NC,0x0a4c8a
0a4c84  shr r12,#0x2
0a4c86  mov r4,r12
0a4c88  rets
0a4c8a  LAB_0a4c8a: movb RL4,#0xff
0a4c8e  rets
0a4c90  LAB_0a4c90: movb RL4,#0x0
0a4c92  rets
*/
