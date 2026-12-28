// FUN_0b868c @ 0b868c  (42 bytes)

void FUN_0b868c(void)

{
  undefined2 uVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  undefined1 uVar5;
  
  uVar1 = DAT_00d198;
  bVar4 = FUN_0982fc(0x6e8e,uVar1);
  bVar2 = DAT_00e2d7;
  if (bVar4 < bVar2) {
    uVar3 = DAT_00fd40;
    DAT_00fd40 = uVar3 | 2;
  }
  else {
    uVar3 = DAT_00fd40;
    DAT_00fd40 = uVar3 & 0xfffd;
  }
  uVar5 = DAT_00e0e3;
  uVar5 = FUN_09836c(0x6e96,uVar5);
  DAT_00e198 = uVar5;
  return;
}


/* ---- disassembly ----
0b868c  mov r12,#0x6e8e
0b8690  mov r13,0xd198
0b8694  calls 0x0982fc
0b8698  cmpb RL4,0xe2d7
0b869c  jmpr cc_NC,0x0b86a2
0b869e  bset 0xfd40.0x1
0b86a0  jmpr cc_UC,0x0b86a4
0b86a2  LAB_0b86a2: bclr 0xfd40.0x1
0b86a4  LAB_0b86a4: mov r12,#0x6e96
0b86a8  movbz r13,0xe0e3
0b86ac  calls 0x09836c
0b86b0  movb 0xe198,RL4
0b86b4  rets
*/
