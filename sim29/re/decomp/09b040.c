// FUN_09b040 @ 09b040  (20 bytes)

void FUN_09b040(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdfe;
  DAT_00fdfe = uVar1 | 1;
  DAT_00e7a0 = 2;
  DAT_00e7a1 = 3;
  FUN_09b054();
  return;
}


/* ---- disassembly ----
09b040  bset 0xfdfe.0x0
09b042  movb RL4,#0x2
09b044  movb 0xe7a0,RL4
09b048  movb RL5,#0x3
09b04a  movb 0xe7a1,RL5
09b04e  calls 0x09b054
09b052  rets
*/
