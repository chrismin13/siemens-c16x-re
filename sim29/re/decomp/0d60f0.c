// thr_stop_settle_check @ 0d60f0  (170 bytes)

/* Helper (0d5212): 5 ms TPS1/TPS2 window settle check; sets 0xFD7A.14 when both sensors settled, or
   fault bits 0xFD78.7/.8 on timeout (returns busy in PSW.C) */

void thr_stop_settle_check(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort unaff_r9;
  ushort uVar4;
  
  if (DAT_00f403 == '\0') {
    if ((DAT_00f402 & 1) == 0) {
      uVar4 = DAT_00fd78;
      DAT_00fd78 = uVar4 | 0x80;
    }
    if ((DAT_00f402 & 2) == 0) {
      uVar4 = DAT_00fd78;
      DAT_00fd78 = uVar4 | 0x100;
    }
    uVar4 = 0;
    goto LAB_0d6192;
  }
  uVar4 = v_tps1_adc;
  uVar1 = DAT_00d30a;
  if (uVar4 < uVar1) {
    uVar1 = DAT_00d30c;
    uVar2 = DAT_00d30c;
    if (uVar4 == uVar2 || uVar4 < uVar1) goto LAB_0d613c;
    if (DAT_00f404 == '\0') {
      DAT_00f402 = DAT_00f402 | 1;
    }
    else {
      DAT_00f404 = DAT_00f404 + -1;
    }
  }
  else {
LAB_0d613c:
    DAT_00f404 = DAT_0f1e50;
  }
  uVar4 = v_tps2_adc;
  uVar1 = DAT_00d30e;
  if (uVar4 < uVar1) {
    uVar1 = DAT_00d310;
    uVar2 = DAT_00d310;
    if (uVar4 == uVar2 || uVar4 < uVar1) goto LAB_0d616a;
    if (DAT_00f405 == '\0') {
      DAT_00f402 = DAT_00f402 | 2;
    }
    else {
      DAT_00f405 = DAT_00f405 + -1;
    }
  }
  else {
LAB_0d616a:
    DAT_00f405 = DAT_0f1e50;
  }
  DAT_00f403 = DAT_00f403 + -1;
  if (((DAT_00f402 & 1) == 0) || ((DAT_00f402 & 2) == 0)) {
    uVar4 = unaff_r9 | 1;
  }
  else {
    uVar4 = DAT_00fd7a;
    DAT_00fd7a = uVar4 | 0x4000;
    uVar4 = 0;
  }
LAB_0d6192:
  uVar3 = PSW;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | (uVar4 & 1) << 6;
  return;
}


/* ---- disassembly ----
0d60f0  mov [-r0],r9
0d60f2  movb RL4,0xf403
0d60f6  cmpb RL4,#0x0
0d60f8  jmpr cc_NE,0x0d6116
0d60fa  movb RL5,0xf402
0d60fe  andb RL5,#0x1
0d6100  cmpb RL5,#0x0
0d6102  jmpr cc_NE,0x0d6106
0d6104  bset 0xfd78.0x7
0d6106  LAB_0d6106: movb RL4,0xf402
0d610a  andb RL4,#0x2
0d610c  cmpb RL4,#0x0
0d610e  jmpr cc_NE,0x0d6112
0d6110  bset 0xfd78.0x8
0d6112  LAB_0d6112: bclr r9.0x0
0d6114  jmpr cc_UC,0x0d6192
0d6116  LAB_0d6116: mov r4,0xd2f6
0d611a  cmp r4,0xd30a
0d611e  jmpr cc_NC,0x0d613c
0d6120  cmp r4,0xd30c
0d6124  jmpr cc_ULE,0x0d613c
0d6126  movb RL4,0xf404
0d612a  cmpb RL4,#0x0
0d612c  jmpr cc_NE,0x0d6136
0d612e  movb RL5,#0x1
0d6130  orb 0xf402,RL5
0d6134  jmpr cc_UC,0x0d6144
0d6136  LAB_0d6136: addb 0xf404,0xff1e
0d613a  jmpr cc_UC,0x0d6144
0d613c  LAB_0d613c: movb RL4,0x1e50
0d6140  movb 0xf404,RL4
0d6144  LAB_0d6144: mov r4,0xd2f8
0d6148  cmp r4,0xd30e
0d614c  jmpr cc_NC,0x0d616a
0d614e  cmp r4,0xd310
0d6152  jmpr cc_ULE,0x0d616a
0d6154  movb RL4,0xf405
0d6158  cmpb RL4,#0x0
0d615a  jmpr cc_NE,0x0d6164
0d615c  movb RL5,#0x2
0d615e  orb 0xf402,RL5
0d6162  jmpr cc_UC,0x0d6172
0d6164  LAB_0d6164: addb 0xf405,0xff1e
0d6168  jmpr cc_UC,0x0d6172
0d616a  LAB_0d616a: movb RL4,0x1e50
0d616e  movb 0xf405,RL4
0d6172  LAB_0d6172: addb 0xf403,0xff1e
0d6176  movb RL4,0xf402
0d617a  andb RL4,#0x1
0d617c  cmpb RL4,#0x0
0d617e  jmpr cc_EQ,0x0d6190
0d6180  movb RL4,0xf402
0d6184  andb RL4,#0x2
0d6186  cmpb RL4,#0x0
0d6188  jmpr cc_EQ,0x0d6190
0d618a  bset 0xfd7a.0xe
0d618c  bclr r9.0x0
0d618e  jmpr cc_UC,0x0d6192
0d6190  LAB_0d6190: bset r9.0x0
0d6192  LAB_0d6192: bmov 0xff10.0x6,r9.0x0
0d6196  mov r9,[r0+]
0d6198  rets
*/
