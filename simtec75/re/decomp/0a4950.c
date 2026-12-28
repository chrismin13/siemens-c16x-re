// lib_mul_s16_shr8_sat @ 0a4950  (32 bytes)

/* s16 a * s16 b >> 8 (arithmetic, floor), saturated */

uint lib_mul_s16_shr8_sat(short param_1,short param_2)

{
  ushort uVar1;
  short sVar2;
  
  sVar2 = (short)((int)param_1 * (int)param_2 >> 0x17);
  if ((sVar2 != 0) && (uVar1 = sVar2 + 1, uVar1 != 0)) {
    return CONCAT22(uVar1 * 2,(uVar1 >> 0xf) + 0x7fff);
  }
  return (uint)CONCAT11((char)((uint)((int)param_1 * (int)param_2) >> 0x10),DAT_00fe0f);
}


/* ---- disassembly ----
0a4950  mul r12,r13
0a4952  mov r5,0xfe0c
0a4956  movb RH4,RL5
0a4958  ashr r5,#0x7
0a495a  jmpr cc_EQ,0x0a4960
0a495c  add r5,#0x1
0a495e  jmpr cc_NE,0x0a4966
0a4960  LAB_0a4960: movb RL4,0xfe0f
0a4964  rets
0a4966  LAB_0a4966: mov r4,#0x7fff
0a496a  shl r5,#0x1
0a496c  addc r4,#0x0
0a496e  rets
*/
