// FUN_0c3dc6 @ 0c3dc6  (492 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0c3dc6(void)

{
  short sVar1;
  short sVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  ushort uVar9;
  
  sVar1 = DAT_00d008;
  uVar8 = DAT_00fdae;
  if ((uVar8 & 2) == 0) {
    *(undefined2 *)(uint3)(sVar1 + 0x10) = 0;
  }
  else {
    uVar8 = *(ushort *)(uint3)(sVar1 + 0x10U);
    if (uVar8 < 8) {
                    /* WARNING: Could not emulate address calculation at 0x0c3df0 */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)(uVar8 * 2 + 0x72bc & 0x3fff) | 0xc0000))();
      return;
    }
    *(undefined2 *)(uint3)(sVar1 + 0x10U) = 0;
  }
  if (*(ushort *)(uint3)(sVar1 + 0x10) < 8) {
                    /* WARNING: Could not emulate address calculation at 0x0c4028 */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)(*(ushort *)(uint3)(sVar1 + 0x10) * 2 + 0x72cc & 0x3fff) | 0xc0000)
    )();
    return;
  }
  uVar8 = DAT_00d0fa;
  if (uVar8 < _DAT_001bfc) {
    *(undefined2 *)(uint3)(sVar1 + 0x1c) = *(undefined2 *)(uint3)(sVar1 + 0x20);
  }
  else {
    uVar8 = DAT_00d0fa;
    if (_DAT_001bf6 < uVar8) {
      *(undefined2 *)(uint3)(sVar1 + 0x1c) = *(undefined2 *)(uint3)(sVar1 + 0x22);
    }
    else {
      uVar5 = FUN_09909e(_DAT_001bf6,_DAT_001bfc);
      uVar6 = FUN_09904a(*(undefined2 *)(uint3)(sVar1 + 0x22),*(undefined2 *)(uint3)(sVar1 + 0x20));
      uVar7 = DAT_00d0fa;
      uVar7 = FUN_09909e(uVar7,_DAT_001bfc);
      uVar7 = FUN_098924(uVar7,uVar6,uVar5);
      uVar7 = FUN_0984b2(*(undefined2 *)(uint3)(sVar1 + 0x20),uVar7);
      *(undefined2 *)(uint3)(sVar1 + 0x1c) = uVar7;
    }
  }
  bVar3 = DAT_00e30e;
  if (DAT_001c07 < bVar3) {
    uVar4 = DAT_00e2c0;
    uVar4 = FUN_0979ca(0x7294,uVar4);
    uVar7 = FUN_098e22(*(undefined2 *)(uint3)(sVar1 + 0x16),uVar4);
    *(undefined2 *)(uint3)(sVar1 + 0x12) = uVar7;
    uVar4 = DAT_00e2c0;
    uVar4 = FUN_0979ca(0x729c,uVar4);
    uVar7 = FUN_098e22(*(undefined2 *)(uint3)(sVar1 + 0x1c),uVar4);
    *(undefined2 *)(uint3)(sVar1 + 0x1e) = uVar7;
  }
  else {
    uVar4 = DAT_00e2c0;
    uVar8 = FUN_0979ca(0x7294,uVar4);
    uVar4 = DAT_00e30e;
    uVar9 = FUN_097a54(0x727c,uVar4,*(undefined2 *)(uint3)(sVar1 + 0x16));
    uVar7 = FUN_098cfc(*(undefined2 *)(uint3)(sVar1 + 0x16),(uVar8 & 0xff) * (uVar9 & 0xff));
    *(undefined2 *)(uint3)(sVar1 + 0x12) = uVar7;
    uVar4 = DAT_00e2c0;
    uVar8 = FUN_0979ca(0x729c,uVar4);
    uVar4 = DAT_00e30e;
    uVar9 = FUN_097a54(0x7288,uVar4,*(undefined2 *)(uint3)(sVar1 + 0x1c));
    uVar7 = FUN_098cfc(*(undefined2 *)(uint3)(sVar1 + 0x1c),(uVar8 & 0xff) * (uVar9 & 0xff));
    *(undefined2 *)(uint3)(sVar1 + 0x1e) = uVar7;
  }
  sVar2 = DAT_00d0fa;
  uVar7 = FUN_0986d2(*(undefined2 *)(uint3)(sVar1 + 0x12),sVar2 << 1);
  *(undefined2 *)(uint3)(sVar1 + 0x14) = uVar7;
  uVar8 = DAT_00fdaa;
  if (((uVar8 & 0x1000) != 0) && (uVar8 = DAT_00fd30, (uVar8 & 0x8000) != 0)) {
    uVar7 = FUN_0984b2(*(short *)(uint3)(sVar1 + 0x1e) / 2,*(undefined2 *)(uint3)(sVar1 + 0x14));
    *(undefined2 *)(uint3)(sVar1 + 0x2c) = uVar7;
  }
  uVar8 = DAT_00fdae;
  if ((uVar8 & 2) != 0) {
    uVar8 = DAT_00fdb6;
    if ((uVar8 & 2) != 0) {
      uVar8 = DAT_00fdb6;
      DAT_00fdb6 = uVar8 | 1;
    }
    uVar8 = DAT_00fdb6;
    if ((uVar8 & 4) != 0) {
      uVar8 = DAT_00fdb6;
      DAT_00fdb6 = uVar8 & 0xfffe;
      uVar8 = DAT_00fdb6;
      DAT_00fdb6 = uVar8 & 0xfffd;
      *(undefined1 *)(uint3)(sVar1 + 0x2e) = 0;
    }
    uVar8 = DAT_00ce52;
    DAT_00d00a = uVar8;
    uVar9 = DAT_00fdb6;
    if ((uVar9 & 2) != 0) {
      if (uVar8 < _DAT_001ea2) {
        uVar8 = DAT_00fd48;
        DAT_00fd48 = uVar8 & 0xfbff;
      }
      else {
        uVar8 = DAT_00fd48;
        DAT_00fd48 = uVar8 | 0x400;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0c3dc6  mov [-r0],r9
0c3dc8  mov [-r0],r8
0c3dca  mov [-r0],r7
0c3dcc  mov [-r0],r6
0c3dce  sub r0,#0x6
0c3dd0  mov r9,0xd008
0c3dd4  jb 0xfdae.0x1,0x0c3ddc
0c3dd8  jmpa cc_UC,0x0c4012
0c3ddc  LAB_0c3ddc: mov r1,r9
0c3dde  add r1,#0x10
0c3de2  mov r4,[r1]
0c3de4  cmp r4,#0x7
0c3de6  jmpa cc_UGT,0x0c400c
0c3dea  shl r4,#0x1
0c3dec  add r4,#0x72bc
0c3df0  mov r4,[r4]
0c3df2  jmpi cc_UC,[r4]
0c400c  LAB_0c400c: mov r4,#0x0
0c400e  mov [r1],r4
0c4010  jmpr cc_UC,0x0c4018
0c4012  LAB_0c4012: mov r4,#0x0
0c4014  mov [r9+#0x10],r4
0c4018  LAB_0c4018: mov r4,[r9+#0x10]
0c401c  cmp r4,#0x7
0c401e  jmpa cc_UGT,0x0c43a4
0c4022  shl r4,#0x1
0c4024  add r4,#0x72cc
0c4028  mov r4,[r4]
0c402a  jmpi cc_UC,[r4]
0c43a4  LAB_0c43a4: mov r4,0xd0fa
0c43a8  cmp r4,0x1bfc
0c43ac  jmpr cc_NC,0x0c43b8
0c43ae  mov r5,[r9+#0x20]
0c43b2  mov [r9+#0x1c],r5
0c43b6  jmpr cc_UC,0x0c4410
0c43b8  LAB_0c43b8: mov r4,0xd0fa
0c43bc  cmp r4,0x1bf6
0c43c0  jmpr cc_ULE,0x0c43cc
0c43c2  mov r5,[r9+#0x22]
0c43c6  mov [r9+#0x1c],r5
0c43ca  jmpr cc_UC,0x0c4410
0c43cc  LAB_0c43cc: mov r12,0x1bf6
0c43d0  mov r13,0x1bfc
0c43d4  calls 0x09909e
0c43d8  mov [-r0],r4
0c43da  mov r12,[r9+#0x22]
0c43de  mov r4,r9
0c43e0  add r4,#0x20
0c43e4  mov r13,[r4]
0c43e6  calls 0x09904a
0c43ea  mov [-r0],r4
0c43ec  mov r12,0xd0fa
0c43f0  mov r13,0x1bfc
0c43f4  calls 0x09909e
0c43f8  mov r12,r4
0c43fa  mov r13,[r0+]
0c43fc  mov r14,[r0+]
0c43fe  calls 0x098924
0c4402  mov r13,r4
0c4404  mov r12,[r9+#0x20]
0c4408  calls 0x0984b2
0c440c  mov [r9+#0x1c],r4
0c4410  LAB_0c4410: movb RL4,0xe30e
0c4414  cmpb RL4,0x1c07
0c4418  jmpr cc_UGT,0x0c4498
0c441a  mov r12,#0x7294
0c441e  movbz r13,0xe2c0
0c4422  calls 0x0979ca
0c4426  movbz r4,RL4
0c4428  mov [-r0],r4
0c442a  mov r12,#0x727c
0c442e  movbz r13,0xe30e
0c4432  mov r4,r9
0c4434  add r4,#0x16
0c4438  mov r14,[r4]
0c443a  calls 0x097a54
0c443e  movbz r4,RL4
0c4440  mov r5,[r0+]
0c4442  mul r5,r4
0c4444  mov r5,0xfe0e
0c4448  mov [-r0],r5
0c444a  mov r12,[r9+#0x16]
0c444e  mov r13,[r0+]
0c4450  calls 0x098cfc
0c4454  mov [r9+#0x12],r4
0c4458  mov r12,#0x729c
0c445c  movbz r13,0xe2c0
0c4460  calls 0x0979ca
0c4464  movbz r4,RL4
0c4466  mov [-r0],r4
0c4468  mov r12,#0x7288
0c446c  movbz r13,0xe30e
0c4470  mov r4,r9
0c4472  add r4,#0x1c
0c4476  mov r14,[r4]
0c4478  calls 0x097a54
0c447c  movbz r4,RL4
0c447e  mov r5,[r0+]
0c4480  mul r5,r4
0c4482  mov r5,0xfe0e
0c4486  mov [-r0],r5
0c4488  mov r12,[r9+#0x1c]
0c448c  mov r13,[r0+]
0c448e  calls 0x098cfc
0c4492  mov [r9+#0x1e],r4
0c4496  jmpr cc_UC,0x0c44cc
0c4498  LAB_0c4498: mov r12,#0x7294
0c449c  movbz r13,0xe2c0
0c44a0  calls 0x0979ca
0c44a4  movbz r13,RL4
0c44a6  mov r12,[r9+#0x16]
0c44aa  calls 0x098e22
0c44ae  mov [r9+#0x12],r4
0c44b2  mov r12,#0x729c
0c44b6  movbz r13,0xe2c0
0c44ba  calls 0x0979ca
0c44be  movbz r13,RL4
0c44c0  mov r12,[r9+#0x1c]
0c44c4  calls 0x098e22
0c44c8  mov [r9+#0x1e],r4
0c44cc  LAB_0c44cc: mov r12,[r9+#0x12]
0c44d0  mov r13,0xd0fa
0c44d4  shl r13,#0x1
0c44d6  calls 0x0986d2
0c44da  mov r5,r9
0c44dc  add r5,#0x14
0c44e0  mov [r5],r4
0c44e2  jnb 0xfdaa.0xc,0x0c4506
0c44e6  jnb 0xfd30.0xf,0x0c4506
0c44ea  mov r12,[r9+#0x1e]
0c44ee  mov r4,#0x2
0c44f0  mov 0xfe0e,r12
0c44f4  div r4
0c44f6  mov r12,0xfe0e
0c44fa  mov r13,[r9+#0x14]
0c44fe  calls 0x0984b2
0c4502  mov [r9+#0x2c],r4
0c4506  LAB_0c4506: jnb 0xfdae.0x1,0x0c4536
0c450a  jnb 0xfdb6.0x1,0x0c4510
0c450e  bset 0xfdb6.0x0
0c4510  LAB_0c4510: jnb 0xfdb6.0x2,0x0c451e
0c4514  bclr 0xfdb6.0x0
0c4516  bclr 0xfdb6.0x1
0c4518  movb RL4,#0x0
0c451a  movb [r9+#0x2e],RL4
0c451e  LAB_0c451e: mov r4,0xce52
0c4522  mov 0xd00a,r4
0c4526  jnb 0xfdb6.0x1,0x0c4536
0c452a  cmp r4,0x1ea2
0c452e  jmpr cc_C,0x0c4534
0c4530  bset 0xfd48.0xa
0c4532  jmpr cc_UC,0x0c4536
0c4534  LAB_0c4534: bclr 0xfd48.0xa
0c4536  LAB_0c4536: add r0,#0x6
0c4538  mov r6,[r0+]
0c453a  mov r7,[r0+]
0c453c  mov r8,[r0+]
0c453e  mov r9,[r0+]
0c4540  rets
*/
