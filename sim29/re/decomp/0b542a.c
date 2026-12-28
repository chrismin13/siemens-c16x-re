// FUN_0b542a @ 0b542a  (76 bytes)

void FUN_0b542a(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 auStack_2 [2];
  
  bVar2 = DAT_00d7e0;
  if (bVar2 < 2) {
    cVar1 = DAT_00d7df;
    if (cVar1 == '\0') {
      FUN_0b558e();
    }
  }
  else {
    DAT_00d7e6 = DAT_001967;
    bVar2 = DAT_00d7f8;
    DAT_00d7f8 = bVar2 | 0x10;
    FUN_09aad2((short)&DAT_00d7e1,auStack_2,1);
    uVar3 = DAT_00fdec;
    if ((uVar3 & 4) == 0) {
      uVar3 = DAT_00fdec;
      DAT_00fdec = uVar3 | 4;
      FUN_0e82f0(0);
    }
    FUN_0b558e();
  }
  return;
}


/* ---- disassembly ----
0b542a  sub r0,#0x2
0b542c  movb RL4,0xd7e0
0b5430  cmpb RL4,#0x2
0b5432  jmpr cc_NC,0x0b5442
0b5434  movb RL5,0xd7df
0b5438  cmpb RL5,#0x0
0b543a  jmpr cc_NE,0x0b5472
0b543c  calls 0x0b558e
0b5440  jmpr cc_UC,0x0b5472
0b5442  LAB_0b5442: movb RL4,0x1967
0b5446  movb 0xd7e6,RL4
0b544a  movb RL5,#0x10
0b544e  orb 0xd7f8,RL5
0b5452  movb RL3,#0x1
0b5454  movb [r0],RL3
0b5456  mov r12,#0xd7e1
0b545a  mov r13,r0
0b545c  mov r14,#0x1
0b545e  calls 0x09aad2
0b5462  jb 0xfdec.0x2,0x0b546e
0b5466  bset 0xfdec.0x2
0b5468  mov r12,#0x0
0b546a  calls 0x0e82f0
0b546e  LAB_0b546e: calls 0x0b558e
0b5472  LAB_0b5472: add r0,#0x2
0b5474  rets
*/
