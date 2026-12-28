// FUN_0d0478 @ 0d0478  (44 bytes)

void FUN_0d0478(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdfe;
  DAT_00fdfe = uVar1 & 0xff7f;
  DAT_00e7be = 1;
  DAT_00e7bf = 2;
  uVar1 = DAT_00fdfe;
  DAT_00fdfe = uVar1 & 0xfeff;
  DAT_00e7c0 = 1;
  DAT_00e7c1 = 2;
  uVar1 = DAT_00fdfe;
  DAT_00fdfe = uVar1 & 0xfdff;
  DAT_00e7c2 = 1;
  DAT_00e7c3 = 2;
  return;
}


/* ---- disassembly ----
0d0478  bclr 0xfdfe.0x7
0d047a  movb RL4,#0x1
0d047c  movb 0xe7be,RL4
0d0480  movb RL5,#0x2
0d0482  movb 0xe7bf,RL5
0d0486  bclr 0xfdfe.0x8
0d0488  movb RL3,#0x1
0d048a  movb 0xe7c0,RL3
0d048e  movb RL2,#0x2
0d0490  movb 0xe7c1,RL2
0d0494  bclr 0xfdfe.0x9
0d0496  movb RL1,#0x1
0d0498  movb 0xe7c2,RL1
0d049c  movb RL4,#0x2
0d049e  movb 0xe7c3,RL4
0d04a2  rets
*/
