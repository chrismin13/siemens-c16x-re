// FUN_0d5212 @ 0d5212  (2004 bytes)

/* WARNING: Removing unreachable block (ram,0x0d5da2) */
/* WARNING: Removing unreachable block (ram,0x0d5d8e) */
/* WARNING: Removing unreachable block (ram,0x0d5d9a) */
/* WARNING: Removing unreachable block (ram,0x0d5da0) */
/* WARNING: Removing unreachable block (ram,0x0d5d96) */
/* WARNING: Removing unreachable block (ram,0x0d5da8) */
/* WARNING: Removing unreachable block (ram,0x0d5dc8) */
/* WARNING: Removing unreachable block (ram,0x0d5d22) */
/* WARNING: Removing unreachable block (ram,0x0d5cc2) */
/* WARNING: Removing unreachable block (ram,0x0d5d36) */
/* WARNING: Removing unreachable block (ram,0x0d5cae) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_0d5212(void)

{
  uint uVar1;
  ushort uVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 in_r4;
  ushort uVar5;
  short sVar6;
  undefined1 uVar9;
  undefined1 extraout_RH4;
  undefined2 uVar7;
  undefined2 uVar8;
  
  uVar9 = (undefined1)((ushort)in_r4 >> 8);
  uVar5 = DAT_00fd0e;
  if (((uVar5 & 0x20) != 0) && (uVar5 = DAT_00fd0e, (uVar5 & 0x40) != 0)) goto LAB_0d5aec;
  uVar5 = DAT_00fd0e;
  if ((uVar5 & 0x20) == 0) {
    uVar2 = DAT_00d4ee;
    sVar6 = DAT_00d2f6;
    uVar5 = sVar6 - (uVar2 & 0x3ff);
    if ((short)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    if ((uVar5 < _DAT_00212a) || (uVar5 = DAT_00fd7a, (uVar5 & 0x20) != 0)) {
      uVar5 = DAT_00fd7a;
      DAT_00fd7a = uVar5 & 0xffdf;
      DAT_00d2f6 = uVar2 & 0x3ff;
    }
    else {
      uVar5 = DAT_00fd7a;
      DAT_00fd7a = uVar5 | 0x20;
    }
    uVar2 = DAT_00d4ea;
    sVar6 = DAT_00d2f8;
    uVar5 = sVar6 - (uVar2 & 0x3ff);
    if ((short)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    if ((uVar5 < _DAT_00212a) || (uVar5 = DAT_00fd7a, (uVar5 & 0x40) != 0)) {
      uVar5 = DAT_00fd7a;
      DAT_00fd7a = uVar5 & 0xffbf;
      DAT_00d2f8 = uVar2 & 0x3ff;
    }
    else {
      uVar5 = DAT_00fd7a;
      DAT_00fd7a = uVar5 | 0x40;
    }
  }
  else {
    uVar2 = DAT_00d4ee;
    sVar6 = DAT_00d2f6;
    uVar5 = sVar6 - (uVar2 & 0x3ff);
    if ((short)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    if ((uVar5 < _DAT_00212c) || (uVar5 = DAT_00fd7a, (uVar5 & 0x20) != 0)) {
      uVar5 = DAT_00fd7a;
      DAT_00fd7a = uVar5 & 0xffdf;
      DAT_00d2f6 = uVar2 & 0x3ff;
    }
    else {
      uVar5 = DAT_00fd7a;
      DAT_00fd7a = uVar5 | 0x20;
    }
    uVar2 = DAT_00d4ea;
    sVar6 = DAT_00d2f8;
    uVar5 = sVar6 - (uVar2 & 0x3ff);
    if ((short)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    if ((uVar5 < _DAT_00212c) || (uVar5 = DAT_00fd7a, (uVar5 & 0x40) != 0)) {
      uVar5 = DAT_00fd7a;
      DAT_00fd7a = uVar5 & 0xffbf;
      DAT_00d2f8 = uVar2 & 0x3ff;
    }
    else {
      uVar5 = DAT_00fd7a;
      DAT_00fd7a = uVar5 | 0x40;
    }
  }
  uVar7 = DAT_00d2f6;
  uVar8 = DAT_00e780;
  uVar5 = FUN_09909e(uVar7,uVar8);
  uVar1 = (uint)_DAT_002060 * (uint)uVar5 >> 9;
  uVar5 = (ushort)uVar1;
  if (uVar1 == CONCAT12(uVar5 < _DAT_002058,_DAT_002058) ||
      (short)(uVar1 >> 0x10) == 0 && uVar5 < _DAT_002058) {
    DAT_00f6e6 = uVar5;
  }
  else {
    DAT_00f6e6 = _DAT_002058;
  }
  uVar8 = DAT_00e782;
  uVar7 = DAT_00d2f8;
  uVar5 = FUN_09909e(uVar8,uVar7,uVar1);
  uVar1 = (uint)_DAT_002060 * (uint)uVar5 >> 9;
  uVar5 = (ushort)uVar1;
  if (uVar1 == CONCAT12(uVar5 < _DAT_002058,_DAT_002058) ||
      (short)(uVar1 >> 0x10) == 0 && uVar5 < _DAT_002058) {
    DAT_00f6e8 = uVar5;
  }
  else {
    DAT_00f6e8 = _DAT_002058;
  }
  FUN_0d644c(uVar1);
  uVar2 = PSW;
  uVar5 = DAT_00fd78;
  DAT_00fd78 = uVar5 & 0xf7ff | ((uVar2 & 0x40) >> 6) << 0xb;
  uVar5 = DAT_00fd7c;
  if (((uVar5 & 0x400) == 0) &&
     ((uVar5 = DAT_00fd7c, (uVar5 & 0x200) != 0 || (uVar5 = DAT_00fd7c, (uVar5 & 0x10) != 0)))) {
    uVar5 = DAT_00fd7a;
    DAT_00fd7a = uVar5 | 8;
  }
  else {
    uVar5 = DAT_00fd7a;
    DAT_00fd7a = uVar5 & 0xfff7;
  }
  uVar5 = DAT_00fd7c;
  if (((uVar5 & 0x200) == 0) &&
     ((uVar5 = DAT_00fd7c, (uVar5 & 0x400) != 0 || (uVar5 = DAT_00fd7c, (uVar5 & 0x40) != 0)))) {
    uVar5 = DAT_00fd7a;
    DAT_00fd7a = uVar5 | 4;
  }
  else {
    uVar5 = DAT_00fd7a;
    DAT_00fd7a = uVar5 & 0xfffb;
  }
  uVar5 = DAT_00fd7c;
  if ((uVar5 & 0x20) == 0) {
    uVar5 = DAT_00fd7c;
    if (((uVar5 & 0x200) == 0) && (uVar5 = DAT_00fd7c, (uVar5 & 0x400) == 0)) {
      uVar5 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
      uVar5 = PSW;
      if ((uVar5 & 0x40) != 0) goto LAB_0d53d2;
    }
    uVar5 = DAT_00fd7a;
    DAT_00fd7a = uVar5 & 0xfffd;
  }
  else {
LAB_0d53d2:
    uVar5 = DAT_00fd7a;
    DAT_00fd7a = uVar5 | 2;
  }
  uVar5 = DAT_00fd7c;
  if (((((uVar5 & 0x200) == 0) || (uVar5 = DAT_00fd7c, (uVar5 & 0x400) == 0)) &&
      ((uVar5 = DAT_00fd7c, (uVar5 & 0x10) == 0 || (uVar5 = DAT_00fd7c, (uVar5 & 0x400) == 0)))) &&
     ((uVar5 = DAT_00fd7c, (uVar5 & 0x40) == 0 || (uVar5 = DAT_00fd7c, (uVar5 & 0x200) == 0)))) {
    uVar5 = DAT_00fd7a;
    DAT_00fd7a = uVar5 & 0xfffe;
  }
  else {
    uVar5 = DAT_00fd7a;
    DAT_00fd7a = uVar5 | 1;
  }
  uVar2 = DAT_00fd7c;
  uVar5 = DAT_00fd7a;
  DAT_00fd7a = uVar5 & 0xffef | ((uVar2 & 0x80) >> 7) << 4;
  uVar5 = DAT_00fd7a;
  if ((uVar5 & 0x800) == 0) {
    uVar5 = DAT_00fd52;
    if (((uVar5 & 8) == 0) &&
       (((uVar5 = DAT_00fd7c, (uVar5 & 0x800) == 0 || (uVar5 = DAT_00fd7c, (uVar5 & 0x1000) == 0))
        && (uVar5 = DAT_00fd7e, (uVar5 & 1) == 0)))) {
      uVar5 = DAT_00fd7a;
      if ((uVar5 & 1) == 0) {
        uVar5 = DAT_00fd7a;
        if ((uVar5 & 4) == 0) {
          uVar5 = DAT_00fd7a;
          if ((uVar5 & 8) == 0) {
            uVar5 = DAT_00fd7a;
            if ((uVar5 & 2) == 0) {
              uVar5 = DAT_00fd7c;
              if ((uVar5 & 0x100) == 0) {
                uVar7 = DAT_00f6e6;
                DAT_00f6ea = uVar7;
              }
              else {
                uVar7 = DAT_00f6e6;
                DAT_00f6ea = uVar7;
              }
            }
            else {
              uVar5 = DAT_00f6e6;
              uVar2 = DAT_00f6e8;
              uVar4 = DAT_00f6e8;
              if (uVar5 == uVar4 || uVar5 < uVar2) {
                uVar7 = DAT_00f6e8;
              }
              else {
                uVar7 = DAT_00f6e6;
              }
              DAT_00f6ea = uVar7;
            }
          }
          else {
            uVar7 = DAT_00f6e8;
            DAT_00f6ea = uVar7;
          }
        }
        else {
          uVar7 = DAT_00f6e6;
          DAT_00f6ea = uVar7;
        }
      }
    }
    else {
      DAT_00f6ea = _DAT_00204c;
    }
  }
  else {
    uVar7 = DAT_00f6e6;
    DAT_00f6ea = uVar7;
  }
  uVar5 = DAT_00fd7a;
  if ((uVar5 & 0x80) == 0) {
    uVar5 = DAT_00f6ea;
    DAT_00f6e0 = uVar5;
    DAT_00f6e4 = uVar5 >> 2;
    uVar5 = DAT_00f6ea;
    DAT_00f6e2 = uVar5 >> 2;
  }
  else {
    uVar5 = DAT_00f6ea;
    DAT_00f6e0 = uVar5;
    uVar2 = DAT_00fd7a;
    DAT_00fd7a = uVar2 & 0xff7f;
    DAT_00f6e4 = uVar5 >> 2;
    DAT_00f6e2 = uVar5 >> 2;
  }
  uVar7 = DAT_00f6e0;
  DAT_00f3fb = (undefined1)((ushort)uVar7 >> 8);
  bVar3 = DAT_00e382;
  if (((((DAT_002158 < bVar3) && (bVar3 = DAT_00e30e, DAT_001f5c <= bVar3)) &&
       ((bVar3 = DAT_00e30e, bVar3 <= DAT_001f4c &&
        ((bVar3 = DAT_00e311, DAT_002013 <= bVar3 && (uVar5 = DAT_00fd5a, (uVar5 & 0x80) == 0))))))
      && ((uVar5 = DAT_00fd0e, (uVar5 & 0x200) == 0 &&
          (((((uVar5 = DAT_00fd7c, (uVar5 & 0x800) == 0 &&
              (uVar5 = DAT_00fd7c, (uVar5 & 0x1000) == 0)) &&
             (uVar5 = DAT_00fd7c, (uVar5 & 0x8000) == 0)) &&
            ((uVar5 = DAT_00fd7e, (uVar5 & 1) == 0 && (uVar5 = DAT_00fd20, (uVar5 & 2) == 0)))) &&
           (uVar5 = DAT_00fd20, (uVar5 & 1) == 0)))))) &&
     (((uVar5 = DAT_00fd94, (uVar5 & 1) == 0 || (uVar5 = DAT_00fd78, (uVar5 & 0x8000) != 0)) ||
      ((uVar5 = DAT_00fd78, (uVar5 & 0x200) != 0 && (DAT_002295 != '\0')))))) {
    uVar5 = PSW;
    PSW = uVar5 | 0x40;
  }
  else {
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf;
  }
  uVar2 = PSW;
  uVar5 = DAT_00fd7a;
  DAT_00fd7a = uVar5 & 0xfbff | ((uVar2 & 0x40) >> 6) << 10;
  uVar5 = DAT_00fd30;
  if (((uVar5 & 0x100) == 0) && (uVar5 = DAT_00fd30, (uVar5 & 0x200) == 0)) {
    uVar5 = DAT_00fd78;
    DAT_00fd78 = uVar5 & 0xbfff;
    uVar5 = DAT_00fdf8;
    DAT_00fdf8 = uVar5 & 0xffdf;
  }
  sVar6 = DAT_00d2fe;
  if (sVar6 == 0) {
    uVar5 = DAT_00fd7a;
    if ((uVar5 & 0x2000) == 0) {
      uVar5 = DAT_00fd7a;
      if ((uVar5 & 0x400) != 0) {
        uVar5 = DAT_00fd78;
        if (((((uVar5 & 0x4000) == 0) && (uVar5 = DAT_00fdf8, (uVar5 & 0x20) == 0)) ||
            (uVar5 = DAT_00fd9a, (uVar5 & 4) != 0)) ||
           ((uVar5 = DAT_00fd9a, (uVar5 & 0x10) != 0 || (uVar5 = DAT_00fdaa, (uVar5 & 0x4000) == 0))
           )) {
          uVar5 = PSW;
          if ((uVar5 & 2) != 0) {
            DAT_00d2fe = 3;
            uVar5 = DAT_00fd78;
            DAT_00fd78 = uVar5 | 0x1000;
            sVar6 = FUN_0e6fc2();
            uVar5 = PWMCON0;
            PWMCON0 = uVar5 | 0x100;
            uVar5 = DAT_00fd7a;
            DAT_00fd7a = uVar5 | 0x200;
            DAT_00d2fc = 0;
            uVar5 = DAT_00fd7a;
            if ((uVar5 & 0x100) == 0) {
              sVar6 = FUN_0e82f0(0);
              uVar5 = DAT_00fd7a;
              DAT_00fd7a = uVar5 | 0x100;
            }
          }
        }
        else {
          sVar6 = 0;
          DAT_00d2fe = 2;
          uVar5 = DAT_00fd78;
          DAT_00fd78 = uVar5 | 0x1000;
          uVar5 = DAT_00fd78;
          DAT_00fd78 = uVar5 | 0x40;
          uVar5 = DAT_00fd7a;
          DAT_00fd7a = uVar5 | 0x200;
          DAT_00d2fc = 0;
        }
      }
    }
    else {
      uVar5 = DAT_00fd9a;
      if (((uVar5 & 4) == 0) && (uVar5 = DAT_00fd9a, (uVar5 & 0x10) == 0)) {
        DAT_00d2fe = 1;
        uVar5 = DAT_00fd7a;
        DAT_00fd7a = uVar5 | 0x200;
        uVar5 = DAT_00fdaa;
        if ((uVar5 & 0x4000) != 0) {
          uVar5 = DAT_00fd78;
          DAT_00fd78 = uVar5 | 0x40;
        }
        uVar7 = DAT_00e788;
        uVar8 = DAT_00e78a;
        sVar6 = FUN_0d6076(uVar7,uVar8);
      }
    }
  }
  else if (sVar6 == 1) {
    sVar6 = FUN_0d60f0();
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      uVar5 = DAT_00fd7a;
      DAT_00fd7a = uVar5 & 0xdfff;
      DAT_00d2fe = 0;
      uVar5 = DAT_00fd78;
      DAT_00fd78 = uVar5 & 0xfdff;
      uVar5 = DAT_00fd7a;
      DAT_00fd7a = uVar5 & 0xfdff;
      uVar5 = DAT_00fd78;
      DAT_00fd78 = uVar5 & 0xffbf;
      uVar5 = DAT_00fd7a;
      if ((uVar5 & 0x4000) == 0) {
        uVar5 = DAT_00fd78;
        DAT_00fd78 = uVar5 | 0x4000;
      }
    }
    else {
      uVar5 = DAT_00fdaa;
      if ((uVar5 & 0x4000) != 0) {
        uVar5 = DAT_00fd78;
        DAT_00fd78 = uVar5 | 0x40;
      }
    }
  }
  else if (sVar6 == 2) {
    uVar5 = DAT_00fd7a;
    if ((((uVar5 & 0x400) == 0) || (uVar5 = DAT_00fd9e, (uVar5 & 4) != 0)) ||
       ((uVar5 = DAT_00fd30, (uVar5 & 0x100) == 0 && (uVar5 = DAT_00fd30, (uVar5 & 0x200) == 0)))) {
      DAT_00d2fe = 0;
      FUN_0d5ecc();
      sVar6 = FUN_0d5e9c();
      uVar5 = DAT_00fd78;
      DAT_00fd78 = uVar5 & 0xefff;
    }
    else {
      uVar5 = DAT_00fd78;
      if (((uVar5 & 0x4000) == 0) && (uVar5 = DAT_00fdf8, (uVar5 & 0x20) == 0)) {
        uVar5 = DAT_00fd78;
        if ((uVar5 & 0x8000) == 0) {
          DAT_00d2fe = 0;
          sVar6 = FUN_0d5e9c();
          uVar5 = DAT_00fd78;
          DAT_00fd78 = uVar5 & 0xefff;
        }
        else {
          DAT_00d2fe = 0;
          FUN_0d5ecc();
          sVar6 = FUN_0d5e9c();
          uVar5 = DAT_00fd78;
          DAT_00fd78 = uVar5 & 0xefff;
        }
      }
    }
  }
  else if (sVar6 == 3) {
    uVar5 = DAT_00fd7a;
    if (((uVar5 & 0x400) == 0) || (uVar5 = DAT_00fdaa, (uVar5 & 0x4000) != 0)) {
      DAT_00d2fe = 0;
      FUN_0d5ecc();
      sVar6 = FUN_0d5e9c();
      uVar5 = DAT_00fd78;
      DAT_00fd78 = uVar5 & 0xefff;
    }
    else {
      uVar5 = DAT_00fd7a;
      if ((uVar5 & 0x800) == 0) {
        uVar5 = DAT_00fd78;
        if ((uVar5 & 0x8000) == 0) {
          DAT_00d2fe = 0;
          sVar6 = FUN_0d5e9c();
          uVar5 = DAT_00fd78;
          DAT_00fd78 = uVar5 & 0xefff;
        }
        else {
          DAT_00d2fe = 0;
          FUN_0d5ecc();
          sVar6 = FUN_0d5e9c();
          uVar5 = DAT_00fd78;
          DAT_00fd78 = uVar5 & 0xefff;
        }
      }
    }
  }
  else {
    DAT_00d2fe = 0;
  }
  uVar9 = (undefined1)((ushort)sVar6 >> 8);
  uVar5 = DAT_00fd7c;
  if ((((uVar5 & 8) != 0) && (uVar5 = DAT_00fd78, (uVar5 & 0x40) == 0)) &&
     (uVar5 = DAT_00fdd4, (uVar5 & 0x100) != 0)) {
    uVar5 = DAT_00fda6;
    DAT_00fda6 = uVar5 | 0x80;
    uVar5 = DAT_00fd78;
    DAT_00fd78 = uVar5 | 0x2000;
  }
  uVar5 = DAT_00fd78;
  uVar2 = DAT_00fd7c;
  DAT_00fd7c = uVar2 & 0xfff7 | ((uVar5 & 0x40) >> 6) << 3;
  uVar5 = DAT_00fd78;
  if ((uVar5 & 0x1000) != 0) {
    uVar5 = DAT_00d2fc;
    if (uVar5 < 0xb) {
                    /* WARNING: Could not emulate address calculation at 0x0d56d2 */
                    /* WARNING: Treating indirect jump as call */
      uVar5 = (*(code *)((uint3)*(ushort *)(uVar5 * 2 + 0x799e & 0x3fff) | 0xd0000))();
      return uVar5;
    }
    DAT_00d2fc = 1;
    FUN_0d5e9c();
    FUN_0d5ecc();
    uVar9 = extraout_RH4;
  }
