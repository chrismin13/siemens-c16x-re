// FUN_0a2790 @ 0a2790  (68 bytes)

void FUN_0a2790(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  uVar2 = DAT_00fd06;
  if ((uVar2 & 0x80) != 0) {
    bVar1 = DAT_00c940;
    cVar3 = FUN_0ad4be(2,*(undefined1 *)(uint3)((ushort)bVar1 * 0xe + 0x531d));
    if (cVar3 == '\x03') {
      DAT_00f832 = 1;
    }
    else if (cVar3 == '\x02') {
      uVar2 = DAT_00fd06;
      DAT_00fd06 = uVar2 & 0xff7f;
      DAT_00c945 = 0;
    }
    else {
      uVar2 = DAT_00fd06;
      DAT_00fd06 = uVar2 & 0xff7f;
      DAT_00c945 = 1;
    }
  }
  return;
}


/* ---- disassembly ----
0a2790  mov [-r0],r6
0a2792  jnb 0xfd06.0x7,0x0a27d0
0a2796  mov r12,#0x2
0a2798  movbz r4,0xc940
0a279c  mov r5,r4
0a279e  shl r5,#0x3
0a27a0  sub r5,r4
0a27a2  shl r5,#0x1
0a27a4  movb RL4,[r5+#0x531d]
0a27a8  movbz r13,RL4
0a27aa  calls 0x0ad4be
0a27ae  movb RL6,RL4
0a27b0  cmpb RL6,#0x3
0a27b2  jmpr cc_NE,0x0a27bc
0a27b4  mov r4,#0x1
0a27b6  mov 0xf832,r4
0a27ba  jmpr cc_UC,0x0a27d0
0a27bc  LAB_0a27bc: cmpb RL6,#0x2
0a27be  jmpr cc_NE,0x0a27c8
0a27c0  bclr 0xfd06.0x7
0a27c2  movb 0xc945,0xff1c
0a27c6  jmpr cc_UC,0x0a27d0
0a27c8  LAB_0a27c8: bclr 0xfd06.0x7
0a27ca  movb RL4,#0x1
0a27cc  movb 0xc945,RL4
0a27d0  LAB_0a27d0: mov r6,[r0+]
0a27d2  rets
*/
