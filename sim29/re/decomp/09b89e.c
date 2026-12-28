// FUN_09b89e @ 09b89e  (48 bytes)

void FUN_09b89e(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  bVar1 = DAT_00e2c0;
  if (DAT_001c87 < bVar1) {
    uVar2 = DAT_00fd0e;
    DAT_00fd0e = uVar2 | 0x20;
  }
  else if ((DAT_001c88 <= DAT_001c87) &&
          (bVar1 = DAT_00e2c0,
          (short)(ushort)bVar1 < (short)((ushort)DAT_001c87 - (ushort)DAT_001c88))) {
    uVar2 = DAT_00fd0e;
    DAT_00fd0e = uVar2 & 0xffdf;
  }
  uVar2 = DAT_00fd0e;
  uVar3 = DAT_00fd0e;
  DAT_00fd0e = uVar3 & 0xffbf | ((uVar2 & 0x40) >> 6 ^ 1) << 6;
  return;
}


/* ---- disassembly ----
09b89e  movb RL4,0xe2c0
09b8a2  cmpb RL4,0x1c87
09b8a6  jmpr cc_ULE,0x09b8ac
09b8a8  bset 0xfd0e.0x5
09b8aa  jmpr cc_UC,0x09b8c8
09b8ac  LAB_09b8ac: movb RL4,0x1c87
09b8b0  cmpb RL4,0x1c88
09b8b4  jmpr cc_C,0x09b8c8
09b8b6  movbz r4,RL4
09b8b8  movbz r5,0x1c88
09b8bc  sub r4,r5
09b8be  movbz r5,0xe2c0
09b8c2  cmp r5,r4
09b8c4  jmpr cc_SGE,0x09b8c8
09b8c6  bclr 0xfd0e.0x5
09b8c8  LAB_09b8c8: bxor 0xfd0e.0x6,0xfd1e.0x0
09b8cc  rets
*/
