// lib_add_sat_s32 @ 0a4290  (32 bytes)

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
0a4290  add r12,r14
0a4292  addc r13,r15
0a4294  jmpr cc_V,0x0a429c
0a4296  mov r5,r13
0a4298  mov r4,r12
0a429a  rets
0a429c  LAB_0a429c: jmpr cc_N,0x0a42a6
0a429e  mov r5,#0x8000
0a42a2  mov r4,#0x0
0a42a4  rets
0a42a6  LAB_0a42a6: mov r5,#0x7fff
0a42aa  mov r4,#0xffff
0a42ae  rets
*/
