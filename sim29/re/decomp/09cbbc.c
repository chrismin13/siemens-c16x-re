// FUN_09cbbc @ 09cbbc  (16 bytes)

void FUN_09cbbc(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdfe;
  DAT_00fdfe = uVar1 & 0xfffd;
  DAT_00e7a2 = 1;
  DAT_00e7a3 = 2;
  return;
}


/* ---- disassembly ----
09cbbc  bclr 0xfdfe.0x1
09cbbe  movb RL4,#0x1
09cbc0  movb 0xe7a2,RL4
09cbc4  movb RL5,#0x2
09cbc6  movb 0xe7a3,RL5
09cbca  rets
*/
