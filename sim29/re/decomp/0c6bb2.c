// FUN_0c6bb2 @ 0c6bb2  (116 bytes)

int FUN_0c6bb2(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  short sVar4;
  
  sVar4 = DAT_00d03a;
  if (sVar4 == 0) {
    uVar3 = DAT_00e24d;
    DAT_00d03c = uVar3;
  }
  else {
    uVar3 = DAT_00d03e;
    sVar4 = FUN_0984de(uVar3,(short)DAT_0020f9);
    bVar1 = DAT_00e382;
    bVar2 = DAT_00e382;
    uVar3 = FUN_098842(sVar4 * sVar4,(ushort)bVar1 * (ushort)bVar2);
    uVar3 = FUN_098bdc(uVar3,DAT_001a0d);
    DAT_00d03c = uVar3;
    uVar3 = FUN_098516(uVar3,(short)DAT_001b4d);
    DAT_00d03c = uVar3;
  }
  bVar1 = DAT_00d03c;
  DAT_00f7c0 = (short)((uint)bVar1 * 12000000 >> 0x10);
  return (uint)bVar1 * 12000000;
}


/* ---- disassembly ----
0c6bb2  mov [-r0],r9
0c6bb4  mov r4,0xd03a
0c6bb8  cmp r4,#0x0
0c6bba  jmpr cc_NE,0x0c6bc6
0c6bbc  movb RL4,0xe24d
0c6bc0  movb 0xd03c,RL4
0c6bc4  jmpr cc_UC,0x0c6c0a
0c6bc6  LAB_0c6bc6: movbz r12,0xd03e
0c6bca  movbs r13,0x20f9
0c6bce  calls 0x0984de
0c6bd2  mov r9,r4
0c6bd4  mov r12,r9
0c6bd6  mulu r12,r9
0c6bd8  mov r12,0xfe0e
0c6bdc  movbz r13,0xe382
0c6be0  movbz r4,0xe382
0c6be4  mul r13,r4
0c6be6  mov r13,0xfe0e
0c6bea  calls 0x098842
0c6bee  movbz r12,RL4
0c6bf0  movbz r13,0x1a0d
0c6bf4  calls 0x098bdc
0c6bf8  movb 0xd03c,RL4
0c6bfc  movbz r12,RL4
0c6bfe  movbs r13,0x1b4d
0c6c02  calls 0x098516
0c6c06  movb 0xd03c,RL4
0c6c0a  LAB_0c6c0a: movbz r4,0xd03c
0c6c0e  shl r4,#0x8
0c6c10  mov r2,#0xb71b
0c6c14  mulu r4,r2
0c6c16  mov r5,0xfe0c
0c6c1a  mov r4,0xfe0e
0c6c1e  mov 0xf7c0,0xfe0c
0c6c22  mov r9,[r0+]
0c6c24  ret
*/
