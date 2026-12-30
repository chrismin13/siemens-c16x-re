// lib_shr_u32_to_u16_sat @ 098f72  (38 bytes)

/* u32 (R13:R12) >> (n & 15) -> u16, clamp 0xFFFF */

uint lib_shr_u32_to_u16_sat(ushort param_1,ushort param_2,ushort param_3)

{
  short in_r3;
  ushort in_r5;
  
  param_3 = param_3 & 0xf;
  if (param_3 == 0) {
    if (param_2 == 0 && in_r3 == 0) {
      return CONCAT22(in_r5,param_1);
    }
  }
  else {
    in_r5 = param_2 >> param_3;
    if (in_r5 == 0) {
      return (uint)(param_1 >> param_3 | param_2 << -param_3);
    }
  }
  return CONCAT22(in_r5,0xffff);
}


/* ---- disassembly ----
098f72  and r14,#0xf
098f76  jmpr cc_EQ,0x098f90
098f78  mov r5,r13
098f7a  shr r5,r14
098f7c  jmpr cc_NE,0x098f8a
098f7e  mov r4,r12
098f80  shr r4,r14
098f82  neg r14
098f84  shl r13,r14
098f86  or r4,r13
098f88  rets
098f8a  LAB_098f8a: mov r4,#0xffff
098f8e  rets
098f90  LAB_098f90: or r13,r3
098f92  jmpr cc_NE,0x098f8a
098f94  mov r4,r12
098f96  rets
*/
