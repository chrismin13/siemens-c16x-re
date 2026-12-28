// lib_mul_u16_u8_shr7_sat @ 0a4b2a  (30 bytes)

/* u16 a * u8 b >> 7, clamp 0xFFFF (128 = x1.0) */

undefined2 lib_mul_u16_u8_shr7_sat(ushort param_1,ushort param_2)

{
  int iVar1;
  
  iVar1 = (uint)param_1 * (uint)((param_2 & 0xff) << 1);
  if ((char)((uint)iVar1 >> 0x18) != '\0') {
    return 0xffff;
  }
  return CONCAT11((char)((uint)iVar1 >> 0x10),DAT_00fe0f);
}


/* ---- disassembly ----
0a4b2a  mov r4,r13
0a4b2c  movbz r13,RL4
0a4b2e  shl r13,#0x1
0a4b30  mulu r12,r13
0a4b32  mov r4,0xfe0c
0a4b36  movb RH4,RH4
0a4b38  jmpr cc_NE,0x0a4b42
0a4b3a  movb RH4,RL4
0a4b3c  movb RL4,0xfe0f
0a4b40  rets
0a4b42  LAB_0a4b42: mov r4,#0xffff
0a4b46  rets
*/
