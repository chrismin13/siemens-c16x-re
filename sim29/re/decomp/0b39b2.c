// FUN_0b39b2 @ 0b39b2  (66 bytes)

void FUN_0b39b2(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  uVar4 = DAT_00fd30;
  if (((uVar4 & 0x200) == 0) && (uVar4 = DAT_00fd30, (uVar4 & 0x100) == 0)) {
    bVar1 = DAT_00e15d;
    bVar2 = DAT_00e16d;
    if (bVar1 < bVar2) {
      uVar5 = DAT_00e15d;
    }
    else {
      uVar5 = DAT_00e16d;
    }
    DAT_00e16c = uVar5;
    uVar3 = DAT_00e174;
    uVar5 = FUN_099064(uVar3,uVar5);
    DAT_00e16b = uVar5;
    uVar5 = DAT_00e16c;
    uVar6 = FUN_09808a(0x6d8c,uVar5);
    DAT_00cb18 = uVar6;
  }
  return;
}


/* ---- disassembly ----
0b39b2  jb 0xfd30.0x9,0x0b39f2
0b39b6  jb 0xfd30.0x8,0x0b39f2
0b39ba  movb RL4,0xe15d
0b39be  cmpb RL4,0xe16d
0b39c2  jmpr cc_NC,0x0b39cc
0b39c4  jmpr cc_UC,0x0b39c6
0b39c6  LAB_0b39c6: movb RL4,0xe15d
0b39ca  jmpr cc_UC,0x0b39d0
0b39cc  LAB_0b39cc: movb RL4,0xe16d
0b39d0  LAB_0b39d0: movb 0xe16c,RL4
0b39d4  movbz r12,0xe174
0b39d8  movbz r13,RL4
0b39da  calls 0x099064
0b39de  movb 0xe16b,RL4
0b39e2  mov r12,#0x6d8c
0b39e6  movbz r13,0xe16c
0b39ea  calls 0x09808a
0b39ee  mov 0xcb18,r4
0b39f2  LAB_0b39f2: rets
*/
