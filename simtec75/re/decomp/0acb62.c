// thr_pos_controller @ 0acb62  (972 bytes)

/* WARNING: Removing unreachable block (ram,0x0ace22) */
/* WARNING: Removing unreachable block (ram,0x0ace8e) */
/* WARNING: Removing unreachable block (ram,0x0acea4) */
/* WARNING: Removing unreachable block (ram,0x0acea0) */
/* WARNING: Removing unreachable block (ram,0x0ace1a) */
/* WARNING: Removing unreachable block (ram,0x0ace92) */
/* Moves the throttle plate to its target every 5 ms (not 1 ms): the 2.5 ms interrupt 0a20e8 raises
   event 15 every second time (0a2146), which runs 0d5376, 0acf66 and this. Target 0xD0BE against
   the measured angle 0xD0BC, with fixed gains in the program 0x90B12 to 0x90B24 (not calibration).
   Output: duty of the motor on PW3 (FE36) and direction 0xCD3E, enable pin P3.1. The drive is
   switched off (0xFD28.6, 0acbaa; the plate springs to its rest angle) with the key off and no
   run-down (0xFD28.14), on 0xFD6A.6, on 0xC804 and 0x34, on the monitor reaction 0xFD20.11, or with
   the engine stopped and ignition on unless the workshop tool (0xFD28.7), the adaptation (0xFD6A.7)
   or the factory test runs */

void thr_pos_controller(void)

