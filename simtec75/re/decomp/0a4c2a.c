// lib_shl2_sat_s16 @ 0a4c2a  (30 bytes)

/* s16 x << 2, saturated */

short lib_shl2_sat_s16(short param_1)

{
  if (param_1 < -0x2000) {
    return -0x8000;
  }
  if (param_1 < 0x2000) {
    return param_1 << 2;
  }
  return 0x7fff;
}


/* ---- disassembly ----
0a4c2a  cmp r12,#0xe000
0a4c2e  jmpr cc_SGE,0x0a4c36
0a4c30  mov r4,#0x8000
0a4c34  rets
0a4c36  LAB_0a4c36: cmp r12,#0x2000
0a4c3a  jmpr cc_SLT,0x0a4c42
0a4c3c  mov r4,#0x7fff
0a4c40  rets
0a4c42  LAB_0a4c42: shl r12,#0x2
0a4c44  mov r4,r12
0a4c46  rets
*/
