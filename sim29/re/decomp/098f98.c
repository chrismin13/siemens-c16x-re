// lib_shl_sat_u16 @ 098f98  (20 bytes)

/* u16 x << n (n=RL13), clamp 0xFFFF */

short lib_shl_sat_u16(ushort param_1,short param_2)

{
  if ((-param_2 != 0) && (param_1 >> -param_2 != 0)) {
    return -1;
  }
  return param_1 << param_2;
}


/* ---- disassembly ----
098f98  mov r4,r12
098f9a  shl r4,r13
098f9c  neg r13
098f9e  jmpr cc_EQ,0x098fa4
098fa0  shr r12,r13
098fa2  jmpr cc_NE,0x098fa6
098fa4  LAB_098fa4: rets
098fa6  LAB_098fa6: mov r4,#0xffff
098faa  rets
*/
