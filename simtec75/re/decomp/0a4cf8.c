// lib_shr_u32 @ 0a4cf8  (22 bytes)

/* u32 (R13:R12) >> (n & 15) logical -> R5:R4 */

undefined4 lib_shr_u32(ushort param_1,ushort param_2,ushort param_3)

{
  param_3 = param_3 & 0xf;
  if (param_3 != 0) {
    param_1 = param_1 >> param_3 | param_2 << -param_3;
    param_2 = param_2 >> param_3;
  }
  return CONCAT22(param_2,param_1);
}


/* ---- disassembly ----
0a4cf8  mov r5,r13
0a4cfa  mov r4,r12
0a4cfc  and r14,#0xf
0a4d00  jmpr cc_EQ,0x0a4d0c
0a4d02  shr r5,r14
0a4d04  shr r4,r14
0a4d06  neg r14
0a4d08  shl r13,r14
0a4d0a  or r4,r13
0a4d0c  LAB_0a4d0c: rets
*/
