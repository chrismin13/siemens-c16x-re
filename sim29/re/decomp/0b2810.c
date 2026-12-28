// FUN_0b2810 @ 0b2810  (118 bytes)

undefined2 FUN_0b2810(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  short sVar6;
  
  DAT_00e14b = DAT_001a89;
  DAT_00e14a = DAT_001a89;
  DAT_00e149 = DAT_001a89;
  DAT_00e14c = DAT_001a89;
  sVar6 = 0;
  do {
    bVar3 = DAT_001a89;
    *(byte *)(uint3)(ushort)((short)&DAT_00f52f + sVar6) = ~DAT_001a89;
    bVar3 = FUN_098516(bVar3,(short)DAT_00f533);
    uVar4 = FUN_099064(~bVar3,5);
    uVar5 = FUN_098c20(uVar4,0x9999);
    uVar4 = FUN_0989c6(uVar5,0x90);
    *(undefined1 *)(uint3)(ushort)((short)&DAT_00f534 + sVar6) = uVar4;
    sVar6 = sVar6 + 1;
  } while (sVar6 < 4);
  DAT_00cb0c = 0x8000;
  uVar5 = DAT_00fd38;
  uVar2 = PSW;
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0xdfff | ((uVar2 & 8) >> 3 ^ 1) << 0xd;
  return CONCAT11(0x80,DAT_00226c);
}


/* ---- disassembly ----
0b2810  mov [-r0],r9
0b2812  mov [-r0],r6
0b2814  movb RL4,0x1a89
0b2818  movb 0xe14b,RL4
0b281c  movb 0xe14a,RL4
0b2820  movb 0xe149,RL4
0b2824  movb RL5,0x1a89
0b2828  movb 0xe14c,RL5
0b282c  mov r9,#0x0
0b282e  LAB_0b282e: movb RL6,0x1a89
0b2832  cplb RL6
0b2834  movb [r9+#0xf52f],RL6
0b2838  movb RL4,RL6
0b283a  cplb RL4
0b283c  movbz r12,RL4
0b283e  movbs r13,0xf533
0b2842  calls 0x098516
0b2846  cplb RL4
0b2848  movbz r12,RL4
0b284a  mov r13,#0x5
0b284c  calls 0x099064
0b2850  movbz r12,RL4
0b2852  mov r13,#0x9999
0b2856  calls 0x098c20
0b285a  mov r12,r4
0b285c  mov r13,#0x90
0b2860  calls 0x0989c6
0b2864  movb [r9+#0xf534],RL4
0b2868  add r9,#0x1
0b286a  cmp r9,#0x4
0b286c  jmpr cc_SLT,0x0b282e
0b286e  mov r4,#0x8000
0b2872  mov 0xcb0c,r4
0b2876  movb RL4,0x226c
0b287a  cmpb RL4,#0x0
0b287c  bmovn 0xfd38.0xd,0xff10.0x3
0b2880  mov r6,[r0+]
0b2882  mov r9,[r0+]
0b2884  rets
*/