LAB_0d5aec:
  DAT_00f408 = DAT_00f408 + '\x01';
  uVar5 = CONCAT11(uVar9,DAT_00f408);
  if (DAT_00f408 == '\n') {
    DAT_00f408 = '\0';
    uVar2 = DAT_00fd7c;
    DAT_00fd7c = uVar2 | 4;
  }
  else {
    uVar2 = DAT_00fd7c;
    DAT_00fd7c = uVar2 & 0xfffb;
  }
  uVar2 = DAT_00fd78;
  if (((uVar2 & 0x1000) == 0) && (uVar2 = DAT_00fd7c, (uVar2 & 4) != 0)) {
    uVar7 = DAT_00f6ec;
    uVar7 = FUN_09909e(uVar7,1);
    DAT_00f6ec = uVar7;
    uVar5 = DAT_00fd78;
    if (((uVar5 & 0x200) == 0) && (uVar5 = DAT_00fd78, (uVar5 & 0x800) == 0)) {
      uVar5 = DAT_00fd0e;
      if ((((uVar5 & 8) == 0) && (bVar3 = DAT_00e30e, DAT_0022eb < bVar3)) &&
         (uVar5 = DAT_00d194, uVar5 < _DAT_0022ee)) {
        uVar5 = DAT_00fd0e;
        if (((uVar5 & 0x10) == 0) || (uVar5 = DAT_00d2f6, _DAT_002122 <= uVar5)) {
          sVar6 = DAT_00d300;
          if ((sVar6 == 2) &&
             ((-1 < DAT_0022f0 &&
              (DAT_00f3fe = FUN_09908c((short)DAT_00f3fe,(short)DAT_0022f0 >> 2),
              DAT_00f3fe <= DAT_0022f2)))) {
            DAT_00f3fe = DAT_0022f2;
          }
          DAT_00f3fd = FUN_099064(DAT_00f3fd,1);
          sVar6 = DAT_00f6ec;
          if ((sVar6 == 0) && (sVar6 = DAT_00d300, sVar6 == 1)) {
            DAT_00d300 = 2;
          }
        }
        else if (DAT_00f3fd < DAT_0022e6) {
          DAT_00f3fd = FUN_09853e(DAT_00f3fd,1);
          sVar6 = DAT_00d300;
          if (sVar6 == 2) {
            DAT_00d300 = 1;
          }
        }
        else {
          DAT_00d300 = 1;
          DAT_00f6ec = _DAT_0022e8;
          DAT_00f3fe = FUN_0984c2((short)DAT_00f3fe,(short)DAT_0022f0);
          if (DAT_0022f1 <= DAT_00f3fe) {
            DAT_00f3fe = DAT_0022f1;
          }
        }
      }
    }
    else {
      DAT_00f3fe = '\0';
      DAT_00f3fd = 0;
      DAT_00d300 = 2;
    }
    sVar6 = DAT_00e784;
    sVar6 = FUN_0984b2(sVar6 + _DAT_002128,(short)DAT_00f3fe >> 2);
    if (sVar6 < 1) {
      sVar6 = 0;
    }
    else if (0x3ff < sVar6) {
      sVar6 = 0x3ff;
    }
    FUN_09aa3e((short)&DAT_00e780,sVar6);
    uVar8 = FUN_0984b2(_DAT_002128,(short)DAT_00f3fe >> 2);
    uVar7 = DAT_00e786;
    sVar6 = FUN_09904a(uVar7,uVar8);
    if (sVar6 < 1) {
      sVar6 = 0;
    }
    else if (0x3ff < sVar6) {
      sVar6 = 0x3ff;
    }
    FUN_09aa3e((short)&DAT_00e782,sVar6);
    uVar5 = DAT_00fd78;
    if (((uVar5 & 0x4000) == 0) || (uVar5 = DAT_00fd7a, (uVar5 & 0x400) != 0)) {
      uVar5 = DAT_00fd78;
      if ((uVar5 & 0x8000) == 0) {
        *(ushort *)(uint3)_DAT_0064a2 = *(ushort *)(uint3)_DAT_0064a2 & 0xffef;
        uVar5 = *(ushort *)(uint3)_DAT_0064a2 >> 8 & 1;
        uVar7 = PSW;
        uVar2 = PSW;
        uVar4 = PSW;
        PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
        uVar7 = DAT_00fd78;
        uVar4 = PSW;
        uVar2 = DAT_00fd78;
        DAT_00fd78 = uVar2 & 0x7fff | ((uVar4 & 0x40) >> 6) << 0xf;
      }
      else {
        *(ushort *)(uint3)_DAT_0064a2 = *(ushort *)(uint3)_DAT_0064a2 & 0xffef | 0x10;
        FUN_0ae28c(0x27,0x11,DAT_00178c,DAT_00178c,DAT_00178c);
        uVar5 = PSW;
        uVar5 = (ushort)(char)((uVar5 & 0x40) >> 6);
        uVar7 = PSW;
        uVar2 = PSW;
        uVar4 = PSW;
        PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
        uVar7 = DAT_00fd78;
        uVar4 = PSW;
        uVar2 = DAT_00fd78;
        DAT_00fd78 = uVar2 & 0x7fff | ((uVar4 & 0x40) >> 6) << 0xf;
      }
    }
    else {
      *(ushort *)(uint3)_DAT_0064a2 = *(ushort *)(uint3)_DAT_0064a2 & 0xffef | 0x10;
      FUN_0ae28c(0x27,0x11,DAT_00178c,DAT_00178c,DAT_00178c);
      uVar5 = PSW;
      uVar5 = (ushort)(char)((uVar5 & 0x40) >> 6);
      uVar7 = PSW;
      uVar2 = PSW;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
      uVar7 = DAT_00fd78;
      uVar4 = PSW;
      uVar2 = DAT_00fd78;
      DAT_00fd78 = uVar2 & 0x7fff | ((uVar4 & 0x40) >> 6) << 0xf;
      uVar2 = DAT_00fd78;
      DAT_00fd78 = uVar2 & 0xbfff;
    }
  }
  return uVar5;
}


