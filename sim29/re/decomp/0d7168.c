// FUN_0d7168 @ 0d7168  (1490 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0d7168(void)

{
  bool bVar1;
  ushort uVar2;
  int iVar3;
  undefined2 uVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  undefined1 uVar9;
  byte bVar10;
  char cVar11;
  undefined2 uVar12;
  ushort uVar13;
  short sVar14;
  undefined2 uVar15;
  ushort uVar16;
  ushort unaff_r7;
  undefined4 uVar17;
  
  uVar12 = DAT_00d318;
  DAT_00d322 = uVar12;
  uVar13 = DAT_00fd2c;
  if (((uVar13 & 0x2000) == 0) ||
     ((uVar13 = DAT_00fd30, (uVar13 & 0x1000) != 0 && (DAT_00222d == '\0')))) {
    uVar13 = PSW;
    PSW = uVar13 | 0x40;
  }
  else {
    uVar13 = PSW;
    PSW = uVar13 & 0xffbf;
  }
  uVar16 = PSW;
  uVar13 = DAT_00fd30;
  if ((uVar13 & 0x100) == 0) {
    uVar13 = DAT_00fd1c;
    if ((((uVar13 & 0x1000) == 0) && (DAT_00222c == '\0')) ||
       (uVar13 = DAT_00fd1c, (uVar13 & 0x8000) != 0)) {
      uVar13 = DAT_00fd7e;
      DAT_00fd7e = uVar13 | 0x8000;
    }
    else {
      uVar13 = DAT_00fd7e;
      if ((uVar13 & 0x8000) == 0) {
        cVar11 = DAT_00e33f;
        if (cVar11 != '\0') {
          DAT_00e33f = cVar11 + -1;
        }
      }
      else {
        uVar13 = DAT_00fd7e;
        DAT_00fd7e = uVar13 & 0x7fff;
        DAT_00e33f = DAT_001ed0;
      }
    }
    uVar13 = DAT_00fd7e;
    if ((((uVar13 & 0x8000) == 0) && (uVar13 = DAT_00fd80, (uVar13 & 0x40) == 0)) &&
       ((uVar13 = DAT_00fd3e, (uVar13 & 0x10) == 0 &&
        ((DAT_00222b != '\0' || (uVar13 = DAT_00fdf4, (uVar13 & 8) == 0)))))) {
      cVar11 = DAT_00e33e;
      if (cVar11 != '\0') {
        DAT_00e33e = cVar11 + -1;
      }
      uVar13 = DAT_00fd7e;
      if ((uVar13 & 0x4000) != 0) {
        uVar13 = DAT_00fd7e;
        DAT_00fd7e = uVar13 & 0xbfff;
        DAT_00d320 = 0;
        uVar12 = DAT_00d198;
        DAT_00d316 = uVar12;
        DAT_00d314 = 0;
        DAT_00d324 = 0;
        DAT_00d326 = 0;
        DAT_00d32a = 0;
        DAT_00d32c = 0;
        DAT_00d32e = 0;
      }
    }
    else {
      uVar13 = DAT_00fd7e;
      if ((uVar13 & 0x4000) == 0) {
        uVar13 = DAT_00fd7e;
        DAT_00fd7e = uVar13 | 0x4000;
        DAT_00e33e = DAT_001ecf;
      }
    }
    if ((((((uVar16 & 0x40) == 0) || (uVar13 = DAT_00fd7e, (uVar13 & 0x4000) != 0)) ||
         (cVar11 = DAT_00e33e, cVar11 != '\0')) ||
        ((uVar13 = DAT_00fd7e, (uVar13 & 0x8000) != 0 || (cVar11 = DAT_00e33f, cVar11 != '\0')))) ||
       ((uVar13 = DAT_00d198, _DAT_001d1e <= uVar13 || (uVar13 <= _DAT_001d20)))) {
      uVar13 = DAT_00fd7e;
      DAT_00fd7e = uVar13 & 0xefff;
    }
    else {
      uVar13 = DAT_00fd7e;
      DAT_00fd7e = uVar13 | 0x1000;
    }
    uVar4 = DAT_00d3ee;
    uVar12 = DAT_00d376;
    uVar12 = FUN_0984b2(uVar4,uVar12);
    DAT_00d332 = uVar12;
    uVar13 = DAT_00fdf4;
    if ((uVar13 & 8) == 0) {
      uVar9 = DAT_00e062;
      uVar12 = FUN_098332(0x79d6,uVar9);
    }
    else {
      uVar9 = DAT_00e063;
      uVar12 = FUN_098332(0x79ce,uVar9);
    }
    uVar4 = DAT_00d32a;
    uVar17 = FUN_098bfa(uVar4,uVar12);
    sVar14 = (short)((uint)uVar17 >> 0x10);
    uVar13 = (ushort)uVar17;
    bVar1 = uVar13 < (ushort)&DAT_00c290;
    if ((short)((sVar14 + 0xb) - (ushort)bVar1) < 0 ==
        (SBORROW2(sVar14,-0xb) != SBORROW2(sVar14 + 0xb,(ushort)bVar1))) {
      uVar16 = (short)&UNK_00fff6 + sVar14;
      uVar2 = (ushort)(uVar13 < 0x3d5d);
      if ((uVar16 != uVar2 || uVar13 != 0x3d5d) &&
          (short)(uVar16 - uVar2) < 0 ==
          (SBORROW2(sVar14,10) != SBORROW2((short)&UNK_00fff6 + sVar14,(ushort)(uVar13 < 0x3d5d))))
      {
        uVar17 = 0xa3d5d;
      }
    }
    else {
      uVar17 = 0xfff5c290;
    }
    uVar17 = FUN_098d44((short)uVar17,(short)((uint)uVar17 >> 0x10),0x19);
    uVar13 = (ushort)uVar17 >> 9 | (short)((uint)uVar17 >> 0x10) << 7;
    DAT_00d334 = uVar13;
    uVar12 = DAT_00d332;
    FUN_09904a(uVar12,uVar13);
    uVar13 = DAT_00fdf4;
    if ((uVar13 & 8) == 0) {
      uVar9 = DAT_00e062;
      FUN_097756(0xfb5,0x3d,uVar9);
      FUN_097748((short)&DAT_001846,0x3d);
      uVar17 = FUN_0df5ea();
      uVar17 = FUN_098fba((short)uVar17,(short)((uint)uVar17 >> 0x10),5);
    }
    else {
      uVar9 = DAT_00e063;
      FUN_097756(0xf9a,0x3d,uVar9);
      FUN_097748((short)&DAT_001836,0x3d);
      uVar17 = FUN_0df5ea();
      uVar17 = FUN_098fba((short)uVar17,(short)((uint)uVar17 >> 0x10),5);
    }
    uVar12 = DAT_00d314;
    uVar4 = DAT_00d316;
    uVar17 = FUN_098480((short)uVar17,(short)((uint)uVar17 >> 0x10),uVar12,uVar4);
    DAT_00d314 = (short)uVar17;
    DAT_00d316 = (short)((uint)uVar17 >> 0x10);
    uVar12 = DAT_00d326;
    DAT_00d328 = uVar12;
    uVar12 = DAT_00d324;
    DAT_00d326 = uVar12;
    uVar4 = DAT_00d316;
    uVar12 = DAT_00d198;
    sVar14 = FUN_09910c(uVar4,uVar12);
    DAT_00d32a = sVar14;
    if (_DAT_001cb4 < sVar14) {
      DAT_00d324 = _DAT_001cb4;
    }
    else {
      sVar14 = DAT_00d32a;
      if (sVar14 < _DAT_001cb6) {
        DAT_00d324 = _DAT_001cb6;
      }
      else {
        uVar12 = DAT_00d32a;
        DAT_00d324 = uVar12;
      }
    }
    uVar12 = DAT_00d32e;
    DAT_00d330 = uVar12;
    uVar12 = DAT_00d32c;
    DAT_00d32e = uVar12;
    sVar14 = DAT_00d324;
    sVar5 = DAT_00d326;
    sVar6 = DAT_00d328;
    sVar7 = DAT_00d32e;
    sVar8 = DAT_00d330;
    iVar3 = (((int)_DAT_001a38 * (int)sVar14 + (int)_DAT_001a3a * (int)sVar5 +
             (int)_DAT_001a3c * (int)sVar6) - (int)_DAT_001a3e * (int)sVar7) -
            (int)_DAT_001a40 * (int)sVar8;
    uVar17 = FUN_098fba((short)iVar3,(short)((uint)iVar3 >> 0x10),0xe,iVar3);
    uVar16 = (ushort)((uint)uVar17 >> 0x10);
    uVar13 = (ushort)uVar17;
    if (uVar16 == uVar13 < 0x7fff && uVar13 == 0x7fff ||
        (short)uVar16 < (short)(ushort)(uVar13 < 0x7fff)) {
      if ((short)((uVar16 + 1) - (ushort)(uVar13 < 0x8000)) < 0 ==
          (SBORROW2(uVar16,-1) != SBORROW2(uVar16 + 1,(ushort)(uVar13 < 0x8000)))) {
        DAT_00d32c = uVar13;
      }
      else {
        DAT_00d32c = 0x8000;
      }
    }
    else {
      DAT_00d32c = 0x7fff;
    }
    uVar12 = DAT_00d324;
    sVar14 = DAT_00d32c;
    uVar12 = FUN_09904a(uVar12,sVar14 >> 6);
    DAT_00d31a = uVar12;
    uVar13 = DAT_00fdf4;
    if ((uVar13 & 8) == 0) {
      uVar9 = DAT_00e062;
      uVar15 = FUN_098332(0x79e6,uVar9);
      uVar4 = DAT_00d320;
      uVar12 = DAT_00d31a;
      sVar14 = FUN_0985e2(uVar4,uVar12,uVar15);
      DAT_00d320 = sVar14;
      uVar9 = DAT_00e062;
      sVar14 = FUN_097c9a(0x79fa,sVar14 + -0x8000,uVar9);
      DAT_00d31c = sVar14 + -0x8000;
      uVar12 = DAT_00d31a;
      sVar14 = FUN_0984b2(uVar12,sVar14 + -0x8000);
      DAT_00d31e = sVar14;
      uVar9 = DAT_00e062;
      sVar14 = FUN_097c9a(0x7a12,sVar14 + -0x8000,uVar9);
      DAT_00d318 = sVar14 + -0x8000;
    }
    else {
      uVar9 = DAT_00e063;
      uVar15 = FUN_098332(0x79de,uVar9);
      uVar4 = DAT_00d320;
      uVar12 = DAT_00d31a;
      sVar14 = FUN_0985e2(uVar4,uVar12,uVar15);
      DAT_00d320 = sVar14;
      uVar9 = DAT_00e063;
      sVar14 = FUN_097c9a(0x79ee,sVar14 + -0x8000,uVar9);
      DAT_00d31c = sVar14 + -0x8000;
      uVar12 = DAT_00d31a;
      sVar14 = FUN_0984b2(uVar12,sVar14 + -0x8000);
      DAT_00d31e = sVar14;
      uVar9 = DAT_00e063;
      sVar14 = FUN_097c9a(0x7a06,sVar14 + -0x8000,uVar9);
      DAT_00d318 = sVar14 + -0x8000;
    }
    uVar9 = DAT_00e2c0;
    FUN_0973ea(0x12d8,0x3d,uVar9);
    uVar12 = DAT_00d3d2;
    FUN_097440((short)&DAT_001710,0x3d,uVar12);
    uVar13 = DAT_00fdf4;
    if ((uVar13 & 8) == 0) {
      bVar10 = DAT_00e062;
      if (bVar10 < 5) {
                    /* WARNING: Could not emulate address calculation at 0x0d76bc */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((uint3)*(ushort *)((ushort)bVar10 * 2 + 0x7a32 & 0x3fff) | 0xd0000))();
        return;
      }
      uVar12 = FUN_0974f2(0x1250,0x3c);
    }
    else {
      bVar10 = DAT_00e09f;
      if ((bVar10 & 1) == 0) {
        bVar10 = DAT_00e063;
        if (bVar10 < 5) {
                    /* WARNING: Could not emulate address calculation at 0x0d7648 */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)((uint3)*(ushort *)((ushort)bVar10 * 2 + 0x7a28 & 0x3fff) | 0xd0000))();
          return;
        }
        uVar12 = FUN_0974f2(0x11d0,0x3c);
      }
      else {
        bVar10 = DAT_00e063;
        if (bVar10 < 5) {
                    /* WARNING: Could not emulate address calculation at 0x0d75c8 */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)((uint3)*(ushort *)((ushort)bVar10 * 2 + 0x7a1e & 0x3fff) | 0xd0000))();
          return;
        }
        uVar12 = FUN_0974f2(0x98a,0x3e);
      }
    }
    uVar4 = DAT_00d318;
    uVar17 = FUN_098bfa(uVar4,uVar12);
    sVar14 = (short)((uint)uVar17 >> 0x10);
    uVar13 = (ushort)uVar17;
    if ((short)((sVar14 + 0xcd) - (ushort)(uVar13 < 0x3334)) < 0 ==
        (SBORROW2(sVar14,-0xcd) != SBORROW2(sVar14 + 0xcd,(ushort)(uVar13 < 0x3334)))) {
      bVar1 = uVar13 < (ushort)&DAT_00cb34;
      uVar16 = (short)&UNK_00ff34 + sVar14;
      uVar2 = (ushort)bVar1;
      if ((uVar16 != uVar2 || uVar13 != (ushort)&DAT_00cb34) &&
          (short)(uVar16 - uVar2) < 0 ==
          (SBORROW2(sVar14,0xcc) != SBORROW2((short)&UNK_00ff34 + sVar14,(ushort)bVar1))) {
        uVar17 = 0xcccb34;
      }
    }
    else {
      uVar17 = 0xff333334;
    }
    uVar17 = FUN_098d44((short)uVar17,(short)((uint)uVar17 >> 0x10),5);
    unaff_r7 = (ushort)uVar17 >> 0xb | (short)((uint)uVar17 >> 0x10) << 5;
  }
  uVar13 = DAT_00fd7e;
  if (((uVar13 & 0x2000) == 0) && (uVar13 = DAT_00fd7e, (uVar13 & 0x1000) != 0)) {
    sVar14 = DAT_00d318;
    if (((_DAT_001ca4 < sVar14) && (uVar13 = DAT_00fd7e, (uVar13 & 0x400) == 0)) ||
       (uVar13 = DAT_00fd80, (uVar13 & 1) != 0)) {
      uVar13 = DAT_00fd80;
      DAT_00fd80 = uVar13 | 1;
      if (DAT_00222a == '\0') {
        sVar14 = DAT_00d318;
        if (sVar14 < _DAT_001ca6) {
          sVar6 = DAT_00d322;
          sVar14 = DAT_00d318;
          sVar5 = DAT_00d318;
          if (sVar6 != sVar5 && sVar6 - sVar5 < 0 == SBORROW2(sVar6,sVar14)) {
            uVar13 = DAT_00fd80;
            DAT_00fd80 = uVar13 & 0xfffe;
            uVar13 = DAT_00fd7e;
            DAT_00fd7e = uVar13 | 0x400;
          }
        }
      }
      else {
        uVar13 = DAT_00fd80;
        DAT_00fd80 = uVar13 & 0xfffe;
        uVar13 = DAT_00fd7e;
        DAT_00fd7e = uVar13 | 0x400;
      }
    }
    sVar14 = DAT_00d318;
    if (((sVar14 < _DAT_001ca0) && (uVar13 = DAT_00fd7e, (uVar13 & 0x400) == 0)) ||
       (uVar13 = DAT_00fd80, (uVar13 & 2) != 0)) {
      uVar13 = DAT_00fd80;
      DAT_00fd80 = uVar13 | 2;
      if (DAT_002229 == '\0') {
        sVar14 = DAT_00d318;
        if (_DAT_001ca2 < sVar14) {
          sVar6 = DAT_00d322;
          sVar14 = DAT_00d318;
          sVar5 = DAT_00d318;
          if (sVar6 - sVar5 < 0 != SBORROW2(sVar6,sVar14)) {
            uVar13 = DAT_00fd80;
            DAT_00fd80 = uVar13 & 0xfffd;
            uVar13 = DAT_00fd7e;
            DAT_00fd7e = uVar13 | 0x400;
          }
        }
      }
      else {
        uVar13 = DAT_00fd80;
        DAT_00fd80 = uVar13 & 0xfffd;
        uVar13 = DAT_00fd7e;
        DAT_00fd7e = uVar13 | 0x400;
      }
    }
  }
  else {
    uVar13 = DAT_00fd7e;
    DAT_00fd7e = uVar13 & 0xdfff;
    uVar13 = DAT_00fd7e;
    DAT_00fd7e = uVar13 & 0xfbff;
    DAT_00f80c = 0;
    uVar13 = DAT_00fd80;
    DAT_00fd80 = uVar13 & 0xfffd;
    uVar13 = DAT_00fd80;
    DAT_00fd80 = uVar13 & 0xfffe;
  }
  uVar13 = DAT_00fd7e;
  if (((uVar13 & 0x400) != 0) && (uVar13 = DAT_00fd7e, (uVar13 & 0x800) == 0)) {
    DAT_00f80c = (ushort)DAT_001dee;
  }
  uVar12 = DAT_00fd7e;
  uVar13 = DAT_00fd7e;
  uVar16 = DAT_00fd7e;
  DAT_00fd7e = uVar16 & 0xf7ff | ((uVar13 & 0x400) >> 10) << 0xb;
  uVar13 = DAT_00fd7e;
  if ((uVar13 & 0x400) == 0) {
    DAT_00d312 = 0;
  }
  else {
    DAT_00d312 = unaff_r7;
  }
  return;
}


