// FUN_0ac6c6 @ 0ac6c6  (72 bytes)

void FUN_0ac6c6(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  short sVar5;
  
  uVar3 = DAT_00e2c0;
  uVar2 = DAT_00e26a;
  uVar4 = FUN_097e3e(0x5fb6,uVar3,uVar2);
  DAT_00ca70 = uVar4;
  if (DAT_00224f == '\0') {
    uVar4 = DAT_00ca70;
    DAT_00ca6e = uVar4;
    return;
  }
  uVar2 = DAT_00e2c0;
  sVar5 = FUN_0979ca(0x5fae,uVar2);
  uVar4 = DAT_00ca6e;
  uVar1 = DAT_00ca70;
  uVar4 = FUN_098580(uVar4,uVar1,sVar5 << 8);
  DAT_00ca6e = uVar4;
  return;
}


/* ---- disassembly ----
0ac6c6  mov r12,#0x5fb6
0ac6ca  movbz r13,0xe2c0
0ac6ce  movbz r14,0xe26a
0ac6d2  calls 0x097e3e
0ac6d6  mov 0xca70,r4
0ac6da  movb RL4,0x224f
0ac6de  cmpb RL4,#0x0
0ac6e0  jmpr cc_EQ,0x0ac704
0ac6e2  mov r12,#0x5fae
0ac6e6  movbz r13,0xe2c0
0ac6ea  calls 0x0979ca
0ac6ee  movbz r14,RL4
0ac6f0  shl r14,#0x8
0ac6f2  mov r12,0xca6e
0ac6f6  mov r13,0xca70
0ac6fa  calls 0x098580
0ac6fe  mov 0xca6e,r4
0ac702  rets
0ac704  LAB_0ac704: mov r4,0xca70
0ac708  mov 0xca6e,r4
0ac70c  rets
*/
