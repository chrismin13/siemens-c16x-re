// lib_shr_s32 @ 098fba  (22 bytes)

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
098fba  mov r5,r13
098fbc  mov r4,r12
098fbe  and r14,#0xf
098fc2  jmpr cc_EQ,0x098fce
098fc4  ashr r5,r14
098fc6  shr r4,r14
098fc8  neg r14
098fca  shl r13,r14
098fcc  or r4,r13
098fce  LAB_098fce: rets
*/
