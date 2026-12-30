// lib_add3_sat_u16 @ 09852c  (18 bytes)

/* u16 a + b + c, clamp 0xFFFF */

short lib_add3_sat_u16(ushort param_1,ushort param_2,ushort param_3)

{
  if ((!CARRY2(param_1,param_2)) && (!CARRY2(param_1 + param_2,param_3))) {
    return param_1 + param_2 + param_3;
  }
  return -1;
}


/* ---- disassembly ----
09852c  add r12,r13
09852e  jmpr cc_C,0x098538
098530  add r12,r14
098532  jmpr cc_C,0x098538
098534  mov r4,r12
098536  rets
098538  LAB_098538: mov r4,#0xffff
09853c  rets
*/
