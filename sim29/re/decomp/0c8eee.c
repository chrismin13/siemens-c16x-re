// FUN_0c8eee @ 0c8eee  (64 bytes)

void FUN_0c8eee(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  if (DAT_002230 == '\0') {
    uVar2 = DAT_00c8ea;
    DAT_00d0d8 = uVar2;
  }
  else {
    DAT_00d0d8 = 0;
  }
  if (DAT_00228e == '\0') {
    uVar2 = DAT_00d04a;
    uVar1 = FUN_097dbc(0x74ee,uVar2);
    uVar2 = DAT_00d0d8;
    uVar2 = FUN_09909e(uVar2,uVar1);
    DAT_00d0d6 = uVar2;
    return;
  }
  DAT_00d0d6 = 0;
  return;
}


/* ---- disassembly ----
0c8eee  movb RL4,0x2230
0c8ef2  cmpb RL4,#0x0
0c8ef4  jmpr cc_EQ,0x0c8efc
0c8ef6  mov 0xd0d8,0xff1c
0c8efa  jmpr cc_UC,0x0c8f04
0c8efc  LAB_0c8efc: mov r4,0xc8ea
0c8f00  mov 0xd0d8,r4
0c8f04  LAB_0c8f04: movb RL4,0x228e
0c8f08  cmpb RL4,#0x0
0c8f0a  jmpr cc_EQ,0x0c8f12
0c8f0c  mov 0xd0d6,0xff1c
0c8f10  rets
0c8f12  LAB_0c8f12: mov r12,#0x74ee
0c8f16  mov r13,0xd04a
0c8f1a  calls 0x097dbc
0c8f1e  mov r13,r4
0c8f20  mov r12,0xd0d8
0c8f24  calls 0x09909e
0c8f28  mov 0xd0d6,r4
0c8f2c  rets
*/
