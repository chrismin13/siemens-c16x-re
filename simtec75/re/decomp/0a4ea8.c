// lib_absdiff_u16 @ 0a4ea8  (10 bytes)

/* abs(u16 a - u16 b) */

short lib_absdiff_u16(ushort param_1,ushort param_2)

{
  short sVar1;
  
  sVar1 = param_1 - param_2;
  if (param_1 < param_2) {
    sVar1 = -sVar1;
  }
  return sVar1;
}


/* ---- disassembly ----
0a4ea8  sub r12,r13
0a4eaa  jmpr cc_NC,0x0a4eae
0a4eac  neg r12
0a4eae  LAB_0a4eae: mov r4,r12
0a4eb0  rets
*/
