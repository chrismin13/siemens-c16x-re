// FUN_09d364 @ 09d364  (28 bytes)

void FUN_09d364(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = DAT_00e2c0;
  if (bVar1 < DAT_001c7b) {
    uVar2 = DAT_00fd16;
    DAT_00fd16 = uVar2 | 0x80;
    return;
  }
  bVar1 = DAT_00e2c0;
  if (DAT_001c76 < bVar1) {
    uVar2 = DAT_00fd16;
    DAT_00fd16 = uVar2 & 0xff7f;
  }
  return;
}


/* ---- disassembly ----
09d364  movb RL4,0xe2c0
09d368  cmpb RL4,0x1c7b
09d36c  jmpr cc_NC,0x09d372
09d36e  bset 0xfd16.0x7
09d370  ret
09d372  LAB_09d372: movb RL4,0xe2c0
09d376  cmpb RL4,0x1c76
09d37a  jmpr cc_ULE,0x09d37e
09d37c  bclr 0xfd16.0x7
09d37e  LAB_09d37e: ret
*/
