// FUN_0c4a30 @ 0c4a30  (168 bytes)

void FUN_0c4a30(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  
  FUN_0c75fe();
  cVar1 = DAT_00e244;
  if (cVar1 == '\0') {
    FUN_0dbe86();
    FUN_0db5e6();
    FUN_0db956();
  }
  cVar1 = DAT_00e245;
  if (cVar1 == '\0') {
    FUN_0c750a();
    FUN_0dba1a();
    FUN_0ce8b0();
    FUN_0cf256();
  }
  FUN_0c549e();
  FUN_0c79e6();
  FUN_0c546e();
  cVar1 = DAT_00e243;
  if (cVar1 == '\0') {
    FUN_0c4b90();
    FUN_0c32e2();
    FUN_0cdb90();
    FUN_0cdc18();
    FUN_0cdcda();
  }
  FUN_0cde94();
  uVar2 = DAT_00fdb6;
  uVar3 = DAT_00fdb6;
  DAT_00fdb6 = uVar3 & 0xffef | ((uVar2 & 0x10) >> 4 ^ 1) << 4;
  FUN_0c577c();
  FUN_0c31be();
  cVar1 = DAT_00e243;
  if (cVar1 == '\0') {
    DAT_00e243 = 1;
  }
  else {
    cVar1 = DAT_00e243;
    DAT_00e243 = cVar1 + -1;
  }
  cVar1 = DAT_00e244;
  if (cVar1 == '\0') {
    DAT_00e244 = 9;
  }
  else {
    cVar1 = DAT_00e244;
    DAT_00e244 = cVar1 + -1;
  }
  cVar1 = DAT_00e245;
  if (cVar1 == '\0') {
    DAT_00e245 = 99;
    return;
  }
  cVar1 = DAT_00e245;
  DAT_00e245 = cVar1 + -1;
  return;
}


/* ---- disassembly ----
0c4a30  calls 0x0c75fe
0c4a34  movb RL4,0xe244
0c4a38  cmpb RL4,#0x0
0c4a3a  jmpr cc_NE,0x0c4a48
0c4a3c  calls 0x0dbe86
0c4a40  calls 0x0db5e6
0c4a44  calls 0x0db956
0c4a48  LAB_0c4a48: movb RL4,0xe245
0c4a4c  cmpb RL4,#0x0
0c4a4e  jmpr cc_NE,0x0c4a60
0c4a50  calls 0x0c750a
0c4a54  calls 0x0dba1a
0c4a58  calls 0x0ce8b0
0c4a5c  calls 0x0cf256
0c4a60  LAB_0c4a60: calls 0x0c549e
0c4a64  calls 0x0c79e6
0c4a68  calls 0x0c546e
0c4a6c  movb RL4,0xe243
0c4a70  cmpb RL4,#0x0
0c4a72  jmpr cc_NE,0x0c4a88
0c4a74  calls 0x0c4b90
0c4a78  calls 0x0c32e2
0c4a7c  calls 0x0cdb90
0c4a80  calls 0x0cdc18
0c4a84  calls 0x0cdcda
0c4a88  LAB_0c4a88: calls 0x0cde94
0c4a8c  bxor 0xfdb6.0x4,0xfd1e.0x0
0c4a90  calls 0x0c577c
0c4a94  calls 0x0c31be
0c4a98  movb RL4,0xe243
0c4a9c  cmpb RL4,#0x0
0c4a9e  jmpr cc_NE,0x0c4aa8
0c4aa0  movb RL5,#0x1
0c4aa2  movb 0xe243,RL5
0c4aa6  jmpr cc_UC,0x0c4aac
0c4aa8  LAB_0c4aa8: addb 0xe243,0xff1e
0c4aac  LAB_0c4aac: movb RL4,0xe244
0c4ab0  cmpb RL4,#0x0
0c4ab2  jmpr cc_NE,0x0c4abc
0c4ab4  movb RL5,#0x9
0c4ab6  movb 0xe244,RL5
0c4aba  jmpr cc_UC,0x0c4ac0
0c4abc  LAB_0c4abc: addb 0xe244,0xff1e
0c4ac0  LAB_0c4ac0: movb RL4,0xe245
0c4ac4  cmpb RL4,#0x0
0c4ac6  jmpr cc_NE,0x0c4ad2
0c4ac8  movb RL5,#0x63
0c4acc  movb 0xe245,RL5
0c4ad0  rets
0c4ad2  LAB_0c4ad2: addb 0xe245,0xff1e
0c4ad6  rets
*/
