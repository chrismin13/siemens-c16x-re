// lib_s16_max0 @ 0a4ca2  (12 bytes)

/* s16 x < 0 -> 0, else x */

ushort lib_s16_max0(ushort param_1)

{
  if ((param_1 & 0x8000) != 0) {
    return 0;
  }
  return param_1;
}


/* ---- disassembly ----
0a4ca2  jb r12.0xf,0x0a4caa
0a4ca6  mov r4,r12
0a4ca8  rets
0a4caa  LAB_0a4caa: mov r4,#0x0
0a4cac  rets
*/
