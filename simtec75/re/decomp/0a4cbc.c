// lib_shr_s32 @ 0a4cbc  (22 bytes)

/* s32 (R13:R12) >> (n & 15) arithmetic -> R5:R4 */

undefined4 lib_shr_s32(ushort param_1,short param_2,ushort param_3)

{
  param_3 = param_3 & 0xf;
  if (param_3 != 0) {
    param_1 = param_1 >> param_3 | param_2 << -param_3;
    param_2 = param_2 >> param_3;
  }
  return CONCAT22(param_2,param_1);
}


/* ---- disassembly ----
0a4cbc  mov r5,r13
0a4cbe  mov r4,r12
0a4cc0  and r14,#0xf
0a4cc4  jmpr cc_EQ,0x0a4cd0
0a4cc6  ashr r5,r14
0a4cc8  shr r4,r14
0a4cca  neg r14
0a4ccc  shl r13,r14
0a4cce  or r4,r13
0a4cd0  LAB_0a4cd0: rets
*/
