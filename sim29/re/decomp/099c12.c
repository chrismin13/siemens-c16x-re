// FUN_099c12 @ 099c12  (14 bytes)

void FUN_099c12(void)

{
  __atomic(3);
  ADDRSEL2 = 0xf04;
  DPP2 = 0x3f;
  return;
}


/* ---- disassembly ----
099c12  atomic #0x3
099c14  mov 0xfe1a,#0xf04
099c18  mov 0xfe04,#0x3f
099c1c  nop
099c1e  rets
*/
