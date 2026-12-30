// lib_add_sat_s32 @ 098480  (32 bytes)

/* s32 (R13:R12) + s32 (R15:R14) -> R5:R4, clamp 0x80000000..0x7FFFFFFF */

undefined4 lib_add_sat_s32(ushort param_1,short param_2,ushort param_3,short param_4)

{
  short sVar1;
  
  sVar1 = param_2 + param_4 + (ushort)CARRY2(param_1,param_3);
  if (SCARRY2(param_2,param_4) == SCARRY2(param_2 + param_4,(ushort)CARRY2(param_1,param_3))) {
    return CONCAT22(sVar1,param_1 + param_3);
  }
  if (sVar1 < 0) {
    return 0x7fffffff;
  }
  return 0x80000000;
}


/* ---- disassembly ----
098480  add r12,r14
098482  addc r13,r15
098484  jmpr cc_V,0x09848c
098486  mov r5,r13
098488  mov r4,r12
09848a  rets
09848c  LAB_09848c: jmpr cc_N,0x098496
09848e  mov r5,#0x8000
098492  mov r4,#0x0
098494  rets
098496  LAB_098496: mov r5,#0x7fff
09849a  mov r4,#0xffff
09849e  rets
*/
