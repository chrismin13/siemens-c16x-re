// lib_add3_sat_u16 @ 0a431c  (18 bytes)

/* u16 a + b + c, clamp 0xFFFF */

short lib_add3_sat_u16(ushort param_1,ushort param_2,ushort param_3)

{
  if ((!CARRY2(param_1,param_2)) && (!CARRY2(param_1 + param_2,param_3))) {
    return param_1 + param_2 + param_3;
  }
  return -1;
}


/* ---- disassembly ----
0a431c  add r12,r13
0a431e  jmpr cc_C,0x0a4328
0a4320  add r12,r14
0a4322  jmpr cc_C,0x0a4328
0a4324  mov r4,r12
0a4326  rets
0a4328  LAB_0a4328: mov r4,#0xffff
0a432c  rets
*/
