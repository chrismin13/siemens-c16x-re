// lib_sub_sat_s32 @ 0a4ef6  (32 bytes)

/* s32 (R13:R12) - s32 (R15:R14) -> R5:R4, saturated */

undefined4 lib_sub_sat_s32(ushort param_1,short param_2,ushort param_3,short param_4)

{
  short sVar1;
  
  sVar1 = (param_2 - param_4) - (ushort)(param_1 < param_3);
  if (SBORROW2(param_2,param_4) == SBORROW2(param_2 - param_4,(ushort)(param_1 < param_3))) {
    return CONCAT22(sVar1,param_1 - param_3);
  }
  if (-1 < sVar1) {
    return 0x80000000;
  }
  return 0x7fffffff;
}


/* ---- disassembly ----
0a4ef6  sub r12,r14
0a4ef8  subc r13,r15
0a4efa  jmpr cc_V,0x0a4f02
0a4efc  mov r4,r12
0a4efe  mov r5,r13
0a4f00  rets
0a4f02  LAB_0a4f02: jmpr cc_NN,0x0a4f0e
0a4f04  mov r5,#0x7fff
0a4f08  mov r4,#0xffff
0a4f0c  rets
0a4f0e  LAB_0a4f0e: mov r5,#0x8000
0a4f12  xor r4,r4
0a4f14  rets
*/
