// ign_coil_diag_eval @ 0e63e0  (308 bytes)

/* 10 ms 2-coil burn-time / primary impedance diagnostic (called from task 0x13 0d2882): checks
   Ubatt 0xE3BF in [0xF1F84..0xF1F83] (10.7..15.7 V) and 0xF95A >= 0xF1F80, computes coil 1/2
   metrics 0xF8C8/0xF8D0, sets 0xFD9E.10/.11 */

ushort ign_coil_diag_eval(void)

{
  short sVar1;
  short sVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  short sVar7;
  ushort uVar8;
  
  bVar3 = DAT_00e3bf;
  if ((bVar3 < c_ign_coil_diag_ub_min) || (c_ign_coil_diag_ub_max < bVar3)) {
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 & 0xfff7;
  }
  else {
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 | 8;
  }
  uVar8 = DAT_00fda2;
  if ((((uVar8 & 8) == 0) || (uVar8 = v_crk_sync_flags, (uVar8 & 0x8000) != 0)) ||
     (uVar8 = Ram00f95a, uVar8 < c_ign_coil_diag_rpm_min)) {
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 | 0x10;
  }
  else {
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 & 0xffef;
    bVar3 = DAT_00e3bf;
    DAT_00f8bc = DAT_0f1f8a - (DAT_0f1f88 * (ushort)bVar3 >> 4);
  }
  uVar8 = DAT_00fd9e;
  if (((uVar8 & 0x80) == 0) && (uVar8 = DAT_00fda2, (uVar8 & 0x20) == 0)) {
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 & 0xfffd;
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 & 0xfffb;
  }
  else {
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 | 2;
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 | 0x10;
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 & 0xffdf;
  }
  uVar8 = DAT_00fda2;
  if (((uVar8 & 2) != 0) && (uVar8 = DAT_00fda2, (uVar8 & 4) == 0)) {
    DAT_00f548 = 0;
    DAT_00f8cc = 0;
    DAT_00c384 = 0;
    DAT_00c386 = 0xffff;
    DAT_00f549 = 0;
    DAT_00f8d4 = 0;
    DAT_00c388 = 0;
    DAT_00c38a = 0xffff;
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 | 4;
  }
  uVar8 = DAT_00c384;
  bVar3 = DAT_00e3bf;
  sVar6 = (short)((uint)uVar8 * (uint)bVar3);
  if ((short)((uint)uVar8 * (uint)bVar3 >> 0x10) != 0) {
    sVar6 = -1;
  }
  sVar1 = DAT_00c386;
  uVar8 = sVar6 + sVar1;
  uVar4 = PSW;
  if ((uVar4 & 2) != 0) {
    uVar8 = 0xffff;
  }
  uVar4 = v_ign_dwell_ticks;
  DAT_00f8c8 = (short)((uint)uVar4 * (uint)uVar8 >> 0x10);
  sVar1 = DAT_00f8be;
  sVar6 = DAT_00f8bc;
  uVar8 = DAT_00f8c8;
  if ((uVar8 <= (ushort)(sVar1 + sVar6)) && (uVar8 = Ram00f95a, c_ign_coil_diag_rpm_min <= uVar8)) {
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 | 0x20;
    uVar8 = DAT_00fd9e;
    DAT_00fd9e = uVar8 | 0x400;
  }
  uVar8 = DAT_00c388;
  bVar3 = DAT_00e3bf;
  sVar7 = (short)((uint)uVar8 * (uint)bVar3);
  if ((short)((uint)uVar8 * (uint)bVar3 >> 0x10) != 0) {
    sVar7 = -1;
  }
  sVar2 = DAT_00c38a;
  uVar8 = sVar7 + sVar2;
  uVar4 = PSW;
  if ((uVar4 & 2) != 0) {
    uVar8 = 0xffff;
  }
  uVar4 = v_ign_dwell_ticks;
  uVar5 = 0;
  DAT_00f8d0 = (short)((uint)uVar4 * (uint)uVar8 >> 0x10);
  uVar8 = DAT_00f8d0;
  if ((uVar8 <= (ushort)(sVar1 + sVar6)) && (uVar5 = Ram00f95a, c_ign_coil_diag_rpm_min <= uVar5)) {
    uVar8 = DAT_00fda2;
    DAT_00fda2 = uVar8 | 0x20;
    uVar8 = DAT_00fd9e;
    DAT_00fd9e = uVar8 | 0x800;
  }
  return uVar5;
}