/* ---- disassembly ----
0d7168  mov [-r0],r9
0d716a  mov [-r0],r8
0d716c  mov [-r0],r7
0d716e  sub r0,#0x4
0d7170  mov r4,0xd318
0d7174  mov 0xd322,r4
0d7178  jb 0xfd2c.0xd,0x0d717e
0d717c  jmpr cc_UC,0x0d718e
0d717e  LAB_0d717e: jnb 0xfd30.0xc,0x0d7192
0d7182  jmpr cc_UC,0x0d7184
0d7184  LAB_0d7184: movb RL4,0x222d
0d7188  cmpb RL4,#0x0
0d718a  jmpr cc_NE,0x0d7192
0d718c  jmpr cc_UC,0x0d718e
0d718e  LAB_0d718e: bset 0xff10.0x6
0d7190  jmpr cc_UC,0x0d7194
0d7192  LAB_0d7192: bclr 0xff10.0x6
0d7194  LAB_0d7194: bmov r9.0x0,0xff10.0x6
0d7198  jnb 0xfd30.0x8,0x0d71a0
0d719c  jmpa cc_UC,0x0d777e
0d71a0  LAB_0d71a0: jb 0xfd1c.0xc,0x0d71ac
0d71a4  movb RL4,0x222c
0d71a8  cmpb RL4,#0x0
0d71aa  jmpr cc_EQ,0x0d71b0
0d71ac  LAB_0d71ac: jnb 0xfd1c.0xf,0x0d71b4
0d71b0  LAB_0d71b0: bset 0xfd7e.0xf
0d71b2  jmpr cc_UC,0x0d71d2
0d71b4  LAB_0d71b4: jnb 0xfd7e.0xf,0x0d71c4
0d71b8  bclr 0xfd7e.0xf
0d71ba  movb RL4,0x1ed0
0d71be  movb 0xe33f,RL4
0d71c2  jmpr cc_UC,0x0d71d2
0d71c4  LAB_0d71c4: movb RL4,0xe33f
0d71c8  cmpb RL4,#0x0
0d71ca  jmpr cc_EQ,0x0d71d2
0d71cc  subb RL4,#0x1
0d71ce  movb 0xe33f,RL4
0d71d2  LAB_0d71d2: jb 0xfd7e.0xf,0x0d71ea
0d71d6  jb 0xfd80.0x6,0x0d71ea
0d71da  jb 0xfd3e.0x4,0x0d71ea
0d71de  movb RL4,0x222b
0d71e2  cmpb RL4,#0x0
0d71e4  jmpr cc_NE,0x0d71fa
0d71e6  jnb 0xfdf4.0x3,0x0d71fa
0d71ea  LAB_0d71ea: jb 0xfd7e.0xe,0x0d7232
0d71ee  bset 0xfd7e.0xe
0d71f0  movb RL4,0x1ecf
0d71f4  movb 0xe33e,RL4
0d71f8  jmpr cc_UC,0x0d7232
0d71fa  LAB_0d71fa: movb RL4,0xe33e
0d71fe  cmpb RL4,#0x0
0d7200  jmpr cc_EQ,0x0d7208
0d7202  subb RL4,#0x1
0d7204  movb 0xe33e,RL4
0d7208  LAB_0d7208: jnb 0xfd7e.0xe,0x0d7232
0d720c  bclr 0xfd7e.0xe
0d720e  mov 0xd320,0xff1c
0d7212  mov r4,0xd198
0d7216  mov 0xd316,r4
0d721a  mov 0xd314,0xff1c
0d721e  mov 0xd324,0xff1c
0d7222  mov 0xd326,0xff1c
0d7226  mov 0xd32a,0xff1c
0d722a  mov 0xd32c,0xff1c
0d722e  mov 0xd32e,0xff1c
0d7232  LAB_0d7232: jnb r9.0x0,0x0d7262
0d7236  jb 0xfd7e.0xe,0x0d7262
0d723a  movb RL4,0xe33e
0d723e  cmpb RL4,#0x0
0d7240  jmpr cc_NE,0x0d7262
0d7242  jb 0xfd7e.0xf,0x0d7262
0d7246  movb RL5,0xe33f
0d724a  cmpb RL5,#0x0
0d724c  jmpr cc_NE,0x0d7262
0d724e  mov r4,0xd198
0d7252  cmp r4,0x1d1e
0d7256  jmpr cc_NC,0x0d7262
0d7258  cmp r4,0x1d20
0d725c  jmpr cc_ULE,0x0d7262
0d725e  bset 0xfd7e.0xc
0d7260  jmpr cc_UC,0x0d7264
0d7262  LAB_0d7262: bclr 0xfd7e.0xc
0d7264  LAB_0d7264: mov r12,0xd3ee
0d7268  mov r13,0xd376
0d726c  calls 0x0984b2
0d7270  mov 0xd332,r4
0d7274  jnb 0xfdf4.0x3,0x0d7288
0d7278  mov r12,#0x79ce
0d727c  movbz r13,0xe063
0d7280  calls 0x098332
0d7284  mov r8,r4
0d7286  jmpr cc_UC,0x0d7296
0d7288  LAB_0d7288: mov r12,#0x79d6
0d728c  movbz r13,0xe062
0d7290  calls 0x098332
0d7294  mov r8,r4
0d7296  LAB_0d7296: mov r12,0xd32a
0d729a  mov r13,r8
0d729c  calls 0x098bfa
0d72a0  mov [r0],r4
0d72a2  mov [r0+#0x2],r5
0d72a6  sub r4,#0xc290
0d72aa  subc r5,#0xfff5
0d72ae  jmpr cc_SGE,0x0d72c0
0d72b0  mov r4,#0xc290
0d72b4  mov r5,#0xfff5
0d72b8  mov [r0],r4
0d72ba  mov [r0+#0x2],r5
0d72be  jmpr cc_UC,0x0d72dc
0d72c0  LAB_0d72c0: mov r4,[r0]
0d72c2  mov r5,[r0+#0x2]
0d72c6  sub r4,#0x3d5d
0d72ca  subc r5,#0xa
0d72ce  jmpr cc_SLE,0x0d72dc
0d72d0  mov r4,#0x3d5d
0d72d4  mov r5,#0xa
0d72d6  mov [r0],r4
0d72d8  mov [r0+#0x2],r5
0d72dc  LAB_0d72dc: mov r12,[r0]
0d72de  mov r13,[r0+#0x2]
0d72e2  mov r14,#0x19
0d72e6  calls 0x098d44
0d72ea  mov r2,r5
0d72ec  shr r4,#0x9
0d72ee  ashr r5,#0x9
0d72f0  shl r2,#0x7
0d72f2  or r4,r2
0d72f4  mov 0xd334,r4
0d72f8  mov r12,0xd332
0d72fc  mov r13,r4
0d72fe  calls 0x09904a
0d7302  mov r7,r4
0d7304  jnb 0xfdf4.0x3,0x0d7342
0d7308  mov r12,#0xf9a
0d730c  mov r13,#0x3d
0d7310  movbz r14,0xe063
0d7314  calls 0x097756
0d7318  mov r12,#0x1836
0d731c  mov r13,#0x3d
0d7320  calls 0x097748
0d7324  mov r5,#0x0
0d7326  mov r10,r7
0d7328  mov r11,r10
0d732a  ashr r11,#0xf
0d732c  calls 0x0df5ea
0d7330  mov r12,r4
0d7332  mov r13,r5
0d7334  mov r14,#0x5
0d7336  calls 0x098fba
0d733a  mov [r0],r4
0d733c  mov [r0+#0x2],r5
0d7340  jmpr cc_UC,0x0d737a
0d7342  LAB_0d7342: mov r12,#0xfb5
0d7346  mov r13,#0x3d
0d734a  movbz r14,0xe062
0d734e  calls 0x097756
0d7352  mov r12,#0x1846
0d7356  mov r13,#0x3d
0d735a  calls 0x097748
0d735e  mov r5,#0x0
0d7360  mov r10,r7
0d7362  mov r11,r10
0d7364  ashr r11,#0xf
0d7366  calls 0x0df5ea
0d736a  mov r12,r4
0d736c  mov r13,r5
0d736e  mov r14,#0x5
0d7370  calls 0x098fba
0d7374  mov [r0],r4
0d7376  mov [r0+#0x2],r5
0d737a  LAB_0d737a: mov r12,[r0]
0d737c  mov r13,[r0+#0x2]
0d7380  mov r14,0xd314
0d7384  mov r15,0xd316
0d7388  calls 0x098480
0d738c  mov 0xd314,r4
0d7390  mov 0xd316,r5
0d7394  mov r2,0xd326
0d7398  mov 0xd328,r2
0d739c  mov r3,0xd324
0d73a0  mov 0xd326,r3
0d73a4  mov r12,0xd316
0d73a8  mov r13,0xd198
0d73ac  calls 0x09910c
0d73b0  mov 0xd32a,r4
0d73b4  cmp r4,0x1cb4
0d73b8  jmpr cc_SLE,0x0d73c4
0d73ba  mov r5,0x1cb4
0d73be  mov 0xd324,r5
0d73c2  jmpr cc_UC,0x0d73e0
0d73c4  LAB_0d73c4: mov r4,0xd32a
0d73c8  cmp r4,0x1cb6
0d73cc  jmpr cc_SGE,0x0d73d8
0d73ce  mov r5,0x1cb6
0d73d2  mov 0xd324,r5
0d73d6  jmpr cc_UC,0x0d73e0
0d73d8  LAB_0d73d8: mov r4,0xd32a
0d73dc  mov 0xd324,r4
0d73e0  LAB_0d73e0: mov r4,0xd32e
0d73e4  mov 0xd330,r4
0d73e8  mov r5,0xd32c
0d73ec  mov 0xd32e,r5
0d73f0  mov r2,0x1a38
0d73f4  mov r1,0xd324
0d73f8  mul r2,r1
0d73fa  mov r3,0xfe0c
0d73fe  mov r2,0xfe0e
0d7402  mov r1,0x1a3a
0d7406  mov r4,r1
0d7408  mov r1,0xd326
0d740c  mul r4,r1
0d740e  mov r5,0xfe0c
0d7412  mov r4,0xfe0e
0d7416  add r2,r4
0d7418  addc r3,r5
0d741a  mov r1,0x1a3c
0d741e  mov r4,r1
0d7420  mov r1,0xd328
0d7424  mul r4,r1
0d7426  mov r5,0xfe0c
0d742a  mov r4,0xfe0e
0d742e  add r2,r4
0d7430  addc r3,r5
0d7432  mov r1,0x1a3e
0d7436  mov r4,r1
0d7438  mov r1,0xd32e
0d743c  mul r4,r1
0d743e  mov r5,0xfe0c
0d7442  mov r4,0xfe0e
0d7446  sub r2,r4
0d7448  subc r3,r5
0d744a  mov r1,0x1a40
0d744e  mov r4,r1
0d7450  mov r1,0xd330
0d7454  mul r4,r1
0d7456  mov r5,0xfe0c
0d745a  mov r4,0xfe0e
0d745e  sub r2,r4
0d7460  subc r3,r5
0d7462  mov [r0],r2
0d7464  mov [r0+#0x2],r3
0d7468  mov r12,r2
0d746a  mov r13,r3
0d746c  mov r14,#0xe
0d746e  calls 0x098fba
0d7472  mov [r0],r4
0d7474  mov [r0+#0x2],r5
0d7478  sub r4,#0x7fff
0d747c  subc r5,#0x0
0d747e  jmpr cc_SLE,0x0d748a
0d7480  mov r4,#0x7fff
0d7484  mov 0xd32c,r4
0d7488  jmpr cc_UC,0x0d74aa
0d748a  LAB_0d748a: mov r4,[r0]
0d748c  mov r5,[r0+#0x2]
0d7490  sub r4,#0x8000
0d7494  subc r5,#0xffff
0d7498  jmpr cc_SGE,0x0d74a4
0d749a  mov r4,#0x8000
0d749e  mov 0xd32c,r4
0d74a2  jmpr cc_UC,0x0d74aa
0d74a4  LAB_0d74a4: mov r4,[r0]
0d74a6  mov 0xd32c,r4
0d74aa  LAB_0d74aa: mov r12,0xd324
0d74ae  mov r13,0xd32c
0d74b2  ashr r13,#0x6
0d74b4  calls 0x09904a
0d74b8  mov 0xd31a,r4
0d74bc  jnb 0xfdf4.0x3,0x0d7524
0d74c0  mov r12,#0x79de
0d74c4  movbz r13,0xe063
0d74c8  calls 0x098332
0d74cc  mov r8,r4
0d74ce  mov r12,0xd320
0d74d2  mov r13,0xd31a
0d74d6  mov r14,r8
0d74d8  calls 0x0985e2
0d74dc  mov 0xd320,r4
0d74e0  mov r12,#0x79ee
0d74e4  mov r13,r4
0d74e6  add r13,#0x8000
0d74ea  movbz r14,0xe063
0d74ee  calls 0x097c9a
0d74f2  add r4,#0x8000
0d74f6  mov 0xd31c,r4
0d74fa  mov r12,0xd31a
0d74fe  mov r13,r4
0d7500  calls 0x0984b2
0d7504  mov 0xd31e,r4
0d7508  mov r12,#0x7a06
0d750c  mov r13,r4
0d750e  add r13,#0x8000
0d7512  movbz r14,0xe063
0d7516  calls 0x097c9a
0d751a  add r4,#0x8000
0d751e  mov 0xd318,r4
0d7522  jmpr cc_UC,0x0d7586
0d7524  LAB_0d7524: mov r12,#0x79e6
0d7528  movbz r13,0xe062
0d752c  calls 0x098332
0d7530  mov r8,r4
0d7532  mov r12,0xd320
0d7536  mov r13,0xd31a
0d753a  mov r14,r8
0d753c  calls 0x0985e2
0d7540  mov 0xd320,r4
0d7544  mov r12,#0x79fa
0d7548  mov r13,r4
0d754a  add r13,#0x8000
0d754e  movbz r14,0xe062
0d7552  calls 0x097c9a
0d7556  add r4,#0x8000
0d755a  mov 0xd31c,r4
0d755e  mov r12,0xd31a
0d7562  mov r13,r4
0d7564  calls 0x0984b2
0d7568  mov 0xd31e,r4
0d756c  mov r12,#0x7a12
0d7570  mov r13,r4
0d7572  add r13,#0x8000
0d7576  movbz r14,0xe062
0d757a  calls 0x097c9a
0d757e  add r4,#0x8000
0d7582  mov 0xd318,r4
0d7586  LAB_0d7586: mov r12,#0x12d8
0d758a  mov r13,#0x3d
0d758e  movbz r14,0xe2c0
0d7592  calls 0x0973ea
0d7596  mov r12,#0x1710
0d759a  mov r13,#0x3d
0d759e  mov r14,0xd3d2
0d75a2  calls 0x097440
0d75a6  jb 0xfdf4.0x3,0x0d75ae
0d75aa  jmpa cc_UC,0x0d76ac
0d75ae  LAB_0d75ae: movb RL4,0xe09f
0d75b2  andb RL4,#0x1
0d75b4  cmpb RL4,#0x0
0d75b6  jmpr cc_EQ,0x0d7638
0d75b8  movb RL4,0xe063
0d75bc  cmpb RL4,#0x4
0d75be  jmpr cc_UGT,0x0d7626
0d75c0  movbz r4,RL4
0d75c2  shl r4,#0x1
0d75c4  add r4,#0x7a1e
0d75c8  mov r4,[r4]
0d75ca  jmpi cc_UC,[r4]
0d7626  LAB_0d7626: mov r12,#0x98a
0d762a  mov r13,#0x3e
0d762e  calls 0x0974f2
0d7632  mov r8,r4
0d7634  jmpa cc_UC,0x0d771e
0d7638  LAB_0d7638: movb RL4,0xe063
0d763c  cmpb RL4,#0x4
0d763e  jmpr cc_UGT,0x0d769c
0d7640  movbz r4,RL4
0d7642  shl r4,#0x1
0d7644  add r4,#0x7a28
0d7648  mov r4,[r4]
0d764a  jmpi cc_UC,[r4]
0d769c  LAB_0d769c: mov r12,#0x11d0
0d76a0  mov r13,#0x3c
0d76a4  calls 0x0974f2
0d76a8  mov r8,r4
0d76aa  jmpr cc_UC,0x0d771e
0d76ac  LAB_0d76ac: movb RL4,0xe062
0d76b0  cmpb RL4,#0x4
0d76b2  jmpr cc_UGT,0x0d7710
0d76b4  movbz r4,RL4
0d76b6  shl r4,#0x1
0d76b8  add r4,#0x7a32
0d76bc  mov r4,[r4]
0d76be  jmpi cc_UC,[r4]
0d7710  LAB_0d7710: mov r12,#0x1250
0d7714  mov r13,#0x3c
0d7718  calls 0x0974f2
0d771c  mov r8,r4
0d771e  LAB_0d771e: mov r12,0xd318
0d7722  mov r13,r8
0d7724  calls 0x098bfa
0d7728  mov [r0],r4
0d772a  mov [r0+#0x2],r5
0d772e  sub r4,#0x3334
0d7732  subc r5,#0xff33
0d7736  jmpr cc_SGE,0x0d7748
0d7738  mov r4,#0x3334
0d773c  mov r5,#0xff33
0d7740  mov [r0],r4
0d7742  mov [r0+#0x2],r5
0d7746  jmpr cc_UC,0x0d7766
0d7748  LAB_0d7748: mov r4,[r0]
0d774a  mov r5,[r0+#0x2]
0d774e  sub r4,#0xcb34
0d7752  subc r5,#0xcc
0d7756  jmpr cc_SLE,0x0d7766
0d7758  mov r4,#0xcb34
0d775c  mov r5,#0xcc
0d7760  mov [r0],r4
0d7762  mov [r0+#0x2],r5
0d7766  LAB_0d7766: mov r12,[r0]
0d7768  mov r13,[r0+#0x2]
0d776c  mov r14,#0x5
0d776e  calls 0x098d44
0d7772  mov r2,r5
0d7774  shr r4,#0xb
0d7776  ashr r5,#0xb
0d7778  shl r2,#0x5
0d777a  or r4,r2
0d777c  mov r7,r4
0d777e  LAB_0d777e: jb 0xfd7e.0xd,0x0d7786
0d7782  jb 0xfd7e.0xc,0x0d7794
0d7786  LAB_0d7786: bclr 0xfd7e.0xd
0d7788  bclr 0xfd7e.0xa
0d778a  mov 0xf80c,0xff1c
0d778e  bclr 0xfd80.0x1
0d7790  bclr 0xfd80.0x0
0d7792  jmpr cc_UC,0x0d7808
0d7794  LAB_0d7794: mov r4,0xd318
0d7798  cmp r4,0x1ca4
0d779c  jmpr cc_SLE,0x0d77a2
0d779e  jnb 0xfd7e.0xa,0x0d77a6
0d77a2  LAB_0d77a2: jnb 0xfd80.0x0,0x0d77ce
0d77a6  LAB_0d77a6: bset 0xfd80.0x0
0d77a8  movb RL4,0x222a
0d77ac  cmpb RL4,#0x0
0d77ae  jmpr cc_EQ,0x0d77b6
0d77b0  bclr 0xfd80.0x0
0d77b2  bset 0xfd7e.0xa
0d77b4  jmpr cc_UC,0x0d77ce
0d77b6  LAB_0d77b6: mov r4,0xd318
0d77ba  cmp r4,0x1ca6
0d77be  jmpr cc_SGE,0x0d77ce
0d77c0  mov r5,0xd322
0d77c4  cmp r5,0xd318
0d77c8  jmpr cc_SLE,0x0d77ce
0d77ca  bclr 0xfd80.0x0
0d77cc  bset 0xfd7e.0xa
0d77ce  LAB_0d77ce: mov r4,0xd318
0d77d2  cmp r4,0x1ca0
0d77d6  jmpr cc_SGE,0x0d77dc
0d77d8  jnb 0xfd7e.0xa,0x0d77e0
0d77dc  LAB_0d77dc: jnb 0xfd80.0x1,0x0d7808
0d77e0  LAB_0d77e0: bset 0xfd80.0x1
0d77e2  movb RL4,0x2229
0d77e6  cmpb RL4,#0x0
0d77e8  jmpr cc_EQ,0x0d77f0
0d77ea  bclr 0xfd80.0x1
0d77ec  bset 0xfd7e.0xa
0d77ee  jmpr cc_UC,0x0d7808
0d77f0  LAB_0d77f0: mov r4,0xd318
0d77f4  cmp r4,0x1ca2
0d77f8  jmpr cc_SLE,0x0d7808
0d77fa  mov r5,0xd322
0d77fe  cmp r5,0xd318
0d7802  jmpr cc_SGE,0x0d7808
0d7804  bclr 0xfd80.0x1
0d7806  bset 0xfd7e.0xa
0d7808  LAB_0d7808: jnb 0xfd7e.0xa,0x0d7818
0d780c  jb 0xfd7e.0xb,0x0d7818
0d7810  movbz r4,0x1dee
0d7814  mov 0xf80c,r4
0d7818  LAB_0d7818: bmov 0xfd7e.0xb,0xfd7e.0xa
0d781c  jnb 0xfd7e.0xa,0x0d7826
0d7820  mov 0xd312,r7
0d7824  jmpr cc_UC,0x0d782a
0d7826  LAB_0d7826: mov 0xd312,0xff1c
0d782a  LAB_0d782a: add r0,#0x4
0d782c  mov r7,[r0+]
0d782e  mov r8,[r0+]
0d7830  mov r9,[r0+]
0d7832  rets
*/
