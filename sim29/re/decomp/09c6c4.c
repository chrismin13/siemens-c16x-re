// FUN_09c6c4 @ 09c6c4  (238 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09c6c4(void)

{
  short sVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  short sVar7;
  short sVar8;
  
  uVar3 = DAT_00fd14;
  if (((uVar3 & 0x40) == 0) || (sVar8 = DAT_00c8b8, sVar8 != 0)) {
    uVar3 = DAT_00fd14;
    if ((uVar3 & 0x20) == 0) {
      uVar6 = DAT_00c8b8;
      sVar8 = FUN_09910c(uVar6,_DAT_002086);
      if (sVar8 < 1) {
        sVar8 = 0;
      }
      DAT_00c8b8 = sVar8;
    }
    else {
      uVar3 = DAT_00fdf4;
      if ((uVar3 & 8) == 0) {
        uVar2 = DAT_00e062;
        uVar4 = FUN_09836c(0x506e,uVar2);
        uVar2 = DAT_00e30e;
        uVar5 = FUN_0979ca(0x505e,uVar2);
        uVar2 = DAT_00e2c0;
        uVar6 = DAT_00d3ba;
        sVar8 = FUN_097b7c(0x5046,uVar2,uVar6);
        uVar6 = FUN_098e22(sVar8 + -0x8000,uVar5);
        uVar6 = FUN_098e22(uVar6,uVar4);
        DAT_00c8b6 = uVar6;
      }
      else {
        uVar2 = DAT_00e063;
        uVar4 = FUN_09836c(0x5076,uVar2);
        uVar2 = DAT_00e30e;
        uVar5 = FUN_0979ca(0x5066,uVar2);
        uVar2 = DAT_00e2c0;
        uVar6 = DAT_00d3ba;
        sVar8 = FUN_097b7c(0x5052,uVar2,uVar6);
        uVar6 = FUN_098e22(sVar8 + -0x8000,uVar5);
        uVar6 = FUN_098e22(uVar6,uVar4);
        DAT_00c8b6 = uVar6;
      }
      uVar6 = DAT_00c8b8;
      sVar7 = FUN_098570(_DAT_002088,uVar6);
      sVar8 = DAT_00c8b6;
      sVar1 = DAT_00c8b6;
      if (sVar7 != sVar1 && sVar7 - sVar1 < 0 == SBORROW2(sVar7,sVar8)) {
        sVar7 = DAT_00c8b6;
      }
      DAT_00c8b8 = sVar7;
    }
  }
  return;
}


/* ---- disassembly ----
09c6c4  mov [-r0],r9
09c6c6  jnb 0xfd14.0x6,0x09c6d2
09c6ca  mov r4,0xc8b8
09c6ce  cmp r4,#0x0
09c6d0  jmpr cc_EQ,0x09c7ae
09c6d2  LAB_09c6d2: jnb 0xfd14.0x5,0x09c790
09c6d6  jnb 0xfdf4.0x3,0x09c724
09c6da  mov r12,#0x5076
09c6de  movbz r13,0xe063
09c6e2  calls 0x09836c
09c6e6  movbz r4,RL4
09c6e8  mov [-r0],r4
09c6ea  mov r12,#0x5066
09c6ee  movbz r13,0xe30e
09c6f2  calls 0x0979ca
09c6f6  movbz r4,RL4
09c6f8  mov [-r0],r4
09c6fa  mov r12,#0x5052
09c6fe  movbz r13,0xe2c0
09c702  mov r14,0xd3ba
09c706  calls 0x097b7c
09c70a  mov r12,r4
09c70c  add r12,#0x8000
09c710  mov r13,[r0+]
09c712  calls 0x098e22
09c716  mov r12,r4
09c718  mov r13,[r0+]
09c71a  calls 0x098e22
09c71e  mov 0xc8b6,r4
09c722  jmpr cc_UC,0x09c76c
09c724  LAB_09c724: mov r12,#0x506e
09c728  movbz r13,0xe062
09c72c  calls 0x09836c
09c730  movbz r4,RL4
09c732  mov [-r0],r4
09c734  mov r12,#0x505e
09c738  movbz r13,0xe30e
09c73c  calls 0x0979ca
09c740  movbz r4,RL4
09c742  mov [-r0],r4
09c744  mov r12,#0x5046
09c748  movbz r13,0xe2c0
09c74c  mov r14,0xd3ba
09c750  calls 0x097b7c
09c754  mov r12,r4
09c756  add r12,#0x8000
09c75a  mov r13,[r0+]
09c75c  calls 0x098e22
09c760  mov r12,r4
09c762  mov r13,[r0+]
09c764  calls 0x098e22
09c768  mov 0xc8b6,r4
09c76c  LAB_09c76c: mov r12,0x2088
09c770  mov r13,0xc8b8
09c774  calls 0x098570
09c778  mov r9,r4
09c77a  cmp r9,0xc8b6
09c77e  jmpr cc_SLE,0x09c788
09c780  jmpr cc_UC,0x09c782
09c782  LAB_09c782: mov r4,0xc8b6
09c786  jmpr cc_UC,0x09c78a
09c788  LAB_09c788: mov r4,r9
09c78a  LAB_09c78a: mov 0xc8b8,r4
09c78e  jmpr cc_UC,0x09c7ae
09c790  LAB_09c790: mov r12,0xc8b8
09c794  mov r13,0x2086
09c798  calls 0x09910c
09c79c  mov r9,r4
09c79e  cmp r9,#0x0
09c7a0  jmpr cc_SLE,0x09c7a8
09c7a2  jmpr cc_UC,0x09c7a4
09c7a4  LAB_09c7a4: mov r4,r9
09c7a6  jmpr cc_UC,0x09c7aa
09c7a8  LAB_09c7a8: mov r4,#0x0
09c7aa  LAB_09c7aa: mov 0xc8b8,r4
09c7ae  LAB_09c7ae: mov r9,[r0+]
09c7b0  rets
*/
