// FUN_0b457e @ 0b457e  (48 bytes)

void FUN_0b457e(void)

{
  short sVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  undefined1 uVar5;
  
  bVar2 = DAT_00e163;
  cVar4 = DAT_00e176;
  cVar3 = DAT_00e16f;
  sVar1 = (ushort)bVar2 + (short)cVar4 + (short)cVar3;
  if (sVar1 < 0x100) {
    if (sVar1 < 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = (undefined1)sVar1;
    }
  }
  else {
    uVar5 = 0xff;
  }
  DAT_00e174 = uVar5;
  return;
}


/* ---- disassembly ----
0b457e  movbz r12,0xe163
0b4582  movbs r4,0xe176
0b4586  add r12,r4
0b4588  movbs r4,0xe16f
0b458c  add r12,r4
0b458e  cmp r12,#0xff
0b4592  jmpr cc_SLE,0x0b459c
0b4594  jmpr cc_UC,0x0b4596
0b4596  LAB_0b4596: mov r4,#0xff
0b459a  jmpr cc_UC,0x0b45a8
0b459c  LAB_0b459c: cmp r12,#0x0
0b459e  jmpr cc_SGE,0x0b45a6
0b45a0  jmpr cc_UC,0x0b45a2
0b45a2  LAB_0b45a2: mov r4,#0x0
0b45a4  jmpr cc_UC,0x0b45a8
0b45a6  LAB_0b45a6: mov r4,r12
0b45a8  LAB_0b45a8: movb 0xe174,RL4
0b45ac  rets
*/
