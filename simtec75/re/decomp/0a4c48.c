// lib_shl3_sat_s16 @ 0a4c48  (30 bytes)

/* s16 x << 3, saturated */

short lib_shl3_sat_s16(short param_1)

{
  if (param_1 < -0x1000) {
    return -0x8000;
  }
  if (param_1 < 0x1000) {
    return param_1 << 3;
  }
  return 0x7fff;
}


/* ---- disassembly ----
0a4c48  cmp r12,#0xf000
0a4c4c  jmpr cc_SGE,0x0a4c54
0a4c4e  mov r4,#0x8000
0a4c52  rets
0a4c54  LAB_0a4c54: cmp r12,#0x1000
0a4c58  jmpr cc_SLT,0x0a4c60
0a4c5a  mov r4,#0x7fff
0a4c5e  rets
0a4c60  LAB_0a4c60: shl r12,#0x3
0a4c62  mov r4,r12
0a4c64  rets
*/
