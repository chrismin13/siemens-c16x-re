// lib_mul_u8_shr7_sat @ 0a4ae0  (26 bytes)

/* u8 a * u8 b >> 7 -> u8, clamp 255 (128 = x1.0) */

ushort lib_mul_u8_shr7_sat(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = (param_1 & 0xff) * (param_2 & 0xff);
  if ((short)uVar1 < 0) {
    return CONCAT11((char)(uVar1 >> 8),0xff);
  }
  return uVar1 >> 7;
}


/* ---- disassembly ----
0a4ae0  mov r4,r12
0a4ae2  movbz r12,RL4
0a4ae4  mov r4,r13
0a4ae6  movbz r13,RL4
0a4ae8  mulu r12,r13
0a4aea  mov r4,0xfe0e
0a4aee  jmpr cc_N,0x0a4af4
0a4af0  shr r4,#0x7
0a4af2  rets
0a4af4  LAB_0a4af4: movb RL4,#0xff
0a4af8  rets
*/
