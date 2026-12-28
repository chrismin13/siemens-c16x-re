// lib_absdiff_s16 @ 0a4ebe  (10 bytes)

/* abs(s16 a - s16 b) as u16 */

short lib_absdiff_s16(short param_1,short param_2)

{
  short sVar1;
  
  sVar1 = param_1 - param_2;
  if (sVar1 == 0 || param_1 < param_2) {
    sVar1 = -sVar1;
  }
  return sVar1;
}


/* ---- disassembly ----
0a4ebe  sub r12,r13
0a4ec0  jmpr cc_SGT,0x0a4ec4
0a4ec2  neg r12
0a4ec4  LAB_0a4ec4: mov r4,r12
0a4ec6  rets
*/
