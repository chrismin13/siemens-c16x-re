// can2_buf_reset @ 0e40f4  (74 bytes)

/* Marks all CAN2 CCP DAQ buffer slots free (byte+11=3) when cal RAM active (0xFD96.9): 16 slots at
   0xE594, 8 at 0xE654, 1 at 0xE6B4 (S75 09c548) */

void can2_buf_reset(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  
  uVar1 = DAT_00fd96;
  if ((uVar1 & 0x200) != 0) {
    sVar3 = -0x1a6c;
    sVar2 = 0x10;
    do {
      *(undefined1 *)((uint3)(sVar3 + 0xbU & 0x3fff) + 0xf0000) = 3;
      sVar3 = sVar3 + 0xc;
      sVar2 = sVar2 + -1;
    } while (sVar2 != 0);
    sVar3 = -0x19ac;
    sVar2 = 8;
    do {
      *(undefined1 *)((uint3)(sVar3 + 0xbU & 0x3fff) + 0xf0000) = 3;
      sVar3 = sVar3 + 0xc;
      sVar2 = sVar2 + -1;
    } while (sVar2 != 0);
    sVar3 = -0x194c;
    sVar2 = 1;
    do {
      *(undefined1 *)((uint3)(sVar3 + 0xbU & 0x3fff) + 0xf0000) = 3;
      sVar3 = sVar3 + 0xc;
      sVar2 = sVar2 + -1;
    } while (sVar2 != 0);
  }
  return;
}


/* ---- disassembly ----
0e40f4  jnb 0xfd96.0x9,0x0e413c
0e40f8  mov r13,#0xe594
0e40fc  mov r12,#0x10
0e4100  LAB_0e4100: movb RL4,#0x3
0e4102  movb [r13+#0xb],RL4
0e4106  add r13,#0xc
0e410a  sub r12,#0x1
0e410c  cmp r12,#0x0
0e410e  jmpr cc_NE,0x0e4100
0e4110  mov r13,#0xe654
0e4114  mov r12,#0x8
0e4116  LAB_0e4116: movb RL4,#0x3
0e4118  movb [r13+#0xb],RL4
0e411c  add r13,#0xc
0e4120  sub r12,#0x1
0e4122  cmp r12,#0x0
0e4124  jmpr cc_NE,0x0e4116
0e4126  mov r13,#0xe6b4
0e412a  mov r12,#0x1
0e412c  LAB_0e412c: movb RL4,#0x3
0e412e  movb [r13+#0xb],RL4
0e4132  add r13,#0xc
0e4136  sub r12,#0x1
0e4138  cmp r12,#0x0
0e413a  jmpr cc_NE,0x0e412c
0e413c  LAB_0e413c: rets
*/
