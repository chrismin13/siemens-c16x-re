// lib_absdiff_s16 @ 09905a  (10 bytes)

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
09905a  sub r12,r13
09905c  jmpr cc_SGT,0x099060
09905e  neg r12
099060  LAB_099060: mov r4,r12
099062  rets
*/
