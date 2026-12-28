// io_prior4 @ 094fe8  (8 bytes)

/* R4 = PRIOR(R12) & 0xF (index of highest set bit, helper for toggle requests) */

ushort io_prior4(short param_1)

{
  ushort uVar1;
  
  uVar1 = 0;
  if (param_1 != 0) {
    uVar1 = LZCOUNT(param_1);
  }
  return uVar1 & 0xf;
}


/* ---- disassembly ----
094fe8  prior r4,r12
094fea  and r4,#0xf
094fee  rets
*/
