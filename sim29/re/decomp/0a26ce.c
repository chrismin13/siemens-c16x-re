// FUN_0a26ce @ 0a26ce  (144 bytes)

void FUN_0a26ce(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  bVar1 = DAT_00c940;
  cVar3 = FUN_0ad4be(0,*(undefined1 *)(uint3)((ushort)bVar1 * 0xe + 0x531d));
  if (cVar3 == '\x03') {
    uVar2 = DAT_00fd06;
    DAT_00fd06 = uVar2 | 0x80;
    DAT_00c170 = 0x71;
    bVar1 = DAT_00c940;
    DAT_00c171 = *(undefined1 *)(uint3)((ushort)bVar1 * 0xe + 0x531c);
    DAT_00c10e = 2;
    uVar2 = DAT_00fd06;
    DAT_00fd06 = uVar2 | 0x20;
    DAT_00c061 = 0xff;
    DAT_00f832 = 1;
  }
  else if (cVar3 == '\x02') {
    DAT_00c945 = 0;
    DAT_00c170 = 0x71;
    bVar1 = DAT_00c940;
    DAT_00c171 = *(undefined1 *)(uint3)((ushort)bVar1 * 0xe + 0x531c);
    DAT_00c10e = 2;
    uVar2 = DAT_00fd06;
    DAT_00fd06 = uVar2 | 0x20;
    DAT_00c061 = 0xff;
  }
  else {
    DAT_00c061 = 0x22;
  }
  return;
}


/* ---- disassembly ----
0a26ce  mov [-r0],r6
0a26d0  mov r12,#0x0
0a26d2  movbz r4,0xc940
0a26d6  mov r5,r4
0a26d8  shl r5,#0x3
0a26da  sub r5,r4
0a26dc  shl r5,#0x1
0a26de  movb RL4,[r5+#0x531d]
0a26e2  movbz r13,RL4
0a26e4  calls 0x0ad4be
0a26e8  movb RL6,RL4
0a26ea  cmpb RL6,#0x3
0a26ec  jmpr cc_NE,0x0a2720
0a26ee  bset 0xfd06.0x7
0a26f0  movb RL4,#0x71
0a26f4  movb 0xc170,RL4
0a26f8  movbz r4,0xc940
0a26fc  mov r5,r4
0a26fe  shl r5,#0x3
0a2700  sub r5,r4
0a2702  shl r5,#0x1
0a2704  movb RL4,[r5+#0x531c]
0a2708  movb 0xc171,RL4
0a270c  mov r4,#0x2
0a270e  mov 0xc10e,r4
0a2712  bset 0xfd06.0x5
0a2714  movb 0xc061,0xff1e
0a2718  mov r5,#0x1
0a271a  mov 0xf832,r5
0a271e  jmpr cc_UC,0x0a275a
0a2720  LAB_0a2720: cmpb RL6,#0x2
0a2722  jmpr cc_NE,0x0a2752
0a2724  movb 0xc945,0xff1c
0a2728  movb RL4,#0x71
0a272c  movb 0xc170,RL4
0a2730  movbz r4,0xc940
0a2734  mov r5,r4
0a2736  shl r5,#0x3
0a2738  sub r5,r4
0a273a  shl r5,#0x1
0a273c  movb RL4,[r5+#0x531c]
0a2740  movb 0xc171,RL4
0a2744  mov r4,#0x2
0a2746  mov 0xc10e,r4
0a274a  bset 0xfd06.0x5
0a274c  movb 0xc061,0xff1e
0a2750  jmpr cc_UC,0x0a275a
0a2752  LAB_0a2752: movb RL4,#0x22
0a2756  movb 0xc061,RL4
0a275a  LAB_0a275a: mov r6,[r0+]
0a275c  rets
*/