{
  bool bVar1;
  bool bVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  ushort uVar8;
  int iVar7;
  short sVar9;
  ushort uVar10;
  short sVar11;
  ushort uVar12;
  
  if ((((((v_pwr_flags & 0x800) == 0) && ((v_mon_faults_c & 0x4000) == 0)) ||
       ((v_tps_start_flags & 0x40) != 0)) ||
      (((v_thr_limp_level & 0x34) != 0 || ((v_mon_faults_a & 0x800) != 0)))) ||
     (((((v_eng_flags & 1) != 0 && (((v_pwr_flags & 0x800) != 0 && ((v_mon_faults_c & 0x80) == 0))))
       && ((v_tps_start_flags & 0x80) == 0)) && ((c_thr_test_en == '\0' || (DAT_09004c != -0x58)))))
     ) {
    PSW = PSW | 0x40;
  }
  else {
    PSW = PSW & 0xffbf;
  }
  uVar12 = v_mon_faults_c & 0x40;
  v_mon_faults_c = v_mon_faults_c & 0xffbf | PSW & 0x40;
  if (uVar12 == 0x40) {
    if ((v_mon_status & 4) == 0) {
      DAT_00fde4 = DAT_00fde4 | 2;
      P3 = P3 & 0xfffd;
    }
    else {
      DAT_00fde4 = DAT_00fde4 & 0xfffd;
      P3 = P3 | 2;
    }
    DAT_00d0a2 = v_thr_angle;
    DAT_00d0a4 = 0;
    DAT_00d0a6 = 0;
    DAT_00d0a8 = 0;
    iVar6 = (int)v_thr_angle * (int)-(DAT_090b20 + DAT_090b1e + DAT_090b1c);
    iVar7 = (int)v_thr_angle * (int)-(DAT_090b20 + DAT_090b1e);
    iVar4 = (int)v_thr_angle * (int)-DAT_090b20;
    DAT_00d0b6 = 0;
    DAT_00d0b8 = 0;
    goto LAB_0acece;
  }
  DAT_00fde4 = DAT_00fde4 & 0xfffd;
  P3 = P3 | 2;
  uVar5 = (int)DAT_00d0a2 * (int)DAT_090b14;
  if ((int)uVar5 < 0) {
    if ((int)uVar5 < -0x1fff0000) {
      uVar12 = 0x8000;
    }
    else {
LAB_0acc74:
      uVar12 = (ushort)uVar5 >> 0xe | (short)(uVar5 >> 0x10) << 2;
    }
  }
  else {
    if (uVar5 < 0x20000000) goto LAB_0acc74;
    uVar12 = 0x7fff;
  }
  DAT_00d0a2 = ((ushort)((int)v_thr_angle * (int)DAT_090b12) >> 0xe |
               (short)((uint)((int)v_thr_angle * (int)DAT_090b12) >> 0x10) << 2) - uVar12;
  iVar6 = (int)v_thr_setpoint * (int)DAT_090b22;
  sVar11 = (short)((uint)iVar6 >> 0x10);
  iVar7 = iVar6 + CONCAT22(DAT_00d0ac,DAT_00d0aa);
  if (SCARRY2(sVar11,DAT_00d0ac) !=
      SCARRY2(sVar11 + DAT_00d0ac,(ushort)CARRY2((ushort)iVar6,DAT_00d0aa))) {
    if (iVar7 < 0) {
      iVar7 = 0x7fffffff;
    }
    else {
      iVar7 = -0x80000000;
    }
  }
  sVar9 = (short)((uint)iVar7 >> 0x10);
  iVar6 = (int)DAT_00d0a2 * 0x4000;
  sVar11 = (short)((uint)iVar6 >> 0x10);
  uVar5 = iVar7 + (int)DAT_00d0a2 * -0x4000;
  if (SBORROW2(sVar9,sVar11) != SBORROW2(sVar9 - sVar11,(ushort)((ushort)iVar7 < (ushort)iVar6))) {
    if ((int)uVar5 < 0) {
      uVar5 = 0x7fffffff;
    }
    else {
      uVar5 = 0x80000000;
    }
  }
  DAT_00d0a8 = (ushort)(uVar5 >> 0x10);
  DAT_00d0a6 = (ushort)uVar5;
  if ((int)uVar5 < 0) {
    if ((int)uVar5 < -0x1fff0000) {
      DAT_00d0a4 = 0x8000;
    }
    else {
LAB_0accfe:
      DAT_00d0a4 = DAT_00d0a6 >> 0xe | DAT_00d0a8 << 2;
    }
  }
  else {
    if (uVar5 < 0x20000000) goto LAB_0accfe;
    DAT_00d0a4 = 0x7fff;
  }
  uVar3 = (ushort)((int)DAT_00d0a2 * (int)DAT_090b1c);
  uVar8 = (ushort)((uint)((int)DAT_00d0a2 * (int)DAT_090b1c) >> 0x10);
  uVar12 = (ushort)(DAT_00d0ae < uVar3);
  uVar10 = DAT_00d0ae - uVar3;
  sVar11 = (DAT_00d0b0 - uVar8) - uVar12;
  if (SBORROW2(DAT_00d0b0,uVar8) != SBORROW2(DAT_00d0b0 - uVar8,uVar12)) {
    if (DAT_00d0b0 < uVar8 || DAT_00d0b0 == uVar8 && DAT_00d0ae < uVar3) {
      sVar11 = 0x7fff;
      uVar10 = 0xffff;
    }
    else {
      sVar11 = -0x8000;
      uVar10 = 0;
    }
  }
  uVar12 = (ushort)((int)DAT_090b16 * (int)(short)DAT_00d0a4);
  sVar9 = (short)((uint)((int)DAT_090b16 * (int)(short)DAT_00d0a4) >> 0x10);
  DAT_00d0aa = uVar10 - uVar12;
  DAT_00d0ac = (sVar11 - sVar9) - (ushort)(uVar10 < uVar12);
  if (SBORROW2(sVar11,sVar9) != SBORROW2(sVar11 - sVar9,(ushort)(uVar10 < uVar12))) {
    if (DAT_00d0ac < 0) {
      DAT_00d0ac = 0x7fff;
      DAT_00d0aa = -1;
    }
    else {
      DAT_00d0ac = -0x8000;
      DAT_00d0aa = 0;
    }
  }
  uVar10 = (ushort)((int)DAT_00d0a2 * (int)DAT_090b1e);
  sVar9 = (short)((uint)((int)DAT_00d0a2 * (int)DAT_090b1e) >> 0x10);
  uVar12 = DAT_00d0b2 - uVar10;
  sVar11 = (DAT_00d0b4 - sVar9) - (ushort)(DAT_00d0b2 < uVar10);
  if (SBORROW2(DAT_00d0b4,sVar9) != SBORROW2(DAT_00d0b4 - sVar9,(ushort)(DAT_00d0b2 < uVar10))) {
    if (sVar11 < 0) {
      sVar11 = 0x7fff;
      uVar12 = 0xffff;
    }
    else {
      sVar11 = -0x8000;
      uVar12 = 0;
    }
  }
  uVar10 = (ushort)((int)DAT_090b18 * (int)(short)DAT_00d0a4);
  sVar9 = (short)((uint)((int)DAT_090b18 * (int)(short)DAT_00d0a4) >> 0x10);
  DAT_00d0ae = uVar12 - uVar10;
  DAT_00d0b0 = (sVar11 - sVar9) - (ushort)(uVar12 < uVar10);
  if (SBORROW2(sVar11,sVar9) != SBORROW2(sVar11 - sVar9,(ushort)(uVar12 < uVar10))) {
    if ((short)DAT_00d0b0 < 0) {
      DAT_00d0b0 = 0x7fff;
      DAT_00d0ae = -1;
    }
    else {
      DAT_00d0b0 = -0x8000;
      DAT_00d0ae = 0;
    }
  }
  iVar6 = (int)DAT_00d0a2 * (int)-DAT_090b20;
  sVar11 = (short)((uint)iVar6 >> 0x10);
  iVar7 = (int)DAT_090b1a * (int)(short)DAT_00d0a4;
  sVar9 = (short)((uint)iVar7 >> 0x10);
  iVar4 = iVar6 - iVar7;
  if (SBORROW2(sVar11,sVar9) != SBORROW2(sVar11 - sVar9,(ushort)((ushort)iVar6 < (ushort)iVar7))) {
    if (iVar4 < 0) {
      iVar4 = 0x7fffffff;
    }
    else {
      iVar4 = -0x80000000;
    }
  }
  DAT_00d0b4 = (short)((uint)iVar4 >> 0x10);
  DAT_00d0b2 = (ushort)iVar4;
  lib_absdiff_u16(v_thr_setpoint,v_thr_rest_angle);
  iVar4 = CONCAT22(DAT_00d0b4,DAT_00d0b2);
  iVar7 = CONCAT22(DAT_00d0b0,DAT_00d0ae);
  iVar6 = CONCAT22(DAT_00d0ac,DAT_00d0aa);
  PSW = PSW & 0xffbf | ((short)DAT_00d0a8 >> 0xf) * -0x40;
  uVar12 = DAT_00d0a6;
  uVar10 = DAT_00d0a8;
  if ((DAT_00d0a8 & 0x8000) != 0) {
    uVar12 = ~DAT_00d0a6 + 1;
    uVar10 = ~DAT_00d0a8 + (ushort)(0xfffe < ~DAT_00d0a6);
  }
  uVar3 = (ushort)((uint)uVar10 * (uint)DAT_090b24);
  if ((short)((uint)uVar10 * (uint)DAT_090b24 >> 0x10) == 0) {
    uVar10 = (ushort)((uint)uVar12 * (uint)DAT_090b24);
    uVar8 = (ushort)((uint)uVar12 * (uint)DAT_090b24 >> 0x10);
    uVar12 = uVar3 + uVar8;
    if ((CARRY2(uVar3,uVar8)) || ((short)uVar12 < 0)) goto LAB_0ace6a;
    if ((short)DAT_00d0a8 < 0) {
      uVar3 = ~uVar10;
      uVar10 = uVar3 + 1;
      uVar12 = ~uVar12 + (ushort)(0xfffe < uVar3);
    }
  }
  else {
LAB_0ace6a:
    if ((short)DAT_00d0a8 < 0) {
      uVar12 = 0x8000;
      uVar10 = 0;
    }
    else {
      uVar12 = 0x7fff;
      uVar10 = 0xffff;
    }
  }
  bVar1 = CARRY2(uVar10,DAT_00d0b6);
  DAT_00d0b6 = uVar10 + DAT_00d0b6;
  sVar11 = uVar12 + DAT_00d0b8;
  bVar2 = SCARRY2(uVar12,DAT_00d0b8);
  DAT_00d0b8 = uVar12 + DAT_00d0b8 + (ushort)bVar1;
  if (bVar2 != SCARRY2(sVar11,(ushort)bVar1)) {
    if (DAT_00d0b8 < 0) {
      DAT_00d0b8 = 0x7fff;
      DAT_00d0b6 = -1;
    }
    else {
      DAT_00d0b8 = -0x8000;
      DAT_00d0b6 = 0;
    }
  }
LAB_0acece:
  DAT_00d0b4 = (short)((uint)iVar4 >> 0x10);
  DAT_00d0b2 = (ushort)iVar4;
  DAT_00d0b0 = (ushort)((uint)iVar7 >> 0x10);
  DAT_00d0ae = (ushort)iVar7;
  DAT_00d0ac = (short)((uint)iVar6 >> 0x10);
  DAT_00d0aa = (ushort)iVar6;
  if ((PT3 < PW3) && (DAT_00d0b8 < 0 != (bool)DAT_00cd3e)) {
    PWMCON0 = PWMCON0 & 0xfff7 | 8;
  }
  PW3 = (short)((uint)(PP3 + 1) * (uint)(ushort)(DAT_00d0b8 << 1) >> 0x10);
  DAT_00cd3e = -1 < DAT_00d0b8;
  DAT_00d0a0 = DAT_00d0b8;
  return;
}


