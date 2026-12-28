// FUN_09aff4 @ 09aff4  (16 bytes)

void FUN_09aff4(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdfe;
  DAT_00fdfe = uVar1 & 0xfffe;
  DAT_00e7a0 = 1;
  DAT_00e7a1 = 2;
  return;
}


/* ---- disassembly ----
09aff4  bclr 0xfdfe.0x0
09aff6  movb RL4,#0x1
09aff8  movb 0xe7a0,RL4
09affc  movb RL5,#0x2
09affe  movb 0xe7a1,RL5
09b002  rets
*/
