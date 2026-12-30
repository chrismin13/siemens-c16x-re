// lib_sub_u32_sat_u16 @ 099032  (24 bytes)

/* u32 (R13:R12) - u32 (R15:R14) -> u16, clamp 0..0xFFFF */

short lib_sub_u32_sat_u16(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  if (param_2 < param_4 || param_2 == param_4 && param_1 < param_3) {
    return 0;
  }
  if (param_2 - param_4 != (ushort)(param_1 < param_3)) {
    return -1;
  }
  return param_1 - param_3;
}


/* ---- disassembly ----
099032  sub r12,r14
099034  subc r13,r15
099036  jmpr cc_C,0x099046
099038  or r13,r13
09903a  jmpr cc_NE,0x099040
09903c  mov r4,r12
09903e  rets
099040  LAB_099040: mov r4,#0xffff
099044  rets
099046  LAB_099046: mov r4,#0x0
099048  rets
*/
