// lib_add_sat_u16 @ 09854e  (14 bytes)

/* u16 a + u16 b, clamp 0xFFFF */

short lib_add_sat_u16(ushort param_1,ushort param_2)

{
  if (CARRY2(param_1,param_2)) {
    return -1;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
09854e  add r12,r13
098550  jmpr cc_C,0x098556
098552  mov r4,r12
098554  rets
098556  LAB_098556: mov r4,#0xffff
09855a  rets
*/
