// FUN_0a926a @ 0a926a  (26 bytes)

void FUN_0a926a(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd30;
  if (((((uVar2 & 0x100) == 0) && (uVar2 = DAT_00fd30, (uVar2 & 0x200) == 0)) &&
      (uVar2 = DAT_00fd74, (uVar2 & 0x800) == 0)) && (bVar1 = DAT_00e30e, DAT_001f4e < bVar1)) {
    uVar2 = DAT_00fd28;
    DAT_00fd28 = uVar2 | 8;
  }
  return;
}


/* ---- disassembly ----
0a926a  jb 0xfd30.0x8,0x0a9282
0a926e  jb 0xfd30.0x9,0x0a9282
0a9272  jb 0xfd74.0xb,0x0a9282
0a9276  movb RL4,0xe30e
0a927a  cmpb RL4,0x1f4e
0a927e  jmpr cc_ULE,0x0a9282
0a9280  bset 0xfd28.0x3
0a9282  LAB_0a9282: rets
*/