/* ---- disassembly ----
0e63e0  movb RL4,0xe3bf
0e63e4  cmpb RL4,0x1f84
0e63e8  jmpr cc_C,0x0e63f0
0e63ea  cmpb RL4,0x1f83
0e63ee  jmpr cc_ULE,0x0e63f4
0e63f0  LAB_0e63f0: bclr 0xfda2.0x3
0e63f2  jmpr cc_UC,0x0e63f6
0e63f4  LAB_0e63f4: bset 0xfda2.0x3
0e63f6  LAB_0e63f6: jnb 0xfda2.0x3,0x0e6408
0e63fa  jb 0xfdd4.0xf,0x0e6408
0e63fe  mov r4,0xf95a
0e6402  cmp r4,0x1f80
0e6406  jmpr cc_NC,0x0e640c
0e6408  LAB_0e6408: bset 0xfda2.0x4
0e640a  jmpr cc_UC,0x0e6428
0e640c  LAB_0e640c: bclr 0xfda2.0x4
0e640e  mov r4,0x1f88
0e6412  movbz r5,0xe3bf
0e6416  mulu r4,r5
0e6418  mov r4,0xfe0e
0e641c  shr r4,#0x4
0e641e  mov r5,0x1f8a
0e6422  sub r5,r4
0e6424  mov 0xf8bc,r5
0e6428  LAB_0e6428: jb 0xfd9e.0x7,0x0e6430
0e642c  jnb 0xfda2.0x5,0x0e6438
0e6430  LAB_0e6430: bset 0xfda2.0x1
0e6432  bset 0xfda2.0x4
0e6434  bclr 0xfda2.0x5
0e6436  jmpr cc_UC,0x0e643c
0e6438  LAB_0e6438: bclr 0xfda2.0x1
0e643a  bclr 0xfda2.0x2
0e643c  LAB_0e643c: jnb 0xfda2.0x1,0x0e6466
0e6440  jb 0xfda2.0x2,0x0e6466
0e6444  movb 0xf548,0xff1c
0e6448  mov 0xf8cc,0xff1c
0e644c  mov 0xc384,0xff1c
0e6450  mov 0xc386,0xff1e
0e6454  movb 0xf549,0xff1c
0e6458  mov 0xf8d4,0xff1c
0e645c  mov 0xc388,0xff1c
0e6460  mov 0xc38a,0xff1e
0e6464  bset 0xfda2.0x2
0e6466  LAB_0e6466: mov r12,0xc384
0e646a  movbz r4,0xe3bf
0e646e  mulu r12,r4
0e6470  mov r12,0xfe0e
0e6474  mov r4,0xfe0c
0e6478  cmp r4,#0x0
0e647a  jmpr cc_EQ,0x0e6480
0e647c  mov r12,#0xffff
0e6480  LAB_0e6480: add r12,0xc386
0e6484  jnb 0xff10.0x1,0x0e648c
0e6488  mov r12,#0xffff
0e648c  LAB_0e648c: mov r4,0xf888
0e6490  mulu r4,r12
0e6492  mov r5,0xfe0c
0e6496  mov r4,0xfe0e
0e649a  mov r4,r5
0e649c  mov r5,0xff1c
0e64a0  mov 0xf8c8,r4
0e64a4  mov r13,0xf8be
0e64a8  add r13,0xf8bc
0e64ac  cmp r13,0xf8c8
0e64b0  jmpr cc_C,0x0e64c0
0e64b2  mov r5,0xf95a
0e64b6  cmp r5,0x1f80
0e64ba  jmpr cc_C,0x0e64c0
0e64bc  bset 0xfda2.0x5
0e64be  bset 0xfd9e.0xa
0e64c0  LAB_0e64c0: mov r12,0xc388
0e64c4  movbz r4,0xe3bf
0e64c8  mulu r12,r4
0e64ca  mov r12,0xfe0e
0e64ce  mov r4,0xfe0c
0e64d2  cmp r4,#0x0
0e64d4  jmpr cc_EQ,0x0e64da
0e64d6  mov r12,#0xffff
0e64da  LAB_0e64da: add r12,0xc38a
0e64de  jnb 0xff10.0x1,0x0e64e6
0e64e2  mov r12,#0xffff
0e64e6  LAB_0e64e6: mov r4,0xf888
0e64ea  mulu r4,r12
0e64ec  mov r5,0xfe0c
0e64f0  mov r4,0xfe0e
0e64f4  mov r4,r5
0e64f6  mov r5,0xff1c
0e64fa  mov 0xf8d0,r4
0e64fe  cmp r13,0xf8d0
0e6502  jmpr cc_C,0x0e6512
0e6504  mov r5,0xf95a
0e6508  cmp r5,0x1f80
0e650c  jmpr cc_C,0x0e6512
0e650e  bset 0xfda2.0x5
0e6510  bset 0xfd9e.0xb
0e6512  LAB_0e6512: rets
*/