/* ---- disassembly ----
0acb62  mov [-r0],r8
0acb64  jnb 0xfd8a.0xb,0x0acb6a
0acb68  jmpr cc_UC,0x0acb70
0acb6a  LAB_0acb6a: jb 0xfd28.0xe,0x0acb70
0acb6e  jmpr cc_UC,0x0acba4
0acb70  LAB_0acb70: jb 0xfd6a.0x6,0x0acba4
0acb74  movb RL1,0xc804
0acb78  andb RL1,#0x34
0acb7c  jmpr cc_NE,0x0acba4
0acb7e  jb 0xfd20.0xb,0x0acba4
0acb82  jnb 0xfdbe.0x0,0x0acba8
0acb86  jb 0xfd8a.0xb,0x0acb8c
0acb8a  jmpr cc_UC,0x0acba8
0acb8c  LAB_0acb8c: jb 0xfd28.0x7,0x0acba8
0acb90  jb 0xfd6a.0x7,0x0acba8
0acb94  movb RL1,0x4c9
0acb98  jmpr cc_EQ,0x0acba4
0acb9a  movb RL1,0x804c
0acb9e  cmpb RL1,#0xa8
0acba2  jmpr cc_EQ,0x0acba8
0acba4  LAB_0acba4: bset 0xff10.0x6
0acba6  jmpr cc_UC,0x0acbaa
0acba8  LAB_0acba8: bclr 0xff10.0x6
0acbaa  LAB_0acbaa: bmov 0xfd28.0x6,0xff10.0x6
0acbae  jmpa cc_NN,0x0acc2c
0acbb2  jb 0xfd94.0x2,0x0acbbc
0acbb6  bset 0xfde4.0x1
0acbb8  bclr 0xffc4.0x1
0acbba  jmpr cc_UC,0x0acbc0
0acbbc  LAB_0acbbc: bclr 0xfde4.0x1
0acbbe  bset 0xffc4.0x1
0acbc0  LAB_0acbc0: mov r8,0xd0bc
0acbc4  mov 0xd0a2,r8
0acbc8  mov 0xd0a4,0xff1c
0acbcc  mov 0xd0a6,0xff1c
0acbd0  mov 0xd0a8,0xff1c
0acbd4  mov r4,0x8b20
0acbd8  add r4,0x8b1e
0acbdc  add r4,0x8b1c
0acbe0  neg r4
0acbe2  mov r5,0xd0bc
0acbe6  mul r5,r4
0acbe8  mov 0xd0aa,0xfe0e
0acbec  mov 0xd0ac,0xfe0c
0acbf0  mov r4,0x8b20
0acbf4  add r4,0x8b1e
0acbf8  neg r4
0acbfa  mov r5,0xd0bc
0acbfe  mul r5,r4
0acc00  mov 0xd0ae,0xfe0e
0acc04  mov 0xd0b0,0xfe0c
0acc08  mov r4,0x8b20
0acc0c  neg r4
0acc0e  mov r5,0xd0bc
0acc12  mul r5,r4
0acc14  mov 0xd0b2,0xfe0e
0acc18  mov 0xd0b4,0xfe0c
0acc1c  mov 0xd0a0,0xff1c
0acc20  mov 0xd0b6,0xff1c
0acc24  mov 0xd0b8,0xff1c
0acc28  jmpa cc_UC,0x0acece
0acc2c  LAB_0acc2c: bclr 0xfde4.0x1
0acc2e  bset 0xffc4.0x1
0acc30  mov r4,0xd0bc
0acc34  mov r5,0x8b12
0acc38  mul r4,r5
0acc3a  mov r5,0xfe0c
0acc3e  mov r6,0xfe0e
0acc42  shr r6,#0xe
0acc44  shl r5,#0x2
0acc46  or r6,r5
0acc48  mov r4,0xd0a2
0acc4c  mov r5,0x8b14
0acc50  mul r4,r5
0acc52  mov r4,0xfe0e
0acc56  mov r5,0xfe0c
0acc5a  jmpr cc_N,0x0acc68
0acc5c  cmp r5,#0x2000
0acc60  jmpr cc_C,0x0acc74
0acc62  mov r4,#0x7fff
0acc66  jmpr cc_UC,0x0acc7a
0acc68  LAB_0acc68: cmp r5,#0xe000
0acc6c  jmpr cc_SGT,0x0acc74
0acc6e  mov r4,#0x8000
0acc72  jmpr cc_UC,0x0acc7a
0acc74  LAB_0acc74: shr r4,#0xe
0acc76  shl r5,#0x2
0acc78  or r4,r5
0acc7a  LAB_0acc7a: sub r6,r4
0acc7c  mov 0xd0a2,r6
0acc80  mov r4,0xd0be
0acc84  mov r5,0x8b22
0acc88  mul r4,r5
0acc8a  mov r4,0xfe0e
0acc8e  mov r5,0xfe0c
0acc92  add r4,0xd0aa
0acc96  addc r5,0xd0ac
0acc9a  jmpr cc_NV,0x0accae
0acc9c  jmpr cc_N,0x0acca6
0acc9e  mov r5,#0x8000
0acca2  mov r4,#0x0
0acca4  jmpr cc_UC,0x0accae
0acca6  LAB_0acca6: mov r5,#0x7fff
0accaa  mov r4,#0xffff
0accae  LAB_0accae: mov r6,0xd0a2
0accb2  mov r7,#0x4000
0accb6  mul r6,r7
0accb8  sub r4,0xfe0e
0accbc  subc r5,0xfe0c
0accc0  jmpr cc_NV,0x0accd4
0accc2  jmpr cc_N,0x0acccc
0accc4  mov r5,#0x8000
0accc8  mov r4,#0x0
0accca  jmpr cc_UC,0x0accd4
0acccc  LAB_0acccc: mov r5,#0x7fff
0accd0  mov r4,#0xffff
0accd4  LAB_0accd4: mov 0xd0a6,r4
0accd8  mov 0xd0a8,r5
0accdc  mov r4,0xd0a6
0acce0  mov r5,0xd0a8
0acce4  jmpr cc_N,0x0accf2
0acce6  cmp r5,#0x2000
0accea  jmpr cc_C,0x0accfe
0accec  mov r4,#0x7fff
0accf0  jmpr cc_UC,0x0acd04
0accf2  LAB_0accf2: cmp r5,#0xe000
0accf6  jmpr cc_SGT,0x0accfe
0accf8  mov r4,#0x8000
0accfc  jmpr cc_UC,0x0acd04
0accfe  LAB_0accfe: shr r4,#0xe
0acd00  shl r5,#0x2
0acd02  or r4,r5
0acd04  LAB_0acd04: mov 0xd0a4,r4
0acd08  mov r6,0xd0ae
0acd0c  mov r7,0xd0b0
0acd10  mov r4,0xd0a2
0acd14  mov r5,0x8b1c
0acd18  mul r4,r5
0acd1a  sub r6,0xfe0e
0acd1e  subc r7,0xfe0c
0acd22  jmpr cc_NV,0x0acd36
0acd24  jmpr cc_C,0x0acd2e
0acd26  mov r7,#0x8000
0acd2a  mov r6,#0x0
0acd2c  jmpr cc_UC,0x0acd36
0acd2e  LAB_0acd2e: mov r7,#0x7fff
0acd32  mov r6,#0xffff
0acd36  LAB_0acd36: mov r4,0xd0a4
0acd3a  mov r5,0x8b16
0acd3e  mul r5,r4
0acd40  sub r6,0xfe0e
0acd44  subc r7,0xfe0c
0acd48  jmpr cc_NV,0x0acd5c
0acd4a  jmpr cc_N,0x0acd54
0acd4c  mov r7,#0x8000
0acd50  mov r6,#0x0
0acd52  jmpr cc_UC,0x0acd5c
0acd54  LAB_0acd54: mov r7,#0x7fff
0acd58  mov r6,#0xffff
0acd5c  LAB_0acd5c: mov 0xd0aa,r6
0acd60  mov 0xd0ac,r7
0acd64  mov r6,0xd0b2
0acd68  mov r7,0xd0b4
0acd6c  mov r4,0xd0a2
0acd70  mov r5,0x8b1e
0acd74  mul r4,r5
0acd76  sub r6,0xfe0e
0acd7a  subc r7,0xfe0c
0acd7e  jmpr cc_NV,0x0acd92
0acd80  jmpr cc_N,0x0acd8a
0acd82  mov r7,#0x8000
0acd86  mov r6,#0x0
0acd88  jmpr cc_UC,0x0acd92
0acd8a  LAB_0acd8a: mov r7,#0x7fff
0acd8e  mov r6,#0xffff
0acd92  LAB_0acd92: mov r4,0xd0a4
0acd96  mov r5,0x8b18
0acd9a  mul r5,r4
0acd9c  sub r6,0xfe0e
0acda0  subc r7,0xfe0c
0acda4  jmpr cc_NV,0x0acdb8
0acda6  jmpr cc_N,0x0acdb0
0acda8  mov r7,#0x8000
0acdac  mov r6,#0x0
0acdae  jmpr cc_UC,0x0acdb8
0acdb0  LAB_0acdb0: mov r7,#0x7fff
0acdb4  mov r6,#0xffff
0acdb8  LAB_0acdb8: mov 0xd0ae,r6
0acdbc  mov 0xd0b0,r7
0acdc0  mov r4,0xd0a2
0acdc4  mov r5,0x8b20
0acdc8  neg r5
0acdca  mul r4,r5
0acdcc  mov r6,0xfe0e
0acdd0  mov r7,0xfe0c
0acdd4  mov r4,0xd0a4
0acdd8  mov r5,0x8b1a
0acddc  mul r5,r4
0acdde  sub r6,0xfe0e
0acde2  subc r7,0xfe0c
0acde6  jmpr cc_NV,0x0acdfa
0acde8  jmpr cc_N,0x0acdf2
0acdea  mov r7,#0x8000
0acdee  mov r6,#0x0
0acdf0  jmpr cc_UC,0x0acdfa
0acdf2  LAB_0acdf2: mov r7,#0x7fff
0acdf6  mov r6,#0xffff
0acdfa  LAB_0acdfa: mov 0xd0b2,r6
0acdfe  mov 0xd0b4,r7
0ace02  mov r8,0xd0be
0ace06  sub r8,0xd0bc
0ace0a  mov r12,0xd0be
0ace0e  mov r13,0xd0c0
0ace12  calls 0x0a4ea8
0ace16  cmp r4,#0x0
0ace18  jmpr cc_NC,0x0ace26
0ace1a  mov r12,r8
0ace1c  calls 0x0dfe46
0ace20  cmp r4,#0x0
0ace22  jmpa cc_C,0x0ace82
0ace26  LAB_0ace26: mov r4,0xd0a6
0ace2a  mov r5,0xd0a8
0ace2e  bmov 0xff10.0x6,r5.0xf
0ace32  jnb r5.0xf,0x0ace3e
0ace36  cpl r4
0ace38  cpl r5
0ace3a  add r4,#0x1
0ace3c  addc r5,#0x0
0ace3e  LAB_0ace3e: mov r6,0x8b24
0ace42  mulu r5,r6
0ace44  cmp 0xfe0c,#0x0
0ace48  jmpr cc_NE,0x0ace6a
0ace4a  mov r7,0xfe0e
0ace4e  mulu r4,r6
0ace50  add r7,0xfe0c
0ace54  jmpr cc_C,0x0ace6a
0ace56  jmpr cc_N,0x0ace6a
0ace58  mov r6,0xfe0e
0ace5c  jnb 0xff10.0x6,0x0acea6
0ace60  cpl r6
0ace62  cpl r7
0ace64  add r6,#0x1
0ace66  addc r7,#0x0
0ace68  jmpr cc_UC,0x0acea6
0ace6a  LAB_0ace6a: jb 0xff10.0x6,0x0ace78
0ace6e  mov r7,#0x7fff
0ace72  mov r6,#0xffff
0ace76  jmpr cc_UC,0x0acea6
0ace78  LAB_0ace78: mov r7,#0x8000
0ace7c  mov r6,#0x0
0ace7e  jmpa cc_UC,0x0acea6
0ace82  LAB_0ace82: mov r6,0xff1c
0ace86  mov r12,r8
0ace88  calls 0x0dfe46
0ace8c  cmp r4,#0x0
0ace8e  jmpa cc_NC,0x0ace9a
0ace92  mov r7,0xff1c
0ace96  jmpa cc_UC,0x0acea6
0ace9a  LAB_0ace9a: mov r7,0x8b26
0ace9e  cmp r8,#0x0
0acea0  jmpa cc_SGE,0x0acea6
0acea4  neg r7
0acea6  LAB_0acea6: add r6,0xd0b6
0aceaa  addc r7,0xd0b8
0aceae  jmpr cc_NV,0x0acec2
0aceb0  jmpr cc_N,0x0aceba
0aceb2  mov r7,#0x8000
0aceb6  mov r6,#0x0
0aceb8  jmpr cc_UC,0x0acec2
0aceba  LAB_0aceba: mov r7,#0x7fff
0acebe  mov r6,#0xffff
0acec2  LAB_0acec2: mov 0xd0b6,r6
0acec6  mov 0xd0b8,r7
0aceca  mov 0xd0a0,r7
0acece  LAB_0acece: mov r8,0xf03e
0aced2  add r8,#0x1
0aced4  mov r14,0xd0a0
0aced8  shl r14,#0x1
0aceda  mulu r8,r14
0acedc  mov r13,0xfe0c
0acee0  mov r8,r13
0acee2  mov r13,0xff1c
0acee6  mov r12,r8
0acee8  mov r13,0xf036
0aceec  cmp r13,0xfe36
0acef0  jmpr cc_NC,0x0acf12
0acef2  mov r13,0xd0a0
0acef6  cmp r13,#0x0
0acef8  jmpr cc_SGE,0x0acefe
0acefa  mov r14,#0x1
0acefc  jmpr cc_UC,0x0acf00
0acefe  LAB_0acefe: mov r14,#0x0
0acf00  LAB_0acf00: movbz r8,0xcd3e
0acf04  cmp r14,r8
0acf06  jmpr cc_EQ,0x0acf12
0acf08  bclr 0xff30.0x3
0acf0a  mov 0xfe36,r12
0acf0e  bset 0xff30.0x3
0acf10  jmpr cc_UC,0x0acf16
0acf12  LAB_0acf12: mov 0xfe36,r12
0acf16  LAB_0acf16: mov r8,0xd0a0
0acf1a  cmp r8,#0x0
0acf1c  jmpr cc_SGE,0x0acf24
0acf1e  movb 0xcd3e,0xff1c
0acf22  jmpr cc_UC,0x0acf2a
0acf24  LAB_0acf24: movb RL1,#0x1
0acf26  movb 0xcd3e,RL1
0acf2a  LAB_0acf2a: mov r8,[r0+]
0acf2c  rets
*/
