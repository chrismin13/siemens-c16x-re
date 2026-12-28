// FUN_09910c @ 09910c  (16 bytes)

short FUN_09910c(short param_1,short param_2)

{
  if (param_1 < param_1 - param_2) {
    return -0x8000;
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
09910c  mov r4,r12
09910e  sub r4,r13
099110  cmp r12,r4
099112  jmpr cc_SLT,0x099116
099114  rets
099116  LAB_099116: mov r4,#0x8000
09911a  rets
*/
