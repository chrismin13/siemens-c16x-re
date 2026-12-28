// lib_shl6_sat_s16 @ 0a4db0  (22 bytes)

/* s16 x << 6, saturated */

short lib_shl6_sat_s16(ushort param_1)

{
  if (((short)param_1 >> 10) + (ushort)(1 < (param_1 & 0x200)) != 0) {
    return 0x7fff - ((short)param_1 >> 0xf);
  }
  return param_1 << 6;
}


/* ---- disassembly ----
0a4db0  mov r4,r12
0a4db2  ashr r12,#0xa
0a4db4  mov r13,#0x0
0a4db6  addc r12,r13
0a4db8  jmpr cc_NE,0x0a4dbe
0a4dba  shl r4,#0x6
0a4dbc  rets
0a4dbe  LAB_0a4dbe: shr r4,#0xf
0a4dc0  add r4,#0x7fff
0a4dc4  rets
*/
