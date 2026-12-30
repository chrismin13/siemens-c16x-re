// lib_sub_sat_s32 @ 0990ec  (32 bytes)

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
0990ec  sub r12,r14
0990ee  subc r13,r15
0990f0  jmpr cc_V,0x0990f8
0990f2  mov r4,r12
0990f4  mov r5,r13
0990f6  rets
0990f8  LAB_0990f8: jmpr cc_NN,0x099104
0990fa  mov r5,#0x7fff
0990fe  mov r4,#0xffff
099102  rets
099104  LAB_099104: mov r5,#0x8000
099108  xor r4,r4
09910a  rets
*/
