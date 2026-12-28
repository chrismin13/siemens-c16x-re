// lib_add_sat_u32 @ 0a4308  (20 bytes)

/* u32 (R13:R12) + u32 (R15:R14) -> R5:R4, clamp 0xFFFFFFFF */

undefined4 lib_add_sat_u32(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  if (CARRY2(param_2,param_4) || CARRY2(param_2 + param_4,(ushort)CARRY2(param_1,param_3))) {
    return 0xffffffff;
  }
  return CONCAT22(param_2 + param_4 + (ushort)CARRY2(param_1,param_3),param_1 + param_3);
}


/* ---- disassembly ----
0a4308  add r12,r14
0a430a  addc r13,r15
0a430c  jmpr cc_C,0x0a4314
0a430e  mov r4,r12
0a4310  mov r5,r13
0a4312  rets
0a4314  LAB_0a4314: mov r4,#0xffff
0a4318  mov r5,r4
0a431a  rets
*/
