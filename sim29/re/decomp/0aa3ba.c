// FUN_0aa3ba @ 0aa3ba  (278 bytes)

void FUN_0aa3ba(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  char cVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  undefined2 uVar9;
  
  cVar5 = DAT_00e0ea;
  if (cVar5 == '\0') {
    cVar5 = DAT_00e0e9;
    if ((byte)(cVar5 - 3U) < 5) {
                    /* WARNING: Could not emulate address calculation at 0x0aa3de */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)((ushort)(byte)(cVar5 - 3U) * 2 + 0x5e9c & 0x3fff) | 0xa0000))();
      return;
    }
  }
  else {
    cVar5 = DAT_00e0e9;
    if (cVar5 == '\x01') {
      uVar7 = DAT_00d04a;
      FUN_09749e(0x1084,0x3d,uVar7);
      uVar2 = DAT_00fd12;
      if ((uVar2 & 4) == 0) {
        uVar2 = DAT_00fd12;
        if ((uVar2 & 8) == 0) {
          uVar7 = FUN_0975b4(0x2ac,0x3f);
        }
        else {
          uVar7 = FUN_0975b4(0x2c4,0x3f);
        }
      }
      else {
        uVar7 = FUN_0975b4(0x2b8,0x3f);
      }
      cVar5 = DAT_00e0ea;
      if ((cVar5 == '\x01') || (cVar5 == '\n')) {
        uVar9 = 0x4000;
      }
      else {
        uVar9 = DAT_00ca1a;
        uVar9 = FUN_097dbc(0x5e16,uVar9);
      }
      FUN_0aa912(0,uVar9,uVar7);
      sVar1 = DAT_00c9f4;
      if (sVar1 == 0) {
        uVar2 = DAT_00fd2a;
        DAT_00fd2a = uVar2 | 0x100;
      }
    }
    else if (cVar5 == '\x02') {
      uVar6 = DAT_00e2c0;
      uVar4 = DAT_00d046._1_1_;
      uVar8 = FUN_097e3e(0x5e3a,uVar6,uVar4);
      uVar7 = DAT_00d04a;
      FUN_09749e(0x1084,0x3d,uVar7);
      uVar2 = DAT_00c9f4;
      uVar3 = DAT_00c9f4;
      if (uVar8 == uVar3 || uVar8 < uVar2) {
        uVar7 = FUN_0975b4(0x2ac,0x3f);
      }
      else {
        uVar7 = FUN_0975b4(0x2e8,0x3f);
      }
      FUN_0aa912(uVar8,0x4000,uVar7);
      uVar2 = DAT_00c9f4;
      if (uVar8 == uVar2) {
        uVar2 = DAT_00fd2a;
        DAT_00fd2a = uVar2 | 0x100;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0aa3ba  mov [-r0],r9
0aa3bc  mov [-r0],r8
0aa3be  mov [-r0],r7
0aa3c0  movb RL4,0xe0ea
0aa3c4  cmpb RL4,#0x0
0aa3c6  jmpa cc_NE,0x0aa4f6
0aa3ca  movb RL5,0xe0e9
0aa3ce  subb RL5,#0x3
0aa3d0  cmpb RL5,#0x4
0aa3d2  jmpa cc_UGT,0x0aa5dc
0aa3d6  movbz r5,RL5
0aa3d8  shl r5,#0x1
0aa3da  add r5,#0x5e9c
0aa3de  mov r5,[r5]
0aa3e0  jmpi cc_UC,[r5]
0aa4f6  LAB_0aa4f6: movb RL4,0xe0e9
0aa4fa  cmpb RL4,#0x1
0aa4fc  jmpr cc_EQ,0x0aa504
0aa4fe  cmpb RL4,#0x2
0aa500  jmpr cc_EQ,0x0aa582
0aa502  jmpr cc_UC,0x0aa5dc
0aa504  LAB_0aa504: mov r12,#0x1084
0aa508  mov r13,#0x3d
0aa50c  mov r14,0xd04a
0aa510  calls 0x09749e
0aa514  jnb 0xfd12.0x2,0x0aa528
0aa518  mov r12,#0x2b8
0aa51c  mov r13,#0x3f
0aa520  calls 0x0975b4
0aa524  mov r7,r4
0aa526  jmpr cc_UC,0x0aa54a
0aa528  LAB_0aa528: jnb 0xfd12.0x3,0x0aa53c
0aa52c  mov r12,#0x2c4
0aa530  mov r13,#0x3f
0aa534  calls 0x0975b4
0aa538  mov r7,r4
0aa53a  jmpr cc_UC,0x0aa54a
0aa53c  LAB_0aa53c: mov r12,#0x2ac
0aa540  mov r13,#0x3f
0aa544  calls 0x0975b4
0aa548  mov r7,r4
0aa54a  LAB_0aa54a: movb RL4,0xe0ea
0aa54e  cmpb RL4,#0x1
0aa550  jmpr cc_EQ,0x0aa558
0aa552  cmpb RL4,#0xa
0aa556  jmpr cc_NE,0x0aa55e
0aa558  LAB_0aa558: mov r8,#0x4000
0aa55c  jmpr cc_UC,0x0aa56c
0aa55e  LAB_0aa55e: mov r12,#0x5e16
0aa562  mov r13,0xca1a
0aa566  calls 0x097dbc
0aa56a  mov r8,r4
0aa56c  LAB_0aa56c: mov r12,#0x0
0aa56e  mov r13,r8
0aa570  mov r14,r7
0aa572  calls 0x0aa912
0aa576  mov r4,0xc9f4
0aa57a  cmp r4,#0x0
0aa57c  jmpr cc_NE,0x0aa5dc
0aa57e  bset 0xfd2a.0x8
0aa580  jmpr cc_UC,0x0aa5dc
0aa582  LAB_0aa582: mov r12,#0x5e3a
0aa586  movbz r13,0xe2c0
0aa58a  movbz r14,0xd047
0aa58e  calls 0x097e3e
0aa592  mov r9,r4
0aa594  mov r12,#0x1084
0aa598  mov r13,#0x3d
0aa59c  mov r14,0xd04a
0aa5a0  calls 0x09749e
0aa5a4  cmp r9,0xc9f4
0aa5a8  jmpr cc_UGT,0x0aa5ba
0aa5aa  mov r12,#0x2ac
0aa5ae  mov r13,#0x3f
0aa5b2  calls 0x0975b4
0aa5b6  mov r7,r4
0aa5b8  jmpr cc_UC,0x0aa5c8
0aa5ba  LAB_0aa5ba: mov r12,#0x2e8
0aa5be  mov r13,#0x3f
0aa5c2  calls 0x0975b4
0aa5c6  mov r7,r4
0aa5c8  LAB_0aa5c8: mov r12,r9
0aa5ca  mov r13,#0x4000
0aa5ce  mov r14,r7
0aa5d0  calls 0x0aa912
0aa5d4  cmp r9,0xc9f4
0aa5d8  jmpr cc_NE,0x0aa5dc
0aa5da  bset 0xfd2a.0x8
0aa5dc  LAB_0aa5dc: mov r7,[r0+]
0aa5de  mov r8,[r0+]
0aa5e0  mov r9,[r0+]
0aa5e2  rets
*/
