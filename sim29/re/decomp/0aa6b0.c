// FUN_0aa6b0 @ 0aa6b0  (86 bytes)

void FUN_0aa6b0(void)

{
  int iVar1;
  undefined1 uVar2;
  short sVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  
  uVar2 = DAT_00e30e;
  uVar5 = FUN_0979ca(0x5e46,uVar2);
  uVar4 = DAT_00e2c0;
  uVar2 = DAT_00d046._1_1_;
  uVar6 = FUN_097e3e(0x5de6,uVar4,uVar2);
  uVar7 = FUN_098bee(uVar6,uVar5);
  uVar6 = DAT_00ca10;
  uVar8 = FUN_098c20(uVar6,uVar7);
  sVar3 = DAT_00d198;
  iVar1 = (uint)(ushort)(sVar3 << 2) * (uint)uVar8;
  uVar6 = FUN_09888e((short)iVar1,(short)((uint)iVar1 >> 0x10),0xc0);
  DAT_00ca08 = uVar6;
  return;
}


/* ---- disassembly ----
0aa6b0  mov [-r0],r9
0aa6b2  mov r12,#0x5e46
0aa6b6  movbz r13,0xe30e
0aa6ba  calls 0x0979ca
0aa6be  movbz r4,RL4
0aa6c0  mov [-r0],r4
0aa6c2  mov r12,#0x5de6
0aa6c6  movbz r13,0xe2c0
0aa6ca  movbz r14,0xd047
0aa6ce  calls 0x097e3e
0aa6d2  mov r12,r4
0aa6d4  mov r13,[r0+]
0aa6d6  calls 0x098bee
0aa6da  mov r13,r4
0aa6dc  mov r12,0xca10
0aa6e0  calls 0x098c20
0aa6e4  mov r9,r4
0aa6e6  mov r12,0xd198
0aa6ea  shl r12,#0x2
0aa6ec  mulu r12,r9
0aa6ee  mov r13,0xfe0c
0aa6f2  mov r12,0xfe0e
0aa6f6  mov r14,#0xc0
0aa6fa  calls 0x09888e
0aa6fe  mov 0xca08,r4
0aa702  mov r9,[r0+]
0aa704  rets
*/
