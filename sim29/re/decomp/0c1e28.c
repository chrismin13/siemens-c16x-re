// FUN_0c1e28 @ 0c1e28  (74 bytes)

void FUN_0c1e28(void)

{
  undefined2 uVar1;
  byte bVar2;
  undefined1 uVar3;
  
  bVar2 = DAT_00e254;
  if (bVar2 < DAT_001ad6) {
    DAT_00e211 = DAT_001a8a;
    return;
  }
  bVar2 = DAT_00e254;
  if (DAT_001ad7 <= bVar2) {
    uVar3 = DAT_00e2c0;
    uVar1 = DAT_00cdfc;
    uVar3 = FUN_097a54(0x7204,uVar3,uVar1);
    DAT_00e211 = uVar3;
    return;
  }
  uVar3 = DAT_00e2c0;
  uVar1 = DAT_00cdfc;
  uVar3 = FUN_097a54(0x71f8,uVar3,uVar1);
  DAT_00e211 = uVar3;
  return;
}


/* ---- disassembly ----
0c1e28  movb RL4,0xe254
0c1e2c  cmpb RL4,0x1ad6
0c1e30  jmpr cc_NC,0x0c1e3c
0c1e32  movb RL5,0x1a8a
0c1e36  movb 0xe211,RL5
0c1e3a  ret
0c1e3c  LAB_0c1e3c: movb RL4,0xe254
0c1e40  cmpb RL4,0x1ad7
0c1e44  jmpr cc_NC,0x0c1e5c
0c1e46  mov r12,#0x71f8
0c1e4a  movbz r13,0xe2c0
0c1e4e  mov r14,0xcdfc
0c1e52  calls 0x097a54
0c1e56  movb 0xe211,RL4
0c1e5a  ret
0c1e5c  LAB_0c1e5c: mov r12,#0x7204
0c1e60  movbz r13,0xe2c0
0c1e64  mov r14,0xcdfc
0c1e68  calls 0x097a54
0c1e6c  movb 0xe211,RL4
0c1e70  ret
*/
