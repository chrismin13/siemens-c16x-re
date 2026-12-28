// FUN_0d8f4e @ 0d8f4e  (68 bytes)

void FUN_0d8f4e(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  
  uVar5 = DAT_00fd82;
  if ((uVar5 & 2) == 0) {
    sVar6 = DAT_00d1b6;
    uVar4 = DAT_00e30e;
    sVar6 = FUN_097c9a(0x7b46,sVar6 + -0x8000,uVar4);
    sVar6 = sVar6 + -0x8000;
    DAT_00d38e = sVar6;
    sVar1 = DAT_00d38a;
    sVar2 = DAT_00d38a;
    if (sVar6 - sVar2 < 0 == SBORROW2(sVar6,sVar1)) {
      DAT_00d38a = sVar6;
      return;
    }
    uVar7 = DAT_00d38a;
    uVar3 = DAT_00d38e;
    uVar7 = FUN_0985e2(uVar7,uVar3,(ushort)DAT_0020bc << 8);
    DAT_00d38a = uVar7;
  }
  return;
}


/* ---- disassembly ----
0d8f4e  jb 0xfd82.0x1,0x0d8f90
0d8f52  mov r12,#0x7b46
0d8f56  mov r13,0xd1b6
0d8f5a  add r13,#0x8000
0d8f5e  movbz r14,0xe30e
0d8f62  calls 0x097c9a
0d8f66  add r4,#0x8000
0d8f6a  mov 0xd38e,r4
0d8f6e  cmp r4,0xd38a
0d8f72  jmpr cc_SLT,0x0d8f7a
0d8f74  mov 0xd38a,r4
0d8f78  rets
0d8f7a  LAB_0d8f7a: mov r12,0xd38a
0d8f7e  mov r13,0xd38e
0d8f82  movbz r14,0x20bc
0d8f86  shl r14,#0x8
0d8f88  calls 0x0985e2
0d8f8c  mov 0xd38a,r4
0d8f90  LAB_0d8f90: rets
*/
