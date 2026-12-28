// FUN_0a4ae8 @ 0a4ae8  (20 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0a4ae8(void)

{
  char cVar1;
  
  cVar1 = FUN_0a4a26(4);
  if (cVar1 == '\0') {
    _DAT_00b84e = _DAT_00b84e | 0x800;
  }
  return;
}


/* ---- disassembly ----
0a4ae8  mov r12,#0x4
0a4aea  calls 0x0a4a26
0a4aee  cmpb RL4,#0x0
0a4af0  jmpr cc_NE,0x0a4afa
0a4af2  mov r4,#0x800
0a4af6  or 0xb84e,r4
0a4afa  LAB_0a4afa: rets
*/
