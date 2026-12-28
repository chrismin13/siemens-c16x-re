// lib_limit_s16_signed @ 0a4744  (18 bytes)

/* b>=0: min(a,b); b<0: max(a,b) (limit a by a bound whose sign says which side) */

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
0a4744  cmp r12,r13
0a4746  jb r13.0xf,0x0a4750
0a474a  jmpr cc_SGT,0x0a4752
0a474c  LAB_0a474c: mov r4,r12
0a474e  rets
0a4750  LAB_0a4750: jmpr cc_SGE,0x0a474c
0a4752  LAB_0a4752: mov r4,r13
0a4754  rets
*/
