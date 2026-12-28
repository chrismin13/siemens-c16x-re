// FUN_094a9e @ 094a9e  (82 bytes)

void FUN_094a9e(void)

{
  undefined2 uVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  
  DAT_00e48a = 0;
  DAT_00e2a9 = DAT_003f21;
  DAT_00e2aa = DAT_003f23;
  DAT_00e2ab = DAT_003f22;
  DAT_00e2a8 = 0;
  DAT_00e2a7 = 0;
  DAT_00e2a6 = 0;
  DAT_00e2a5 = 0;
  cVar2 = DAT_00e7b8;
  if (cVar2 == -0x5b) {
    DAT_00e48a = 0x68;
  }
  uVar1 = DAT_00e48a;
  FUN_0ae4fc(0x25,uVar1,1);
  uVar1 = DAT_00fd58;
  uVar4 = PSW;
  uVar3 = DAT_00fd58;
  DAT_00fd58 = uVar3 & 0xefff | ((uVar4 & 0x40) >> 6) << 0xc;
  return;
}


/* ---- disassembly ----
094a9e  mov 0xe48a,0xff1c
094aa2  movb RL4,0x3f21
094aa6  movb 0xe2a9,RL4
094aaa  movb RL5,0x3f23
094aae  movb 0xe2aa,RL5
094ab2  movb RL3,0x3f22
094ab6  movb 0xe2ab,RL3
094aba  movb 0xe2a8,0xff1c
094abe  movb 0xe2a7,0xff1c
094ac2  movb 0xe2a6,0xff1c
094ac6  movb 0xe2a5,0xff1c
094aca  movb RL2,0xe7b8
094ace  cmpb RL2,#0xa5
094ad2  jmpr cc_NE,0x094adc
094ad4  mov r4,#0x68
094ad8  mov 0xe48a,r4
094adc  LAB_094adc: mov r12,#0x25
094ae0  mov r13,0xe48a
094ae4  mov r14,#0x1
094ae6  calls 0x0ae4fc
094aea  bmov 0xfd58.0xc,0xff10.0x6
094aee  rets
*/
