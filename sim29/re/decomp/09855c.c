// lib_add_sat_u32 @ 09855c  (20 bytes)

/* u32 (R13:R12) + u32 (R15:R14) -> R5:R4, clamp 0xFFFFFFFF */

undefined4 lib_add_sat_u32(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  if (CARRY2(param_2,param_4) || CARRY2(param_2 + param_4,(ushort)CARRY2(param_1,param_3))) {
    return 0xffffffff;
  }
  return CONCAT22(param_2 + param_4 + (ushort)CARRY2(param_1,param_3),param_1 + param_3);
}


/* ---- disassembly ----
09855c  add r12,r14
09855e  addc r13,r15
098560  jmpr cc_C,0x098568
098562  mov r4,r12
098564  mov r5,r13
098566  rets
098568  LAB_098568: mov r4,#0xffff
09856c  mov r5,r4
09856e  rets
*/
