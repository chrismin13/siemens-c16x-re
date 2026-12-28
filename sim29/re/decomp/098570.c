// FUN_098570 @ 098570  (16 bytes)

short FUN_098570(short param_1,short param_2)

{
  if (param_1 + param_2 < param_2) {
    return 0x7fff;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
098570  add r12,r13
098572  cmp r12,r13
098574  jmpr cc_SLT,0x09857a
098576  mov r4,r12
098578  rets
09857a  LAB_09857a: mov r4,#0x7fff
09857e  rets
*/
