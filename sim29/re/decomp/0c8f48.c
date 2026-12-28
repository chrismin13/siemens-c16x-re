// FUN_0c8f48 @ 0c8f48  (80 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0c8f48(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  sVar1 = DAT_00d046;
  sVar2 = DAT_00d0e4;
  DAT_00d0de = sVar1 - sVar2;
  uVar4 = DAT_00d046;
  DAT_00d0e4 = uVar4;
  sVar1 = DAT_00d0de;
  sVar2 = DAT_00d0de;
  if (_DAT_001baa - sVar2 < 0 == SBORROW2(_DAT_001baa,sVar1)) {
    uVar3 = DAT_00d0e0;
    uVar4 = DAT_00d046;
    uVar4 = FUN_098580(uVar3,uVar4,(ushort)DAT_001ba8 << 8);
    DAT_00d0e0 = uVar4;
  }
  else {
    uVar4 = DAT_00d046;
    DAT_00d0e0 = uVar4;
  }
  uVar3 = DAT_00d0e0;
  uVar4 = DAT_00d046;
  uVar4 = FUN_09909e(uVar3,uVar4);
  DAT_00d0e2 = uVar4;
  return;
}


/* ---- disassembly ----
0c8f48  mov r4,0xd046
0c8f4c  sub r4,0xd0e4
0c8f50  mov 0xd0de,r4
0c8f54  mov r5,0xd046
0c8f58  mov 0xd0e4,r5
0c8f5c  mov r2,0x1baa
0c8f60  cmp r2,0xd0de
0c8f64  jmpr cc_SGE,0x0c8f70
0c8f66  mov r3,0xd046
0c8f6a  mov 0xd0e0,r3
0c8f6e  jmpr cc_UC,0x0c8f86
0c8f70  LAB_0c8f70: mov r12,0xd0e0
0c8f74  mov r13,0xd046
0c8f78  movbz r14,0x1ba8
0c8f7c  shl r14,#0x8
0c8f7e  calls 0x098580
0c8f82  mov 0xd0e0,r4
0c8f86  LAB_0c8f86: mov r12,0xd0e0
0c8f8a  mov r13,0xd046
0c8f8e  calls 0x09909e
0c8f92  mov 0xd0e2,r4
0c8f96  rets
*/
