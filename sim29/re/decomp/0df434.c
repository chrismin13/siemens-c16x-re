// lib_abs_s16_rt @ 0df434  (14 bytes)

/* Tasking C166 runtime abs(s16 R12) -> R4 (exact S75 0dfe46) */

short lib_abs_s16_rt(short param_1)

{
  if (param_1 < 0) {
    param_1 = -param_1;
  }
  return param_1;
}


/* ---- disassembly ----
0df434  cmp r12,#0x0
0df436  jmpr cc_SGE,0x0df43e
0df438  mov r4,r12
0df43a  neg r4
0df43c  jmpr cc_UC,0x0df440
0df43e  LAB_0df43e: mov r4,r12
0df440  LAB_0df440: rets
*/
