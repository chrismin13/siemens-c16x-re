// lib_shl4_sat_s16 @ 098fd0  (30 bytes)

/* s16 x << 4, saturated (clamps at -0x800..0x7FF) */

short lib_shl4_sat_s16(short param_1)

{
  if (param_1 < -0x800) {
    return -0x8000;
  }
  if (param_1 < 0x800) {
    return param_1 << 4;
  }
  return 0x7fff;
}


/* ---- disassembly ----
098fd0  cmp r12,#0xf800
098fd4  jmpr cc_SGE,0x098fdc
098fd6  mov r4,#0x8000
098fda  rets
098fdc  LAB_098fdc: cmp r12,#0x800
098fe0  jmpr cc_SLT,0x098fe8
098fe2  mov r4,#0x7fff
098fe6  rets
098fe8  LAB_098fe8: shl r12,#0x4
098fea  mov r4,r12
098fec  rets
*/
