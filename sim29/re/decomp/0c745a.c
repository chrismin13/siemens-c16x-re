// FUN_0c745a @ 0c745a  (176 bytes)

/* WARNING: Removing unreachable block (ram,0x0c74e6) */

int FUN_0c745a(void)

{
  short sVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined4 uVar7;
  
  DAT_00d008 = 0xce28;
  sVar1 = DAT_00cf52;
  if (sVar1 == 0) {
    sVar1 = DAT_00d008;
    *(undefined1 *)(uint3)(sVar1 + 300) = *(undefined1 *)(uint3)(sVar1 + 0x134);
  }
  else {
    uVar4 = DAT_00cf56;
    uVar5 = FUN_0984de(uVar4,(short)DAT_0020f3);
    uVar7 = FUN_098e44(uVar5 << 8,uVar5 >> 8,uVar5);
    bVar2 = DAT_00e382;
    bVar3 = DAT_00e382;
    uVar6 = FUN_09888e((short)uVar7,(short)((uint)uVar7 >> 0x10),(ushort)bVar2 * (ushort)bVar3);
    uVar6 = FUN_098e08(uVar6,DAT_001a0c);
    uVar4 = FUN_098a20(uVar6,5,0xfb);
    sVar1 = DAT_00d008;
    *(undefined1 *)(uint3)(sVar1 + 300) = uVar4;
  }
  bVar2 = DAT_00cf54;
  DAT_00f7c2 = (short)((uint)bVar2 * 12000000 >> 0x10);
  return (uint)bVar2 * 12000000;
}


/* ---- disassembly ----
0c745a  mov [-r0],r9
0c745c  mov [-r0],r8
0c745e  mov [-r0],r7
0c7460  mov [-r0],r6
0c7462  movb RL6,#0x0
0c7464  LAB_0c7464: mov r4,#0xce28
0c7468  mov 0xd008,r4
0c746c  mov r5,[r4+#0x12a]
0c7470  cmp r5,#0x0
0c7472  jmpr cc_EQ,0x0c74d6
0c7474  movb RL5,[r4+#0x12e]
0c7478  movbz r12,RL5
0c747a  movbs r13,0x20f3
0c747e  calls 0x0984de
0c7482  mov r9,r4
0c7484  mov r12,r9
0c7486  mov r13,#0x0
0c7488  mov r4,r12
0c748a  shl r12,#0x8
0c748c  shl r13,#0x8
0c748e  shr r4,#0x8
0c7490  or r13,r4
0c7492  mov r14,r9
0c7494  calls 0x098e44
0c7498  mov r7,r4
0c749a  mov r8,r5
0c749c  mov r12,r7
0c749e  mov r13,r8
0c74a0  movbz r14,0xe382
0c74a4  movbz r4,0xe382
0c74a8  mul r14,r4
0c74aa  mov r14,0xfe0e
0c74ae  calls 0x09888e
0c74b2  mov r9,r4
0c74b4  mov r12,r9
0c74b6  movbz r13,0x1a0c
0c74ba  calls 0x098e08
0c74be  mov r9,r4
0c74c0  mov r12,r9
0c74c2  mov r13,#0x5
0c74c4  mov r14,#0xfb
0c74c8  calls 0x098a20
0c74cc  mov r5,0xd008
0c74d0  movb [r5+#0x12c],RL4
0c74d4  jmpr cc_UC,0x0c74e2
0c74d6  LAB_0c74d6: mov r4,0xd008
0c74da  movb RL5,[r4+#0x134]
0c74de  movb [r4+#0x12c],RL5
0c74e2  LAB_0c74e2: addb RL6,#0x1
0c74e4  cmpb RL6,#0x1
0c74e6  jmpr cc_C,0x0c7464
0c74e8  movbz r4,0xcf54
0c74ec  shl r4,#0x8
0c74ee  mov r2,#0xb71b
0c74f2  mulu r4,r2
0c74f4  mov r5,0xfe0c
0c74f8  mov r4,0xfe0e
0c74fc  mov 0xf7c2,0xfe0c
0c7500  mov r6,[r0+]
0c7502  mov r7,[r0+]
0c7504  mov r8,[r0+]
0c7506  mov r9,[r0+]
0c7508  rets
*/
