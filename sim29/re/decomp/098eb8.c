// FUN_098eb8 @ 098eb8  (22 bytes)

undefined4 FUN_098eb8(ushort param_1,ushort param_2,ushort param_3)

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
