// FUN_094074 @ 094074  (14 bytes)

void FUN_094074(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xbfff;
  DAT_00e022 = 0;
  uVar1 = DAT_00fdee;
  DAT_00fdee = uVar1 | 1;
  DAT_00e023 = 0xff;
  return;
}


/* ---- disassembly ----
094074  bclr 0xfd18.0xe
094076  movb 0xe022,0xff1c
09407a  bset 0xfdee.0x0
09407c  movb 0xe023,0xff1e
094080  rets
*/
