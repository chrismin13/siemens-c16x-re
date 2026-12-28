// FUN_0d14e2 @ 0d14e2  (234 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0d14e2(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  undefined1 uVar7;
  short sVar8;
  
  uVar2 = DAT_00fd66;
  if ((uVar2 & 0x200) == 0) {
    uVar2 = DAT_00c2b0;
    if (uVar2 < _DAT_001e06) {
      uVar7 = DAT_00c284;
      uVar3 = DAT_00e30e;
      sVar8 = FUN_098ffa(uVar7,uVar3);
      if (sVar8 + 0x40 <= (short)(ushort)DAT_001f3d) {
        uVar7 = DAT_00e30e;
        cVar6 = FUN_0979ca(0x76fe,uVar7);
        uVar2 = DAT_00fdf4;
        if ((uVar2 & 0x10) == 0) {
          DAT_00e2ef = cVar6;
        }
        else {
          uVar7 = DAT_00e30e;
          uVar7 = FUN_0979ca(0x771a,uVar7);
          cVar6 = FUN_098d9a((short)(char)(cVar6 + -0x80),uVar7);
          DAT_00e2ef = cVar6 + -0x80;
        }
        goto LAB_0d15b4;
      }
    }
    DAT_00e2ef = 0x80;
  }
  else {
    uVar1 = DAT_00d24c;
    bVar4 = FUN_098116(0x7706,uVar1);
    uVar1 = DAT_00c2b0;
    uVar7 = DAT_00c284;
    cVar6 = FUN_097f66(0x770e,uVar1,uVar7);
    uVar2 = DAT_00fdf4;
    if ((uVar2 & 0x10) == 0) {
      bVar5 = 0x80;
    }
    else {
      uVar7 = DAT_00e30e;
      bVar5 = FUN_0979ca(0x771a,uVar7);
    }
    sVar8 = FUN_098d14((short)(char)(cVar6 + -0x80) * (ushort)bVar4,(ushort)bVar5 << 2);
    DAT_00e2ef = (char)((ushort)(sVar8 + -0x8000) >> 8);
  }
LAB_0d15b4:
  cVar6 = DAT_00e2ef;
  if (cVar6 == -0x80) {
    uVar2 = DAT_00fd66;
    DAT_00fd66 = uVar2 & 0xfeff;
  }
  else {
    uVar2 = DAT_00fd66;
    DAT_00fd66 = uVar2 | 0x100;
  }
  return;
}


/* ---- disassembly ----
0d14e2  mov [-r0],r9
0d14e4  mov [-r0],r7
0d14e6  mov [-r0],r6
0d14e8  jnb 0xfd66.0x9,0x0d154a
0d14ec  mov r12,#0x7706
0d14f0  mov r13,0xd24c
0d14f4  calls 0x098116
0d14f8  movb RL7,RL4
0d14fa  mov r12,#0x770e
0d14fe  mov r13,0xc2b0
0d1502  movbz r14,0xc284
0d1506  calls 0x097f66
0d150a  addb RL4,#0x80
0d150e  movbs r9,RL4
0d1510  movbz r4,RL7
0d1512  mul r9,r4
0d1514  mov r9,0xfe0e
0d1518  jb 0xfdf4.0x4,0x0d1522
0d151c  movb RL7,#0x80
0d1520  jmpr cc_UC,0x0d1530
0d1522  LAB_0d1522: mov r12,#0x771a
0d1526  movbz r13,0xe30e
0d152a  calls 0x0979ca
0d152e  movb RL7,RL4
0d1530  LAB_0d1530: mov r12,r9
0d1532  movbz r13,RL7
0d1534  shl r13,#0x2
0d1536  calls 0x098d14
0d153a  mov r9,r4
0d153c  mov r4,#0x8000
0d1540  add r4,r9
0d1542  shr r4,#0x8
0d1544  movb 0xe2ef,RL4
0d1548  jmpr cc_UC,0x0d15b4
0d154a  LAB_0d154a: mov r4,0xc2b0
0d154e  cmp r4,0x1e06
0d1552  jmpr cc_NC,0x0d15ac
0d1554  movbz r12,0xc284
0d1558  movbz r13,0xe30e
0d155c  calls 0x098ffa
0d1560  add r4,#0x40
0d1564  movbz r5,0x1f3d
0d1568  cmp r4,r5
0d156a  jmpr cc_SGT,0x0d15ac
0d156c  mov r12,#0x76fe
0d1570  movbz r13,0xe30e
0d1574  calls 0x0979ca
0d1578  movb RL7,RL4
0d157a  jb 0xfdf4.0x4,0x0d1584
0d157e  movb 0xe2ef,RL7
0d1582  jmpr cc_UC,0x0d15b4
0d1584  LAB_0d1584: mov r12,#0x771a
0d1588  movbz r13,0xe30e
0d158c  calls 0x0979ca
0d1590  movbz r13,RL4
0d1592  movb RL4,#0x80
0d1596  addb RL4,RL7
0d1598  movbs r12,RL4
0d159a  calls 0x098d9a
0d159e  movb RL6,RL4
0d15a0  movb RL4,#0x80
0d15a4  addb RL4,RL6
0d15a6  movb 0xe2ef,RL4
0d15aa  jmpr cc_UC,0x0d15b4
0d15ac  LAB_0d15ac: movb RL4,#0x80
0d15b0  movb 0xe2ef,RL4
0d15b4  LAB_0d15b4: movb RL4,0xe2ef
0d15b8  cmpb RL4,#0x80
0d15bc  jmpr cc_NE,0x0d15c2
0d15be  bclr 0xfd66.0x8
0d15c0  jmpr cc_UC,0x0d15c4
0d15c2  LAB_0d15c2: bset 0xfd66.0x8
0d15c4  LAB_0d15c4: mov r6,[r0+]
0d15c6  mov r7,[r0+]
0d15c8  mov r9,[r0+]
0d15ca  rets
*/
