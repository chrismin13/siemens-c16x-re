// FUN_0a381a @ 0a381a  (156 bytes)

void FUN_0a381a(void)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd96;
  if ((uVar3 & 0x200) != 0) {
    DAT_00b801 = 0x43;
  }
  cVar2 = DAT_00e092;
  if (cVar2 != '\0') {
    DAT_00b804 = 4;
    uVar3 = 0;
    do {
      uVar1 = uVar3 * 8 + 0xbf38;
      if (*(char *)(uint3)uVar1 == '\x03') {
        *(undefined1 *)(uint3)uVar1 = 1;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 6);
    DAT_00e572 = 3;
    DAT_00e56a = 0xfe;
    DAT_00e56b = 0x20;
    DAT_00e56c = 0;
    DAT_00e571 = 0x55;
    DAT_00e570 = 0x55;
    DAT_00e56f = 0x55;
    DAT_00e56e = 0x55;
    DAT_00e56d = 0x55;
    *(undefined1 *)(uint3)(DAT_00f431 - 0xbca) = 3;
    DAT_00f431 = DAT_00f431 + 1 & 0x1f;
    if (DAT_00f431 == DAT_00f430) {
      uVar3 = DAT_00fd96;
      DAT_00fd96 = uVar3 | 0x40;
      DAT_00f430 = DAT_00f430 + 1 & 0x1f;
    }
  }
  uVar3 = DAT_00fd20;
  DAT_00fd20 = uVar3 & 0xbfff;
  uVar3 = DAT_00fd20;
  DAT_00fd20 = uVar3 & 0x7fff;
  return;
}


/* ---- disassembly ----
0a381a  jnb 0xfd96.0x9,0x0a3826
0a381e  movb RL4,#0x43
0a3822  movb 0xb801,RL4
0a3826  LAB_0a3826: movb RL4,0xe092
0a382a  cmpb RL4,#0x0
0a382c  jmpr cc_EQ,0x0a38b0
0a382e  movb RL5,#0x4
0a3830  movb 0xb804,RL5
0a3834  mov r12,#0x0
0a3836  LAB_0a3836: mov r13,#0xbf38
0a383a  mov r4,r12
0a383c  shl r4,#0x3
0a383e  add r13,r4
0a3840  movb RL4,[r13]
0a3842  cmpb RL4,#0x3
0a3844  jmpr cc_NE,0x0a384a
0a3846  movb RL4,#0x1
0a3848  movb [r13],RL4
0a384a  LAB_0a384a: add r12,#0x1
0a384c  cmp r12,#0x6
0a384e  jmpr cc_C,0x0a3836
0a3850  movb RL4,#0x3
0a3852  movb 0xe572,RL4
0a3856  movb RL5,#0xfe
0a385a  movb 0xe56a,RL5
0a385e  movb RL3,#0x20
0a3862  movb 0xe56b,RL3
0a3866  movb 0xe56c,0xff1c
0a386a  movb RL2,#0x55
0a386e  movb 0xe571,RL2
0a3872  movb 0xe570,RL2
0a3876  movb 0xe56f,RL2
0a387a  movb 0xe56e,RL2
0a387e  movb 0xe56d,RL2
0a3882  movb RL1,#0x3
0a3884  movbz r4,0xf431
0a3888  movb [r4+#0xf436],RL1
0a388c  movb RL4,0xf431
0a3890  addb RL4,#0x1
0a3892  andb RL4,#0x1f
0a3896  movb 0xf431,RL4
0a389a  cmpb RL4,0xf430
0a389e  jmpr cc_NE,0x0a38b0
0a38a0  bset 0xfd96.0x6
0a38a2  movb RL5,0xf430
0a38a6  addb RL5,#0x1
0a38a8  andb RL5,#0x1f
0a38ac  movb 0xf430,RL5
0a38b0  LAB_0a38b0: bclr 0xfd20.0xe
0a38b2  bclr 0xfd20.0xf
0a38b4  rets
*/
