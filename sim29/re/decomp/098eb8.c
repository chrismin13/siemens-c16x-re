// lib_shr_u32 @ 098eb8  (22 bytes)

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
098eb8  mov r5,r13
098eba  mov r4,r12
098ebc  and r14,#0xf
098ec0  jmpr cc_EQ,0x098ecc
098ec2  shr r5,r14
098ec4  shr r4,r14
098ec6  neg r14
098ec8  shl r13,r14
098eca  or r4,r13
098ecc  LAB_098ecc: rets
*/
