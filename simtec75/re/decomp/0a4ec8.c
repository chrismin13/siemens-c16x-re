// lib_sub_sat_u32 @ 0a4ec8  (18 bytes)

/* u32 (R13:R12) - u32 (R15:R14) -> R5:R4, clamp 0 */

undefined4 lib_sub_sat_u32(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  if (param_2 < param_4 || param_2 == param_4 && param_1 < param_3) {
    return 0;
  }
  return CONCAT22((param_2 - param_4) - (ushort)(param_1 < param_3),param_1 - param_3);
}


/* ---- disassembly ----
0a4ec8  sub r12,r14
0a4eca  subc r13,r15
0a4ecc  jmpr cc_C,0x0a4ed4
0a4ece  mov r4,r12
0a4ed0  mov r5,r13
0a4ed2  rets
0a4ed4  LAB_0a4ed4: mov r4,#0x0
0a4ed6  mov r5,r4
0a4ed8  rets
*/