/* ---- disassembly ----
0d5212  mov [-r0],r9
0d5214  mov [-r0],r8
0d5216  mov [-r0],r7
0d5218  mov [-r0],r6
0d521a  sub r0,#0x6
0d521c  jnb 0xfd0e.0x5,0x0d5228
0d5220  jnb 0xfd0e.0x6,0x0d5228
0d5224  jmpa cc_UC,0x0d5aec
0d5228  LAB_0d5228: jnb 0xfd0e.0x5,0x0d5292
0d522c  mov r9,0xd4ee
0d5230  and r9,#0x3ff
0d5234  mov r8,0xd2f6
0d5238  sub r8,r9
0d523a  mov r4,r8
0d523c  cmp r4,#0x0
0d523e  jmpr cc_SGE,0x0d5248
0d5240  jmpr cc_UC,0x0d5242
0d5242  LAB_0d5242: mov r4,r8
0d5244  neg r4
0d5246  jmpr cc_UC,0x0d524a
0d5248  LAB_0d5248: mov r4,r8
0d524a  LAB_0d524a: cmp r4,0x212c
0d524e  jmpr cc_C,0x0d5254
0d5250  jnb 0xfd7a.0x5,0x0d525c
0d5254  LAB_0d5254: bclr 0xfd7a.0x5
0d5256  mov 0xd2f6,r9
0d525a  jmpr cc_UC,0x0d525e
0d525c  LAB_0d525c: bset 0xfd7a.0x5
0d525e  LAB_0d525e: mov r8,0xd4ea
0d5262  and r8,#0x3ff
0d5266  mov r9,0xd2f8
0d526a  sub r9,r8
0d526c  mov r4,r9
0d526e  cmp r4,#0x0
0d5270  jmpr cc_SGE,0x0d527a
0d5272  jmpr cc_UC,0x0d5274
0d5274  LAB_0d5274: mov r4,r9
0d5276  neg r4
0d5278  jmpr cc_UC,0x0d527c
0d527a  LAB_0d527a: mov r4,r9
0d527c  LAB_0d527c: cmp r4,0x212c
0d5280  jmpr cc_C,0x0d5286
0d5282  jnb 0xfd7a.0x6,0x0d528e
0d5286  LAB_0d5286: bclr 0xfd7a.0x6
0d5288  mov 0xd2f8,r8
0d528c  jmpr cc_UC,0x0d52f6
0d528e  LAB_0d528e: bset 0xfd7a.0x6
0d5290  jmpr cc_UC,0x0d52f6
0d5292  LAB_0d5292: mov r9,0xd4ee
0d5296  and r9,#0x3ff
0d529a  mov r8,0xd2f6
0d529e  sub r8,r9
0d52a0  mov r4,r8
0d52a2  cmp r4,#0x0
0d52a4  jmpr cc_SGE,0x0d52ae
0d52a6  jmpr cc_UC,0x0d52a8
0d52a8  LAB_0d52a8: mov r4,r8
0d52aa  neg r4
0d52ac  jmpr cc_UC,0x0d52b0
0d52ae  LAB_0d52ae: mov r4,r8
0d52b0  LAB_0d52b0: cmp r4,0x212a
0d52b4  jmpr cc_C,0x0d52ba
0d52b6  jnb 0xfd7a.0x5,0x0d52c2
0d52ba  LAB_0d52ba: bclr 0xfd7a.0x5
0d52bc  mov 0xd2f6,r9
0d52c0  jmpr cc_UC,0x0d52c4
0d52c2  LAB_0d52c2: bset 0xfd7a.0x5
0d52c4  LAB_0d52c4: mov r8,0xd4ea
0d52c8  and r8,#0x3ff
0d52cc  mov r9,0xd2f8
0d52d0  sub r9,r8
0d52d2  mov r4,r9
0d52d4  cmp r4,#0x0
0d52d6  jmpr cc_SGE,0x0d52e0
0d52d8  jmpr cc_UC,0x0d52da
0d52da  LAB_0d52da: mov r4,r9
0d52dc  neg r4
0d52de  jmpr cc_UC,0x0d52e2
0d52e0  LAB_0d52e0: mov r4,r9
0d52e2  LAB_0d52e2: cmp r4,0x212a
0d52e6  jmpr cc_C,0x0d52ec
0d52e8  jnb 0xfd7a.0x6,0x0d52f4
0d52ec  LAB_0d52ec: bclr 0xfd7a.0x6
0d52ee  mov 0xd2f8,r8
0d52f2  jmpr cc_UC,0x0d52f6
0d52f4  LAB_0d52f4: bset 0xfd7a.0x6
0d52f6  LAB_0d52f6: mov r12,0xd2f6
0d52fa  mov r13,0xe780
0d52fe  calls 0x09909e
0d5302  mov r9,r4
0d5304  mov r4,0x2060
0d5308  mulu r4,r9
0d530a  mov r5,0xfe0c
0d530e  mov r4,0xfe0e
0d5312  mov r2,r5
0d5314  shr r4,#0x9
0d5316  shr r5,#0x9
0d5318  shl r2,#0x7
0d531a  or r4,r2
0d531c  mov [r0+#0x2],r4
0d5320  mov [r0+#0x4],r5
0d5324  mov r10,0x2058
0d5328  mov r11,#0x0
0d532a  sub r4,r10
0d532c  subc r5,r11
0d532e  jmpr cc_ULE,0x0d5336
0d5330  mov 0xf6e6,r10
0d5334  jmpr cc_UC,0x0d533e
0d5336  LAB_0d5336: mov r4,[r0+#0x2]
0d533a  mov 0xf6e6,r4
0d533e  LAB_0d533e: mov r12,0xe782
0d5342  mov r13,0xd2f8
0d5346  calls 0x09909e
0d534a  mov r9,r4
0d534c  mov r4,0x2060
0d5350  mulu r4,r9
0d5352  mov r5,0xfe0c
0d5356  mov r4,0xfe0e
0d535a  mov r2,r5
0d535c  shr r4,#0x9
0d535e  shr r5,#0x9
0d5360  shl r2,#0x7
0d5362  or r4,r2
0d5364  mov [r0+#0x2],r4
0d5368  mov [r0+#0x4],r5
0d536c  mov r10,0x2058
0d5370  mov r11,#0x0
0d5372  sub r4,r10
0d5374  subc r5,r11
0d5376  jmpr cc_ULE,0x0d537e
0d5378  mov 0xf6e8,r10
0d537c  jmpr cc_UC,0x0d5386
0d537e  LAB_0d537e: mov r4,[r0+#0x2]
0d5382  mov 0xf6e8,r4
0d5386  LAB_0d5386: calls 0x0d644c
0d538a  bmov 0xfd78.0xb,0xff10.0x6
0d538e  jb 0xfd7c.0xa,0x0d539e
0d5392  jb 0xfd7c.0x9,0x0d539a
0d5396  jnb 0xfd7c.0x4,0x0d539e
0d539a  LAB_0d539a: bset 0xfd7a.0x3
0d539c  jmpr cc_UC,0x0d53a0
0d539e  LAB_0d539e: bclr 0xfd7a.0x3
0d53a0  LAB_0d53a0: jb 0xfd7c.0x9,0x0d53b0
0d53a4  jb 0xfd7c.0xa,0x0d53ac
0d53a8  jnb 0xfd7c.0x6,0x0d53b0
0d53ac  LAB_0d53ac: bset 0xfd7a.0x2
0d53ae  jmpr cc_UC,0x0d53b2
0d53b0  LAB_0d53b0: bclr 0xfd7a.0x2
0d53b2  LAB_0d53b2: jb 0xfd7c.0x5,0x0d53d2
0d53b6  jb 0xfd7c.0x9,0x0d53d6
0d53ba  jb 0xfd7c.0xa,0x0d53d6
0d53be  mov r4,0x6574
0d53c2  mov r5,[r4]
0d53c4  and r5,#0xf
0d53c8  cmp r5,#0x0
0d53ca  bmovn 0xff10.0x6,0xff10.0x3
0d53ce  jnb 0xff10.0x6,0x0d53d6
0d53d2  LAB_0d53d2: bset 0xfd7a.0x1
0d53d4  jmpr cc_UC,0x0d53d8
0d53d6  LAB_0d53d6: bclr 0xfd7a.0x1
0d53d8  LAB_0d53d8: jnb 0xfd7c.0x9,0x0d53e0
0d53dc  jb 0xfd7c.0xa,0x0d53f0
0d53e0  LAB_0d53e0: jnb 0xfd7c.0x4,0x0d53e8
0d53e4  jb 0xfd7c.0xa,0x0d53f0
0d53e8  LAB_0d53e8: jnb 0xfd7c.0x6,0x0d53f4
0d53ec  jnb 0xfd7c.0x9,0x0d53f4
0d53f0  LAB_0d53f0: bset 0xfd7a.0x0
0d53f2  jmpr cc_UC,0x0d53f6
0d53f4  LAB_0d53f4: bclr 0xfd7a.0x0
0d53f6  LAB_0d53f6: bmov 0xfd7a.0x4,0xfd7c.0x7
0d53fa  jb 0xfd7a.0xb,0x0d5470
0d53fe  jb 0xfd52.0x3,0x0d540e
0d5402  jnb 0xfd7c.0xb,0x0d540a
0d5406  jb 0xfd7c.0xc,0x0d540e
0d540a  LAB_0d540a: jnb 0xfd7e.0x0,0x0d5418
0d540e  LAB_0d540e: mov r4,0x204c
0d5412  mov 0xf6ea,r4
0d5416  jmpr cc_UC,0x0d5478
0d5418  LAB_0d5418: jb 0xfd7a.0x0,0x0d5478
0d541c  jnb 0xfd7a.0x2,0x0d542a
0d5420  mov r4,0xf6e6
0d5424  mov 0xf6ea,r4
0d5428  jmpr cc_UC,0x0d5478
0d542a  LAB_0d542a: jnb 0xfd7a.0x3,0x0d5438
0d542e  mov r4,0xf6e8
0d5432  mov 0xf6ea,r4
0d5436  jmpr cc_UC,0x0d5478
0d5438  LAB_0d5438: jnb 0xfd7a.0x1,0x0d5458
0d543c  mov r4,0xf6e6
0d5440  cmp r4,0xf6e8
0d5444  jmpr cc_ULE,0x0d544e
0d5446  jmpr cc_UC,0x0d5448
0d5448  LAB_0d5448: mov r4,0xf6e6
0d544c  jmpr cc_UC,0x0d5452
0d544e  LAB_0d544e: mov r4,0xf6e8
0d5452  LAB_0d5452: mov 0xf6ea,r4
0d5456  jmpr cc_UC,0x0d5478
0d5458  LAB_0d5458: jnb 0xfd7c.0x8,0x0d5466
0d545c  mov r4,0xf6e6
0d5460  mov 0xf6ea,r4
0d5464  jmpr cc_UC,0x0d5478
0d5466  LAB_0d5466: mov r4,0xf6e6
0d546a  mov 0xf6ea,r4
0d546e  jmpr cc_UC,0x0d5478
0d5470  LAB_0d5470: mov r4,0xf6e6
0d5474  mov 0xf6ea,r4
0d5478  LAB_0d5478: jnb 0xfd7a.0x7,0x0d5492
0d547c  mov r4,0xf6ea
0d5480  mov 0xf6e0,r4
0d5484  bclr 0xfd7a.0x7
0d5486  shr r4,#0x2
0d5488  mov 0xf6e4,r4
0d548c  mov 0xf6e2,r4
0d5490  jmpr cc_UC,0x0d54aa
0d5492  LAB_0d5492: mov r4,0xf6ea
0d5496  mov 0xf6e0,r4
0d549a  shr r4,#0x2
0d549c  mov 0xf6e4,r4
0d54a0  mov r5,0xf6ea
0d54a4  shr r5,#0x2
0d54a6  mov 0xf6e2,r5
0d54aa  LAB_0d54aa: mov r4,0xf6e0
0d54ae  shr r4,#0x8
0d54b0  movb 0xf3fb,RL4
0d54b4  movb RL5,0xe382
0d54b8  cmpb RL5,0x2158
0d54bc  jmpr cc_ULE,0x0d5534
0d54be  jmpr cc_UC,0x0d54c0
0d54c0  LAB_0d54c0: movb RL4,0xe30e
0d54c4  cmpb RL4,0x1f5c
0d54c8  jmpr cc_NC,0x0d54cc
0d54ca  jmpr cc_UC,0x0d5534
0d54cc  LAB_0d54cc: movb RL4,0xe30e
0d54d0  cmpb RL4,0x1f4c
0d54d4  jmpr cc_ULE,0x0d54d8
0d54d6  jmpr cc_UC,0x0d5534
0d54d8  LAB_0d54d8: movb RL4,0xe311
0d54dc  cmpb RL4,0x2013
0d54e0  jmpr cc_NC,0x0d54e4
0d54e2  jmpr cc_UC,0x0d5534
0d54e4  LAB_0d54e4: jb 0xfd5a.0x7,0x0d5534
0d54e8  jmpr cc_UC,0x0d54ea
0d54ea  LAB_0d54ea: jb 0xfd0e.0x9,0x0d5534
0d54ee  jmpr cc_UC,0x0d54f0
0d54f0  LAB_0d54f0: jb 0xfd7c.0xb,0x0d5534
0d54f4  jmpr cc_UC,0x0d54f6
0d54f6  LAB_0d54f6: jb 0xfd7c.0xc,0x0d5534
0d54fa  jmpr cc_UC,0x0d54fc
0d54fc  LAB_0d54fc: jb 0xfd7c.0xf,0x0d5534
0d5500  jmpr cc_UC,0x0d5502
0d5502  LAB_0d5502: jb 0xfd7e.0x0,0x0d5534
0d5506  jmpr cc_UC,0x0d5508
0d5508  LAB_0d5508: jb 0xfd20.0x1,0x0d5534
0d550c  jmpr cc_UC,0x0d550e
0d550e  LAB_0d550e: jb 0xfd20.0x0,0x0d5534
0d5512  jmpr cc_UC,0x0d5514
0d5514  LAB_0d5514: jb 0xfd94.0x0,0x0d551a
0d5518  jmpr cc_UC,0x0d5530
0d551a  LAB_0d551a: jb 0xfd78.0xf,0x0d5530
0d551e  jmpr cc_UC,0x0d5520
0d5520  LAB_0d5520: jnb 0xfd78.0x9,0x0d5534
0d5524  jmpr cc_UC,0x0d5526
0d5526  LAB_0d5526: movb RL4,0x2295
0d552a  cmpb RL4,#0x0
0d552c  jmpr cc_NE,0x0d5530
0d552e  jmpr cc_UC,0x0d5534
0d5530  LAB_0d5530: bset 0xff10.0x6
0d5532  jmpr cc_UC,0x0d5536
0d5534  LAB_0d5534: bclr 0xff10.0x6
0d5536  LAB_0d5536: bmov 0xfd7a.0xa,0xff10.0x6
0d553a  jb 0xfd30.0x8,0x0d5546
0d553e  jb 0xfd30.0x9,0x0d5546
0d5542  bclr 0xfd78.0xe
0d5544  bclr 0xfdf8.0x5
0d5546  LAB_0d5546: mov r4,0xd2fe
0d554a  cmp r4,#0x0
0d554c  jmpr cc_EQ,0x0d5560
0d554e  cmp r4,#0x1
0d5550  jmpr cc_EQ,0x0d55f4
0d5552  cmp r4,#0x2
0d5554  jmpr cc_EQ,0x0d5618
0d5556  cmp r4,#0x3
0d5558  jmpa cc_EQ,0x0d5660
0d555c  jmpa cc_UC,0x0d569c
0d5560  LAB_0d5560: jnb 0xfd7a.0xd,0x0d5592
0d5564  jnb 0xfd9a.0x2,0x0d556c
0d5568  jmpa cc_UC,0x0d56a0
0d556c  LAB_0d556c: jnb 0xfd9a.0x4,0x0d5574
0d5570  jmpa cc_UC,0x0d56a0
0d5574  LAB_0d5574: mov r4,#0x1
0d5576  mov 0xd2fe,r4
0d557a  bset 0xfd7a.0x9
0d557c  jnb 0xfdaa.0xe,0x0d5582
0d5580  bset 0xfd78.0x6
0d5582  LAB_0d5582: mov r12,0xe788
0d5586  mov r13,0xe78a
0d558a  calls 0x0d6076
0d558e  jmpa cc_UC,0x0d56a0
0d5592  LAB_0d5592: jb 0xfd7a.0xa,0x0d559a
0d5596  jmpa cc_UC,0x0d56a0
0d559a  LAB_0d559a: jb 0xfd78.0xe,0x0d55a2
0d559e  jnb 0xfdf8.0x5,0x0d55c2
0d55a2  LAB_0d55a2: jb 0xfd9a.0x2,0x0d55c2
0d55a6  jb 0xfd9a.0x4,0x0d55c2
0d55aa  jnb 0xfdaa.0xe,0x0d55c2
0d55ae  mov r4,#0x2
0d55b0  mov 0xd2fe,r4
0d55b4  bset 0xfd78.0xc
0d55b6  bset 0xfd78.0x6
0d55b8  bset 0xfd7a.0x9
0d55ba  mov 0xd2fc,0xff1c
0d55be  jmpa cc_UC,0x0d56a0
0d55c2  LAB_0d55c2: bcmp 0xfd7a.0xb,0xfd9e.0x2
0d55c6  jb 0xff10.0x1,0x0d55ce
0d55ca  jmpa cc_UC,0x0d56a0
0d55ce  LAB_0d55ce: mov r4,#0x3
0d55d0  mov 0xd2fe,r4
0d55d4  bset 0xfd78.0xc
0d55d6  calls 0x0e6fc2
0d55da  bset 0xff30.0x8
0d55dc  bset 0xfd7a.0x9
0d55de  mov 0xd2fc,0xff1c
0d55e2  jnb 0xfd7a.0x8,0x0d55ea
0d55e6  jmpa cc_UC,0x0d56a0
0d55ea  LAB_0d55ea: mov r12,#0x0
0d55ec  calls 0x0e82f0
0d55f0  bset 0xfd7a.0x8
0d55f2  jmpr cc_UC,0x0d56a0
0d55f4  LAB_0d55f4: calls 0x0d60f0
0d55f8  jnb 0xff10.0x6,0x0d5604
0d55fc  jnb 0xfdaa.0xe,0x0d56a0
0d5600  bset 0xfd78.0x6
0d5602  jmpr cc_UC,0x0d56a0
0d5604  LAB_0d5604: bclr 0xfd7a.0xd
0d5606  mov 0xd2fe,0xff1c
0d560a  bclr 0xfd78.0x9
0d560c  bclr 0xfd7a.0x9
0d560e  bclr 0xfd78.0x6
0d5610  jb 0xfd7a.0xe,0x0d56a0
0d5614  bset 0xfd78.0xe
0d5616  jmpr cc_UC,0x0d56a0
0d5618  LAB_0d5618: jnb 0xfd7a.0xa,0x0d5628
0d561c  jb 0xfd9e.0x2,0x0d5628
0d5620  jb 0xfd30.0x8,0x0d5638
0d5624  jb 0xfd30.0x9,0x0d5638
0d5628  LAB_0d5628: mov 0xd2fe,0xff1c
0d562c  calls 0x0d5ecc
0d5630  calls 0x0d5e9c
0d5634  bclr 0xfd78.0xc
0d5636  jmpr cc_UC,0x0d56a0
0d5638  LAB_0d5638: jb 0xfd78.0xe,0x0d56a0
0d563c  jb 0xfdf8.0x5,0x0d56a0
0d5640  jnb 0xfd78.0xf,0x0d5654
0d5644  mov 0xd2fe,0xff1c
0d5648  calls 0x0d5ecc
0d564c  calls 0x0d5e9c
0d5650  bclr 0xfd78.0xc
0d5652  jmpr cc_UC,0x0d56a0
0d5654  LAB_0d5654: mov 0xd2fe,0xff1c
0d5658  calls 0x0d5e9c
0d565c  bclr 0xfd78.0xc
0d565e  jmpr cc_UC,0x0d56a0
0d5660  LAB_0d5660: jnb 0xfd7a.0xa,0x0d5668
0d5664  jnb 0xfdaa.0xe,0x0d5678
0d5668  LAB_0d5668: mov 0xd2fe,0xff1c
0d566c  calls 0x0d5ecc
0d5670  calls 0x0d5e9c
0d5674  bclr 0xfd78.0xc
0d5676  jmpr cc_UC,0x0d56a0
0d5678  LAB_0d5678: jb 0xfd7a.0xb,0x0d56a0
0d567c  jnb 0xfd78.0xf,0x0d5690
0d5680  mov 0xd2fe,0xff1c
0d5684  calls 0x0d5ecc
0d5688  calls 0x0d5e9c
0d568c  bclr 0xfd78.0xc
0d568e  jmpr cc_UC,0x0d56a0
0d5690  LAB_0d5690: mov 0xd2fe,0xff1c
0d5694  calls 0x0d5e9c
0d5698  bclr 0xfd78.0xc
0d569a  jmpr cc_UC,0x0d56a0
0d569c  LAB_0d569c: mov 0xd2fe,0xff1c
0d56a0  LAB_0d56a0: jnb 0xfd7c.0x3,0x0d56b0
0d56a4  jb 0xfd78.0x6,0x0d56b0
0d56a8  jnb 0xfdd4.0x8,0x0d56b0
0d56ac  bset 0xfda6.0x7
0d56ae  bset 0xfd78.0xd
0d56b0  LAB_0d56b0: bmov 0xfd7c.0x3,0xfd78.0x6
0d56b4  jb 0xfd78.0xc,0x0d56bc
0d56b8  jmpa cc_UC,0x0d5aec
0d56bc  LAB_0d56bc: movb RL6,#0x10
0d56c0  mov r4,0xd2fc
0d56c4  cmp r4,#0xa
0d56c8  jmpa cc_UGT,0x0d5ade
0d56cc  shl r4,#0x1
0d56ce  add r4,#0x799e
0d56d2  mov r4,[r4]
0d56d4  jmpi cc_UC,[r4]
0d5ade  LAB_0d5ade: mov r4,#0x1
0d5ae0  mov 0xd2fc,r4
0d5ae4  calls 0x0d5e9c
0d5ae8  calls 0x0d5ecc
0d5aec  LAB_0d5aec: subb 0xf408,0xff1e
0d5af0  movb RL4,0xf408
0d5af4  cmpb RL4,#0xa
0d5af8  jmpr cc_NE,0x0d5b02
0d5afa  movb 0xf408,0xff1c
0d5afe  bset 0xfd7c.0x2
0d5b00  jmpr cc_UC,0x0d5b04
0d5b02  LAB_0d5b02: bclr 0xfd7c.0x2
0d5b04  LAB_0d5b04: jnb 0xfd78.0xc,0x0d5b0c
0d5b08  jmpa cc_UC,0x0d5de2
0d5b0c  LAB_0d5b0c: jb 0xfd7c.0x2,0x0d5b14
0d5b10  jmpa cc_UC,0x0d5de2
0d5b14  LAB_0d5b14: mov r12,0xf6ec
0d5b18  mov r13,#0x1
0d5b1a  calls 0x09909e
0d5b1e  mov 0xf6ec,r4
0d5b22  jnb 0xfd78.0x9,0x0d5b2a
0d5b26  jmpa cc_UC,0x0d5c12
0d5b2a  LAB_0d5b2a: jnb 0xfd78.0xb,0x0d5b32
0d5b2e  jmpa cc_UC,0x0d5c12
0d5b32  LAB_0d5b32: jnb 0xfd0e.0x3,0x0d5b3a
0d5b36  jmpa cc_UC,0x0d5c20
0d5b3a  LAB_0d5b3a: movb RL4,0xe30e
0d5b3e  cmpb RL4,0x22eb
0d5b42  jmpa cc_ULE,0x0d5c20
0d5b46  mov r4,0xd194
0d5b4a  cmp r4,0x22ee
0d5b4e  jmpr cc_NC,0x0d5c20
0d5b50  jnb 0xfd0e.0x4,0x0d5bb8
0d5b54  mov r5,0xd2f6
0d5b58  cmp r5,0x2122
0d5b5c  jmpr cc_NC,0x0d5bb8
0d5b5e  movb RL4,0xf3fd
0d5b62  cmpb RL4,0x22e6
0d5b66  jmpr cc_C,0x0d5b9a
0d5b68  mov r4,#0x1
0d5b6a  mov 0xd300,r4
0d5b6e  mov r2,0x22e8
0d5b72  mov 0xf6ec,r2
0d5b76  movbs r12,0xf3fe
0d5b7a  movbs r13,0x22f0
0d5b7e  calls 0x0984c2
0d5b82  movb [r0],RL4
0d5b84  cmpb RL4,0x22f1
0d5b88  jmpr cc_SGE,0x0d5b90
0d5b8a  movb 0xf3fe,[r0]
0d5b8e  jmpr cc_UC,0x0d5c20
0d5b90  LAB_0d5b90: movb RL4,0x22f1
0d5b94  movb 0xf3fe,RL4
0d5b98  jmpr cc_UC,0x0d5c20
0d5b9a  LAB_0d5b9a: movbz r12,0xf3fd
0d5b9e  mov r13,#0x1
0d5ba0  calls 0x09853e
0d5ba4  movb 0xf3fd,RL4
0d5ba8  mov r4,0xd300
0d5bac  cmp r4,#0x2
0d5bae  jmpr cc_NE,0x0d5c20
0d5bb0  mov r5,#0x1
0d5bb2  mov 0xd300,r5
0d5bb6  jmpr cc_UC,0x0d5c20
0d5bb8  LAB_0d5bb8: mov r4,0xd300
0d5bbc  cmp r4,#0x2
0d5bbe  jmpr cc_NE,0x0d5bec
0d5bc0  movb RL4,0x22f0
0d5bc4  cmpb RL4,#0x0
0d5bc6  jmpr cc_SLT,0x0d5bec
0d5bc8  movbs r12,0xf3fe
0d5bcc  movbs r4,RL4
0d5bce  ashr r4,#0x2
0d5bd0  mov r13,r4
0d5bd2  calls 0x09908c
0d5bd6  movb [r0],RL4
0d5bd8  cmpb RL4,0x22f2
0d5bdc  jmpr cc_SLE,0x0d5be4
0d5bde  movb 0xf3fe,[r0]
0d5be2  jmpr cc_UC,0x0d5bec
0d5be4  LAB_0d5be4: movb RL4,0x22f2
0d5be8  movb 0xf3fe,RL4
0d5bec  LAB_0d5bec: movbz r12,0xf3fd
0d5bf0  mov r13,#0x1
0d5bf2  calls 0x099064
0d5bf6  movb 0xf3fd,RL4
0d5bfa  mov r4,0xf6ec
0d5bfe  cmp r4,#0x0
0d5c00  jmpr cc_NE,0x0d5c20
0d5c02  mov r5,0xd300
0d5c06  cmp r5,#0x1
0d5c08  jmpr cc_NE,0x0d5c20
0d5c0a  mov r2,#0x2
0d5c0c  mov 0xd300,r2
0d5c10  jmpr cc_UC,0x0d5c20
0d5c12  LAB_0d5c12: movb 0xf3fe,0xff1c
0d5c16  movb 0xf3fd,0xff1c
0d5c1a  mov r4,#0x2
0d5c1c  mov 0xd300,r4
0d5c20  LAB_0d5c20: mov r12,0xe784
0d5c24  add r12,0x2128
0d5c28  movbs r4,0xf3fe
0d5c2c  ashr r4,#0x2
0d5c2e  mov r13,r4
0d5c30  calls 0x0984b2
0d5c34  mov r7,r4
0d5c36  cmp r7,#0x0
0d5c38  jmpr cc_SGT,0x0d5c3e
0d5c3a  mov r9,#0x0
0d5c3c  jmpr cc_UC,0x0d5c4c
0d5c3e  LAB_0d5c3e: cmp r7,#0x3ff
0d5c42  jmpr cc_SLE,0x0d5c4a
0d5c44  mov r9,#0x3ff
0d5c48  jmpr cc_UC,0x0d5c4c
0d5c4a  LAB_0d5c4a: mov r9,r7
0d5c4c  LAB_0d5c4c: mov r12,#0xe780
0d5c50  mov r13,r9
0d5c52  calls 0x09aa3e
0d5c56  mov r12,0x2128
0d5c5a  movbs r4,0xf3fe
0d5c5e  ashr r4,#0x2
0d5c60  mov r13,r4
0d5c62  calls 0x0984b2
0d5c66  mov r13,r4
0d5c68  mov r12,0xe786
0d5c6c  calls 0x09904a
0d5c70  mov r7,r4
0d5c72  cmp r7,#0x0
0d5c74  jmpr cc_SGT,0x0d5c7a
0d5c76  mov r8,#0x0
0d5c78  jmpr cc_UC,0x0d5c88
0d5c7a  LAB_0d5c7a: cmp r7,#0x3ff
0d5c7e  jmpr cc_SLE,0x0d5c86
0d5c80  mov r8,#0x3ff
0d5c84  jmpr cc_UC,0x0d5c88
0d5c86  LAB_0d5c86: mov r8,r7
0d5c88  LAB_0d5c88: mov r12,#0xe782
0d5c8c  mov r13,r8
0d5c8e  calls 0x09aa3e
0d5c92  jnb 0xfd78.0xe,0x0d5d0a
0d5c96  jb 0xfd7a.0xa,0x0d5d0a
0d5c9a  movb RL6,#0x11
0d5c9e  mov r4,0x64a2
0d5ca2  mov r5,[r4]
0d5ca4  bfldl r5,#0x10,#0x10
0d5ca8  mov [r4],r5
0d5caa  mov r4,#0x1
0d5cac  cmp r4,#0x0
0d5cae  jmpr cc_EQ,0x0d5cee
0d5cb0  jmpr cc_UC,0x0d5cb2
0d5cb2  LAB_0d5cb2: mov r4,0x64a2
0d5cb6  mov r5,[r4]
0d5cb8  jnb r5.0x9,0x0d5cca
0d5cbc  jmpr cc_UC,0x0d5cbe
0d5cbe  LAB_0d5cbe: mov r4,#0x0
0d5cc0  cmp r4,#0x0
0d5cc2  jmpr cc_NE,0x0d5cc6
0d5cc4  jmpr cc_UC,0x0d5cca
0d5cc6  LAB_0d5cc6: movb RL4,#0x0
0d5cc8  jmpr cc_UC,0x0d5cea
0d5cca  LAB_0d5cca: movbz r4,0x178c
0d5cce  mov [-r0],r4
0d5cd0  mov r12,#0x27
0d5cd4  movbz r13,RL6
0d5cd6  movbz r14,0x178c
0d5cda  movbz r15,0x178c
0d5cde  calls 0x0ae28c
0d5ce2  add r0,#0x2
0d5ce4  movb RL4,#0x0
0d5ce6  bmov r4.0x0,0xff10.0x6
0d5cea  LAB_0d5cea: movbs r4,RL4
0d5cec  jmpr cc_UC,0x0d5cfa
0d5cee  LAB_0d5cee: mov r4,0x64a2
0d5cf2  mov r5,[r4]
0d5cf4  shr r5,#0x8
0d5cf6  and r5,#0x1
0d5cf8  mov r4,r5
0d5cfa  LAB_0d5cfa: cmp r4,#0x0
0d5cfc  bmovn 0xff10.0x6,0xff10.0x3
0d5d00  bmov 0xfd78.0xf,0xff10.0x6
0d5d04  bclr 0xfd78.0xe
0d5d06  jmpa cc_UC,0x0d5de2
0d5d0a  LAB_0d5d0a: jnb 0xfd78.0xf,0x0d5d7a
0d5d0e  movb RL6,#0x11
0d5d12  mov r4,0x64a2
0d5d16  mov r5,[r4]
0d5d18  bfldl r5,#0x10,#0x10
0d5d1c  mov [r4],r5
0d5d1e  mov r4,#0x1
0d5d20  cmp r4,#0x0
0d5d22  jmpr cc_EQ,0x0d5d62
0d5d24  jmpr cc_UC,0x0d5d26
0d5d26  LAB_0d5d26: mov r4,0x64a2
0d5d2a  mov r5,[r4]
0d5d2c  jnb r5.0x9,0x0d5d3e
0d5d30  jmpr cc_UC,0x0d5d32
0d5d32  LAB_0d5d32: mov r4,#0x0
0d5d34  cmp r4,#0x0
0d5d36  jmpr cc_NE,0x0d5d3a
0d5d38  jmpr cc_UC,0x0d5d3e
0d5d3a  LAB_0d5d3a: movb RL4,#0x0
0d5d3c  jmpr cc_UC,0x0d5d5e
0d5d3e  LAB_0d5d3e: movbz r4,0x178c
0d5d42  mov [-r0],r4
0d5d44  mov r12,#0x27
0d5d48  movbz r13,RL6
0d5d4a  movbz r14,0x178c
0d5d4e  movbz r15,0x178c
0d5d52  calls 0x0ae28c
0d5d56  add r0,#0x2
0d5d58  movb RL4,#0x0
0d5d5a  bmov r4.0x0,0xff10.0x6
0d5d5e  LAB_0d5d5e: movbs r4,RL4
0d5d60  jmpr cc_UC,0x0d5d6e
0d5d62  LAB_0d5d62: mov r4,0x64a2
0d5d66  mov r5,[r4]
0d5d68  shr r5,#0x8
0d5d6a  and r5,#0x1
0d5d6c  mov r4,r5
0d5d6e  LAB_0d5d6e: cmp r4,#0x0
0d5d70  bmovn 0xff10.0x6,0xff10.0x3
0d5d74  bmov 0xfd78.0xf,0xff10.0x6
0d5d78  jmpr cc_UC,0x0d5de2
0d5d7a  LAB_0d5d7a: movb RL6,#0x0
0d5d7c  mov r4,0x64a2
0d5d80  mov r5,[r4]
0d5d82  and r5,#0xffef
0d5d86  mov [r4],r5
0d5d88  mov r4,#0x0
0d5d8a  cmp r4,#0x0
0d5d8c  jmpr cc_EQ,0x0d5dcc
0d5d8e  jmpr cc_UC,0x0d5d90
0d5d90  LAB_0d5d90: mov r4,0x64a2
0d5d94  mov r5,[r4]
0d5d96  jnb r5.0x9,0x0d5da8
0d5d9a  jmpr cc_UC,0x0d5d9c
0d5d9c  LAB_0d5d9c: mov r4,#0x1
0d5d9e  cmp r4,#0x0
0d5da0  jmpr cc_NE,0x0d5da4
0d5da2  jmpr cc_UC,0x0d5da8
0d5da4  LAB_0d5da4: movb RL4,#0x0
0d5da6  jmpr cc_UC,0x0d5dc8
0d5da8  LAB_0d5da8: movbz r4,0x1705
0d5dac  mov [-r0],r4
0d5dae  mov r12,#0x27
0d5db2  movbz r13,RL6
0d5db4  movbz r14,0x1736
0d5db8  movbz r15,0x178c
0d5dbc  calls 0x0ae28c
0d5dc0  add r0,#0x2
0d5dc2  movb RL4,#0x0
0d5dc4  bmov r4.0x0,0xff10.0x6
0d5dc8  LAB_0d5dc8: movbs r4,RL4
0d5dca  jmpr cc_UC,0x0d5dd8
0d5dcc  LAB_0d5dcc: mov r4,0x64a2
0d5dd0  mov r5,[r4]
0d5dd2  shr r5,#0x8
0d5dd4  and r5,#0x1
0d5dd6  mov r4,r5
0d5dd8  LAB_0d5dd8: cmp r4,#0x0
0d5dda  bmovn 0xff10.0x6,0xff10.0x3
0d5dde  bmov 0xfd78.0xf,0xff10.0x6
0d5de2  LAB_0d5de2: add r0,#0x6
0d5de4  mov r6,[r0+]
0d5de6  mov r7,[r0+]
0d5de8  mov r8,[r0+]
0d5dea  mov r9,[r0+]
0d5dec  rets
*/
