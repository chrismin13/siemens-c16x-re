// lib_u32_to_u16_sat @ 098f4e  (14 bytes)

/* u32 (R13:R12) -> u16, clamp 0xFFFF */

undefined2 lib_u32_to_u16_sat(undefined2 param_1,short param_2)

{
  if (param_2 != 0) {
    return 0xffff;
  }
  return param_1;
}


/* ---- disassembly ----
098f4e  or r13,r13
098f50  jmpr cc_NE,0x098f56
098f52  mov r4,r12
098f54  rets
098f56  LAB_098f56: mov r4,#0xffff
098f5a  rets
*/
