// FUN_098f36 @ 098f36  (14 bytes)

ushort FUN_098f36(ushort param_1,short param_2)

{
  if (param_2 != 0) {
    return ~(param_2 >> 0xf);
  }
  return param_1;
}


/* ---- disassembly ----
098f36  mov r4,r13
098f38  jmpr cc_NE,0x098f3e
098f3a  mov r4,r12
098f3c  rets
098f3e  LAB_098f3e: ashr r4,#0xf
098f40  cpl r4
098f42  rets
*/
