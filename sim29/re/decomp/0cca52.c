// FUN_0cca52 @ 0cca52  (94 bytes)

void FUN_0cca52(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  byte bVar4;
  byte bVar5;
  
  uVar3 = DAT_00fdb8;
  if ((uVar3 & 1) != 0) {
    uVar1 = DAT_00e29c;
    uVar2 = DAT_00e484._1_1_;
    bVar4 = FUN_099064(uVar1,uVar2);
    DAT_00e2a2 = bVar4;
    uVar1 = DAT_00e290;
    uVar2 = DAT_00e484._1_1_;
    bVar5 = FUN_0978a6(0x75d8,uVar1,uVar2);
    DAT_00e2a3 = bVar5;
    if (bVar5 < bVar4) {
      FUN_0cc5d8((short)&DAT_00e295,0,DAT_00174a,DAT_0017a0);
      uVar3 = PSW;
      if ((uVar3 & 0x40) != 0) {
        uVar3 = DAT_00fdba;
        DAT_00fdba = uVar3 | 0x4000;
      }
    }
    else {
      FUN_0cc5fe((short)&DAT_00e295,0);
    }
  }
  return;
}


/* ---- disassembly ----
0cca52  mov [-r0],r7
0cca54  mov [-r0],r6
0cca56  jnb 0xfdb8.0x0,0x0ccaaa
0cca5a  movbz r12,0xe29c
0cca5e  movbz r13,0xe485
0cca62  calls 0x099064
0cca66  movb RL7,RL4
0cca68  movb 0xe2a2,RL4
0cca6c  mov r12,#0x75d8
0cca70  movbz r13,0xe290
0cca74  movbz r14,0xe485
0cca78  calls 0x0978a6
0cca7c  movb RL6,RL4
0cca7e  movb 0xe2a3,RL4
0cca82  cmpb RL7,RL6
0cca84  jmpr cc_ULE,0x0ccaa0
0cca86  mov r12,#0xe295
0cca8a  mov r13,#0x0
0cca8c  movbz r14,0x174a
0cca90  movbz r15,0x17a0
0cca94  calls 0x0cc5d8
0cca98  jnb 0xff10.0x6,0x0ccaaa
0cca9c  bset 0xfdba.0xe
0cca9e  jmpr cc_UC,0x0ccaaa
0ccaa0  LAB_0ccaa0: mov r12,#0xe295
0ccaa4  mov r13,#0x0
0ccaa6  calls 0x0cc5fe
0ccaaa  LAB_0ccaaa: mov r6,[r0+]
0ccaac  mov r7,[r0+]
0ccaae  rets
*/
