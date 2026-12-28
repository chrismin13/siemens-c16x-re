// io_prior4_b @ 095bd6  (8 bytes)

/* duplicate of io_prior4 (PRIOR & 0xF) */

ushort io_prior4_b(short param_1)

{
  ushort uVar1;
  
  uVar1 = 0;
  if (param_1 != 0) {
    uVar1 = LZCOUNT(param_1);
  }
  return uVar1 & 0xf;
}


/* ---- disassembly ----
095bd6  prior r4,r12
095bd8  and r4,#0xf
095bdc  rets
*/
