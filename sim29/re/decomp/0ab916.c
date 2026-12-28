// FUN_0ab916 @ 0ab916  (28 bytes)

void FUN_0ab916(void)

{
  byte bVar1;
  
  DAT_00e107 = 0x40;
  DAT_00e108 = 0x40;
  bVar1 = DAT_00e30e;
  DAT_00ca5c = (ushort)bVar1 << 8;
  return;
}


/* ---- disassembly ----
0ab916  movb RL4,#0x40
0ab91a  movb 0xe107,RL4
0ab91e  movb RL5,#0x40
0ab922  movb 0xe108,RL5
0ab926  movbz r4,0xe30e
0ab92a  shl r4,#0x8
0ab92c  mov 0xca5c,r4
0ab930  rets
*/
