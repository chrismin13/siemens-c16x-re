// FUN_0d8d36 @ 0d8d36  (196 bytes)

void FUN_0d8d36(void)

{
  short sVar1;
  short sVar2;
  undefined1 uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined4 uVar8;
  
  sVar5 = DAT_00d37a;
  if ((sVar5 != 0) && (uVar4 = DAT_00fd30, (uVar4 & 0x8000) != 0)) {
    uVar3 = DAT_00e310;
    FUN_0973ea(0xb87,0x3d,uVar3);
    sVar5 = FUN_0975b4(0x294e,0x3f);
    sVar5 = sVar5 + -0x8000;
    sVar1 = DAT_00d37a;
    sVar2 = DAT_00d37a;
    if (sVar5 - sVar2 < 0 == SBORROW2(sVar5,sVar1)) {
      sVar1 = DAT_00d37a;
      DAT_00d37a = sVar1 - sVar5;
    }
    else {
      DAT_00d37a = 0;
    }
  }
  uVar7 = DAT_00d198;
  FUN_09749e(0x1192,0x3d,uVar7);
  uVar7 = DAT_00d04c;
  FUN_097440(0x3b0,0x3d,uVar7);
  sVar5 = FUN_0974f2(0x27ce,0x3f);
  uVar7 = DAT_00d37e;
  uVar6 = DAT_00d380;
  uVar8 = FUN_0985b8(uVar7,uVar6,sVar5 + -0x8000,(ushort)DAT_0018ec << 8);
  DAT_00d37e = (short)uVar8;
  DAT_00d380 = (short)((uint)uVar8 >> 0x10);
  uVar6 = DAT_00d380;
  uVar7 = DAT_00d378;
  uVar6 = FUN_0984b2(uVar6,uVar7);
  uVar7 = DAT_00d37a;
  uVar6 = FUN_0984b2(uVar6,uVar7);
  uVar7 = DAT_00c2cc;
  uVar7 = FUN_0984b2(uVar6,uVar7);
  DAT_00d37c = uVar7;
  uVar4 = DAT_00fd82;
  if (((uVar4 & 1) == 0) && (sVar5 = DAT_00d04c, sVar5 != 0)) {
    uVar4 = DAT_00fd82;
    DAT_00fd82 = uVar4 | 1;
  }
  return;
}


/* ---- disassembly ----
0d8d36  mov [-r0],r9
0d8d38  mov r4,0xd37a
0d8d3c  cmp r4,#0x0
0d8d3e  jmpr cc_EQ,0x0d8d76
0d8d40  jnb 0xfd30.0xf,0x0d8d76
0d8d44  mov r12,#0xb87
0d8d48  mov r13,#0x3d
0d8d4c  movbz r14,0xe310
0d8d50  calls 0x0973ea
0d8d54  mov r12,#0x294e
0d8d58  mov r13,#0x3f
0d8d5c  calls 0x0975b4
0d8d60  mov r9,r4
0d8d62  add r9,#0x8000
0d8d66  cmp r9,0xd37a
0d8d6a  jmpr cc_SGE,0x0d8d72
0d8d6c  mov 0xd37a,0xff1c
0d8d70  jmpr cc_UC,0x0d8d76
0d8d72  LAB_0d8d72: sub 0xd37a,r9
0d8d76  LAB_0d8d76: mov r12,#0x1192
0d8d7a  mov r13,#0x3d
0d8d7e  mov r14,0xd198
0d8d82  calls 0x09749e
0d8d86  mov r12,#0x3b0
0d8d8a  mov r13,#0x3d
0d8d8e  mov r14,0xd04c
0d8d92  calls 0x097440
0d8d96  mov r12,#0x27ce
0d8d9a  mov r13,#0x3f
0d8d9e  calls 0x0974f2
0d8da2  mov r9,r4
0d8da4  add r9,#0x8000
0d8da8  mov r12,0xd37e
0d8dac  mov r13,0xd380
0d8db0  mov r14,r9
0d8db2  movbz r15,0x18ec
0d8db6  shl r15,#0x8
0d8db8  calls 0x0985b8
0d8dbc  mov 0xd37e,r4
0d8dc0  mov 0xd380,r5
0d8dc4  mov r12,0xd380
0d8dc8  mov r13,0xd378
0d8dcc  calls 0x0984b2
0d8dd0  mov r12,r4
0d8dd2  mov r13,0xd37a
0d8dd6  calls 0x0984b2
0d8dda  mov r12,r4
0d8ddc  mov r13,0xc2cc
0d8de0  calls 0x0984b2
0d8de4  mov 0xd37c,r4
0d8de8  jb 0xfd82.0x0,0x0d8df6
0d8dec  mov r5,0xd04c
0d8df0  cmp r5,#0x0
0d8df2  jmpr cc_EQ,0x0d8df6
0d8df4  bset 0xfd82.0x0
0d8df6  LAB_0d8df6: mov r9,[r0+]
0d8df8  rets
*/
