// FUN_0d90a8 @ 0d90a8  (108 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0d90a8(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  
  uVar3 = DAT_00e2c0;
  FUN_0973ea(0x1249,0x3d,uVar3);
  uVar4 = DAT_00d050;
  FUN_097440(0x101e,0x3d,uVar4);
  uVar4 = FUN_0974f2(0x2b4e,0x3f);
  DAT_00d39c = uVar4;
  uVar4 = FUN_098ba0(uVar4,_DAT_0020d4);
  DAT_00d39a = uVar4;
  uVar1 = DAT_00d39e;
  uVar2 = DAT_00d3a0;
  uVar4 = DAT_00d376;
  uVar5 = FUN_0985b8(uVar1,uVar2,uVar4,_DAT_0018e6);
  DAT_00d39e = (short)uVar5;
  DAT_00d3a0 = (short)((uint)uVar5 >> 0x10);
  uVar4 = DAT_00d39a;
  uVar1 = DAT_00d3a0;
  uVar4 = FUN_0984b2(uVar4,uVar1);
  DAT_00d398 = uVar4;
  return;
}


/* ---- disassembly ----
0d90a8  mov r12,#0x1249
0d90ac  mov r13,#0x3d
0d90b0  movbz r14,0xe2c0
0d90b4  calls 0x0973ea
0d90b8  mov r12,#0x101e
0d90bc  mov r13,#0x3d
0d90c0  mov r14,0xd050
0d90c4  calls 0x097440
0d90c8  mov r12,#0x2b4e
0d90cc  mov r13,#0x3f
0d90d0  calls 0x0974f2
0d90d4  mov 0xd39c,r4
0d90d8  mov r12,r4
0d90da  mov r13,0x20d4
0d90de  calls 0x098ba0
0d90e2  mov 0xd39a,r4
0d90e6  mov r12,0xd39e
0d90ea  mov r13,0xd3a0
0d90ee  mov r14,0xd376
0d90f2  mov r15,0x18e6
0d90f6  calls 0x0985b8
0d90fa  mov 0xd39e,r4
0d90fe  mov 0xd3a0,r5
0d9102  mov r12,0xd39a
0d9106  mov r13,0xd3a0
0d910a  calls 0x0984b2
0d910e  mov 0xd398,r4
0d9112  rets
*/
