// FUN_0d46a4 @ 0d46a4  (156 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_0d46a4(void)

{
  int iVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  ushort uVar7;
  uint uVar8;
  
  uVar3 = DAT_00e30e;
  uVar5 = FUN_09808a(0x7922,uVar3);
  uVar7 = DAT_00fd76;
  if ((uVar7 & 0x2000) == 0) {
    DAT_00d2ba = uVar5;
  }
  else {
    uVar5 = FUN_098bee(uVar5,DAT_001c09);
    DAT_00d2ba = uVar5;
  }
  bVar2 = DAT_00e2ef;
  bVar4 = DAT_00e315;
  uVar5 = DAT_00d2ba;
  uVar5 = FUN_098cda(uVar5,(ushort)bVar2 * (ushort)bVar4,0xe);
  DAT_00d2bc = uVar5;
  bVar2 = DAT_00e004;
  bVar4 = DAT_00e31b;
  uVar5 = FUN_098cda(uVar5,(ushort)bVar2 * (ushort)bVar4,0xd);
  DAT_00d2bc = uVar5;
  uVar8 = FUN_098c20(uVar5,_DAT_0019da);
  uVar7 = (ushort)(uVar8 >> 0x10);
  uVar6 = (ushort)uVar8;
  DAT_00d2b8 = uVar6;
  if (uVar6 < 0xaaaa) {
    iVar1 = (uVar8 & 0xffff) * 0xc000;
    uVar7 = uVar6 / 0xaaab;
    DAT_00f8d8 = (ushort)iVar1 >> 0xf | (short)((uint)iVar1 >> 0x10) << 1;
  }
  else {
    DAT_00f8d8 = 0xffff;
  }
  return uVar7;
}


/* ---- disassembly ----
0d46a4  mov [-r0],r9
0d46a6  mov r12,#0x7922
0d46aa  movbz r13,0xe30e
0d46ae  calls 0x09808a
0d46b2  mov r9,r4
0d46b4  jnb 0xfd76.0xd,0x0d46c8
0d46b8  mov r12,r9
0d46ba  movbz r13,0x1c09
0d46be  calls 0x098bee
0d46c2  mov 0xd2ba,r4
0d46c6  jmpr cc_UC,0x0d46cc
0d46c8  LAB_0d46c8: mov 0xd2ba,r9
0d46cc  LAB_0d46cc: movbz r9,0xe2ef
0d46d0  movbz r4,0xe315
0d46d4  mulu r9,r4
0d46d6  mov r9,0xfe0e
0d46da  mov r12,0xd2ba
0d46de  mov r13,r9
0d46e0  mov r14,#0xe
0d46e2  calls 0x098cda
0d46e6  mov 0xd2bc,r4
0d46ea  movbz r9,0xe004
0d46ee  movbz r5,0xe31b
0d46f2  mulu r9,r5
0d46f4  mov r9,0xfe0e
0d46f8  mov r12,r4
0d46fa  mov r13,r9
0d46fc  mov r14,#0xd
0d46fe  calls 0x098cda
0d4702  mov 0xd2bc,r4
0d4706  mov r12,r4
0d4708  mov r13,0x19da
0d470c  calls 0x098c20
0d4710  mov 0xd2b8,r4
0d4714  cmp r4,#0xaaa9
0d4718  jmpr cc_UGT,0x0d4738
0d471a  mov r2,#0xc000
0d471e  mulu r4,r2
0d4720  mov r5,0xfe0c
0d4724  mov r4,0xfe0e
0d4728  mov r2,r5
0d472a  shr r4,#0xf
0d472c  shr r5,#0xf
0d472e  shl r2,#0x1
0d4730  or r4,r2
0d4732  mov 0xf8d8,r4
0d4736  jmpr cc_UC,0x0d473c
0d4738  LAB_0d4738: mov 0xf8d8,0xff1e
0d473c  LAB_0d473c: mov r9,[r0+]
0d473e  rets
*/
