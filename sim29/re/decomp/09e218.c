// FUN_09e218 @ 09e218  (16 bytes)

void FUN_09e218(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdfe;
  DAT_00fdfe = uVar1 | 4;
  DAT_00e7a4 = 2;
  DAT_00e7a5 = 3;
  return;
}


/* ---- disassembly ----
09e218  bset 0xfdfe.0x2
09e21a  movb RL4,#0x2
09e21c  movb 0xe7a4,RL4
09e220  movb RL5,#0x3
09e222  movb 0xe7a5,RL5
09e226  rets
*/
