// lib_add_sat_u16 @ 0a42e6  (14 bytes)

/* u16 a + u16 b, clamp 0xFFFF */

short lib_add_sat_u16(ushort param_1,ushort param_2)

{
  if (CARRY2(param_1,param_2)) {
    return -1;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
0a42e6  add r12,r13
0a42e8  jmpr cc_C,0x0a42ee
0a42ea  mov r4,r12
0a42ec  rets
0a42ee  LAB_0a42ee: mov r4,#0xffff
0a42f2  rets
*/
