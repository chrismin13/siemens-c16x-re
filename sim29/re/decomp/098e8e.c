// lib_s16_max0 @ 098e8e  (12 bytes)

/* s16 x < 0 -> 0, else x */

ushort lib_s16_max0(ushort param_1)

{
  if ((param_1 & 0x8000) != 0) {
    return 0;
  }
  return param_1;
}


/* ---- disassembly ----
098e8e  jb r12.0xf,0x098e96
098e92  mov r4,r12
098e94  rets
098e96  LAB_098e96: mov r4,#0x0
098e98  rets
*/
