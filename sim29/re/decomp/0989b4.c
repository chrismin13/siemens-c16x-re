// lib_limit_s16_signed @ 0989b4  (18 bytes)

/* b>=0: min(a,b); b<0: max(a,b) (signed bound limit) */

ushort lib_limit_s16_signed(ushort param_1,ushort param_2)

{
  if ((param_2 & 0x8000) == 0) {
    if ((short)param_2 < (short)param_1) {
      return param_2;
    }
  }
  else if ((short)param_1 < (short)param_2) {
    return param_2;
  }
  return param_1;
}


/* ---- disassembly ----
0989b4  cmp r12,r13
0989b6  jb r13.0xf,0x0989c0
0989ba  jmpr cc_SGT,0x0989c2
0989bc  LAB_0989bc: mov r4,r12
0989be  rets
0989c0  LAB_0989c0: jmpr cc_SGE,0x0989bc
0989c2  LAB_0989c2: mov r4,r13
0989c4  rets
*/
