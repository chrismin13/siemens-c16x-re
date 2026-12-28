// FUN_0d8cd2 @ 0d8cd2  (100 bytes)

void FUN_0d8cd2(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  short sVar7;
  
  FUN_0d8f92();
  uVar6 = DAT_00d37c;
  uVar3 = DAT_00d390;
  uVar6 = FUN_0984b2(uVar6,uVar3);
  DAT_00d382 = uVar6;
  uVar6 = DAT_00d198;
  FUN_09749e(0x80a,0x3d,uVar6);
  uVar4 = DAT_00e30e;
  FUN_09738c(0xb9a,0x3d,uVar4);
  sVar7 = FUN_0974f2(0x2682,0x3f);
  sVar7 = sVar7 + -0x8000;
  sVar1 = DAT_00d382;
  sVar2 = DAT_00d382;
  if (sVar7 == sVar2 || sVar7 - sVar2 < 0 != SBORROW2(sVar7,sVar1)) {
    uVar5 = DAT_00fd80;
    DAT_00fd80 = uVar5 & 0x7fff;
    uVar6 = DAT_00d382;
    DAT_00d376 = uVar6;
  }
  else {
    uVar5 = DAT_00fd80;
    DAT_00fd80 = uVar5 | 0x8000;
    DAT_00d376 = sVar7;
  }
  return;
}


/* ---- disassembly ----
0d8cd2  mov [-r0],r9
0d8cd4  calls 0x0d8f92
0d8cd8  mov r12,0xd37c
0d8cdc  mov r13,0xd390
0d8ce0  calls 0x0984b2
0d8ce4  mov 0xd382,r4
0d8ce8  mov r12,#0x80a
0d8cec  mov r13,#0x3d
0d8cf0  mov r14,0xd198
0d8cf4  calls 0x09749e
0d8cf8  mov r12,#0xb9a
0d8cfc  mov r13,#0x3d
0d8d00  movbz r14,0xe30e
0d8d04  calls 0x09738c
0d8d08  mov r12,#0x2682
0d8d0c  mov r13,#0x3f
0d8d10  calls 0x0974f2
0d8d14  mov r9,r4
0d8d16  add r9,#0x8000
0d8d1a  cmp r9,0xd382
0d8d1e  jmpr cc_SLE,0x0d8d28
0d8d20  bset 0xfd80.0xf
0d8d22  mov 0xd376,r9
0d8d26  jmpr cc_UC,0x0d8d32
0d8d28  LAB_0d8d28: bclr 0xfd80.0xf
0d8d2a  mov r4,0xd382
0d8d2e  mov 0xd376,r4
0d8d32  LAB_0d8d32: mov r9,[r0+]
0d8d34  rets
*/
