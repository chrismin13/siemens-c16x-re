// lib_abs_s16_rt @ 0dfe46  (14 bytes)

/* R4 = |R12| (runtime, 10 callers) */

short lib_abs_s16_rt(short param_1)

{
  if (param_1 < 0) {
    param_1 = -param_1;
  }
  return param_1;
}


/* ---- disassembly ----
0dfe46  cmp r12,#0x0
0dfe48  jmpr cc_SGE,0x0dfe50
0dfe4a  mov r4,r12
0dfe4c  neg r4
0dfe4e  jmpr cc_UC,0x0dfe52
0dfe50  LAB_0dfe50: mov r4,r12
0dfe52  LAB_0dfe52: rets
*/
