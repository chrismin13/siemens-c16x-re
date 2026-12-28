// FUN_09d30e @ 09d30e  (30 bytes)

void FUN_09d30e(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  
  bVar4 = FUN_099064(DAT_001f33,DAT_001f43);
  bVar1 = DAT_00e30e;
  bVar2 = DAT_00e30e;
  if ((bVar4 != bVar2 && bVar1 <= bVar4) && (uVar3 = DAT_00fd72, (uVar3 & 0x100) == 0)) {
    uVar3 = PSW;
    PSW = uVar3 | 0x40;
    return;
  }
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf;
  return;
}


/* ---- disassembly ----
09d30e  movbz r12,0x1f33
09d312  movbz r13,0x1f43
09d316  calls 0x099064
09d31a  cmpb RL4,0xe30e
09d31e  jmpr cc_ULE,0x09d328
09d320  jb 0xfd72.0x8,0x09d328
09d324  bset 0xff10.0x6
09d326  rets
09d328  LAB_09d328: bclr 0xff10.0x6
09d32a  rets
*/
