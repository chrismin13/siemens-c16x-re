// FUN_0da20e @ 0da20e  (520 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0da20e(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  undefined2 uVar8;
  short sVar9;
  short sVar10;
  
  uVar7 = DAT_00fd7c;
  if (((uVar7 & 0x100) == 0) && (uVar7 = DAT_00fd7c, (uVar7 & 0x80) == 0)) {
    bVar6 = DAT_00e39e;
    if (DAT_0020da < bVar6) {
      DAT_00d416 = _DAT_0020d6;
    }
    else {
      bVar6 = DAT_00e39e;
      if (bVar6 < DAT_0020db) {
        DAT_00d416 = _DAT_0020d8;
      }
    }
    uVar8 = DAT_00d3d2;
    uVar3 = DAT_00d414;
    uVar7 = FUN_09909e(uVar8,uVar3);
    if (_DAT_0020dc < uVar7) {
      uVar8 = DAT_00d414;
      uVar8 = FUN_09854e(uVar8,_DAT_0020dc);
      DAT_00d3f8 = uVar8;
    }
    else {
      uVar8 = DAT_00d416;
      DAT_00d3f8 = uVar8;
    }
    uVar7 = DAT_00d3f8;
    uVar4 = DAT_00d416;
    if (uVar4 <= uVar7) {
      uVar8 = DAT_00d416;
      DAT_00d3f8 = uVar8;
    }
  }
  else {
    DAT_00d3f8 = _DAT_0020de;
  }
  uVar8 = DAT_00c8d2;
  DAT_00d414 = uVar8;
  cVar5 = DAT_00e35c;
  if (cVar5 == '\0') {
    FUN_0da866();
    DAT_00e35c = 3;
  }
  else {
    cVar5 = DAT_00e35c;
    DAT_00e35c = cVar5 + -1;
  }
  uVar7 = DAT_00fd30;
  if ((uVar7 & 0x100) == 0) {
    sVar9 = DAT_00c8be;
    sVar1 = DAT_00d370;
    sVar10 = DAT_00d370;
    if (sVar9 - sVar10 < 0 == SBORROW2(sVar9,sVar1)) {
      sVar9 = DAT_00d370;
    }
    else {
      sVar9 = DAT_00c8be;
    }
    sVar1 = DAT_00e4da;
    sVar10 = DAT_00e4da;
    if (sVar9 - sVar10 < 0 == SBORROW2(sVar9,sVar1)) {
      sVar9 = DAT_00e4da;
    }
    sVar1 = DAT_00e4dc;
    sVar10 = DAT_00e4dc;
    if (sVar9 - sVar10 < 0 == SBORROW2(sVar9,sVar1)) {
      sVar9 = DAT_00e4dc;
    }
    sVar1 = DAT_00d3f8;
    if (sVar1 <= sVar9) {
      sVar9 = DAT_00d3f8;
    }
    DAT_00d3fa = sVar9;
    sVar10 = DAT_00d3d2;
    sVar9 = DAT_00d33c;
    sVar1 = DAT_00d33c;
    if (sVar10 - sVar1 < 0 == SBORROW2(sVar10,sVar9)) {
      sVar10 = DAT_00d33c;
      DAT_00e35b = 6;
    }
    else {
      DAT_00e35b = 0;
    }
    sVar9 = DAT_00d460;
    if (sVar9 < sVar10) {
      DAT_00e35b = 4;
      sVar10 = sVar9;
    }
    sVar9 = DAT_00d418;
    if (sVar9 < sVar10) {
      DAT_00e35b = 1;
      sVar10 = sVar9;
    }
    sVar9 = DAT_00d3fa;
    if (sVar9 < sVar10) {
      DAT_00e35b = 2;
      sVar10 = sVar9;
    }
    DAT_00d3fe = sVar10;
    sVar10 = DAT_00d3fe;
    sVar9 = DAT_00d3b4;
    sVar1 = DAT_00d3b4;
    if (sVar10 == sVar1 || sVar10 - sVar1 < 0 != SBORROW2(sVar10,sVar9)) {
      uVar8 = DAT_00d3b4;
      DAT_00d400 = uVar8;
      DAT_00e35b = 0;
    }
    else {
      DAT_00d400 = sVar10;
    }
    sVar9 = DAT_00d45e;
    sVar1 = DAT_00e4e0;
    sVar10 = DAT_00e4e0;
    if (sVar9 - sVar10 < 0 == SBORROW2(sVar9,sVar1)) {
      uVar8 = DAT_00d45e;
    }
    else {
      uVar8 = DAT_00e4e0;
    }
    DAT_00d402 = uVar8;
    sVar9 = DAT_00d3fa;
    sVar1 = DAT_00d418;
    sVar10 = DAT_00d418;
    if (sVar9 - sVar10 < 0 == SBORROW2(sVar9,sVar1)) {
      sVar9 = DAT_00d418;
    }
    else {
      sVar9 = DAT_00d3fa;
    }
    sVar2 = DAT_00d402;
    sVar1 = DAT_00d400;
    sVar10 = DAT_00d400;
    if (sVar2 == sVar10 || sVar2 - sVar10 < 0 != SBORROW2(sVar2,sVar1)) {
      uVar7 = DAT_00fd82;
      DAT_00fd82 = uVar7 & 0xbfff;
      sVar1 = DAT_00d400;
      sVar10 = DAT_00d400;
      if (sVar9 - sVar10 < 0 == SBORROW2(sVar9,sVar1)) {
        uVar8 = DAT_00d400;
        DAT_00d3e0 = uVar8;
      }
      else {
        DAT_00d3e0 = sVar9;
        sVar1 = DAT_00d3fa;
        if (sVar9 == sVar1) {
          DAT_00e35b = 2;
        }
        else {
          DAT_00e35b = 1;
        }
      }
    }
    else {
      uVar7 = DAT_00fd82;
      DAT_00fd82 = uVar7 | 0x4000;
      sVar1 = DAT_00d402;
      sVar10 = DAT_00d402;
      if (sVar9 - sVar10 < 0 == SBORROW2(sVar9,sVar1)) {
        uVar8 = DAT_00d402;
        DAT_00d3e0 = uVar8;
        sVar9 = DAT_00d402;
        sVar1 = DAT_00e4e0;
        if (sVar9 == sVar1) {
          DAT_00e35b = 5;
        }
        else {
          DAT_00e35b = 3;
        }
      }
      else {
        DAT_00d3e0 = sVar9;
        sVar1 = DAT_00d3fa;
        if (sVar9 == sVar1) {
          DAT_00e35b = 2;
        }
        else {
          DAT_00e35b = 1;
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
0da20e  mov [-r0],r9
0da210  mov [-r0],r6
0da212  jb 0xfd7c.0x8,0x0da284
0da216  jb 0xfd7c.0x7,0x0da284
0da21a  movb RL4,0xe39e
0da21e  cmpb RL4,0x20da
0da222  jmpr cc_ULE,0x0da22e
0da224  mov r4,0x20d6
0da228  mov 0xd416,r4
0da22c  jmpr cc_UC,0x0da240
0da22e  LAB_0da22e: movb RL4,0xe39e
0da232  cmpb RL4,0x20db
0da236  jmpr cc_NC,0x0da240
0da238  mov r4,0x20d8
0da23c  mov 0xd416,r4
0da240  LAB_0da240: mov r12,0xd3d2
0da244  mov r13,0xd414
0da248  calls 0x09909e
0da24c  mov r6,0x20dc
0da250  cmp r4,r6
0da252  jmpr cc_ULE,0x0da264
0da254  mov r12,0xd414
0da258  mov r13,r6
0da25a  calls 0x09854e
0da25e  mov 0xd3f8,r4
0da262  jmpr cc_UC,0x0da26c
0da264  LAB_0da264: mov r4,0xd416
0da268  mov 0xd3f8,r4
0da26c  LAB_0da26c: mov r4,0xd3f8
0da270  cmp r4,0xd416
0da274  jmpr cc_NC,0x0da27a
0da276  jmpr cc_UC,0x0da278
0da278  LAB_0da278: jmpr cc_UC,0x0da282
0da27a  LAB_0da27a: mov r4,0xd416
0da27e  mov 0xd3f8,r4
0da282  LAB_0da282: jmpr cc_UC,0x0da28c
0da284  LAB_0da284: mov r4,0x20de
0da288  mov 0xd3f8,r4
0da28c  LAB_0da28c: mov r4,0xc8d2
0da290  mov 0xd414,r4
0da294  movb RL4,0xe35c
0da298  cmpb RL4,#0x0
0da29a  jmpr cc_NE,0x0da2a8
0da29c  calls 0x0da866
0da2a0  movb RL4,#0x3
0da2a2  movb 0xe35c,RL4
0da2a6  jmpr cc_UC,0x0da2ac
0da2a8  LAB_0da2a8: addb 0xe35c,0xff1e
0da2ac  LAB_0da2ac: jnb 0xfd30.0x8,0x0da2b4
0da2b0  jmpa cc_UC,0x0da410
0da2b4  LAB_0da2b4: mov r4,0xc8be
0da2b8  cmp r4,0xd370
0da2bc  jmpr cc_SGE,0x0da2c6
0da2be  jmpr cc_UC,0x0da2c0
0da2c0  LAB_0da2c0: mov r9,0xc8be
0da2c4  jmpr cc_UC,0x0da2ca
0da2c6  LAB_0da2c6: mov r9,0xd370
0da2ca  LAB_0da2ca: cmp r9,0xe4da
0da2ce  jmpr cc_SGE,0x0da2d4
0da2d0  jmpr cc_UC,0x0da2d2
0da2d2  LAB_0da2d2: jmpr cc_UC,0x0da2d8
0da2d4  LAB_0da2d4: mov r9,0xe4da
0da2d8  LAB_0da2d8: cmp r9,0xe4dc
0da2dc  jmpr cc_SGE,0x0da2e2
0da2de  jmpr cc_UC,0x0da2e0
0da2e0  LAB_0da2e0: jmpr cc_UC,0x0da2e6
0da2e2  LAB_0da2e2: mov r9,0xe4dc
0da2e6  LAB_0da2e6: mov r4,0xd3f8
0da2ea  cmp r9,r4
0da2ec  jmpr cc_SGE,0x0da2f4
0da2ee  jmpr cc_UC,0x0da2f0
0da2f0  LAB_0da2f0: mov r4,r9
0da2f2  jmpr cc_UC,0x0da2f8
0da2f4  LAB_0da2f4: mov r4,0xd3f8
0da2f8  LAB_0da2f8: mov 0xd3fa,r4
0da2fc  mov r5,0xd3d2
0da300  cmp r5,0xd33c
0da304  jmpr cc_SGE,0x0da30e
0da306  mov r9,r5
0da308  movb 0xe35b,0xff1c
0da30c  jmpr cc_UC,0x0da318
0da30e  LAB_0da30e: mov r9,0xd33c
0da312  movb RL4,#0x6
0da314  movb 0xe35b,RL4
0da318  LAB_0da318: mov r6,0xd460
0da31c  cmp r9,r6
0da31e  jmpr cc_SLE,0x0da328
0da320  mov r9,r6
0da322  movb RL4,#0x4
0da324  movb 0xe35b,RL4
0da328  LAB_0da328: mov r6,0xd418
0da32c  cmp r9,r6
0da32e  jmpr cc_SLE,0x0da338
0da330  mov r9,r6
0da332  movb RL4,#0x1
0da334  movb 0xe35b,RL4
0da338  LAB_0da338: mov r6,0xd3fa
0da33c  cmp r9,r6
0da33e  jmpr cc_SLE,0x0da348
0da340  mov r9,r6
0da342  movb RL4,#0x2
0da344  movb 0xe35b,RL4
0da348  LAB_0da348: mov 0xd3fe,r9
0da34c  mov r4,0xd3fe
0da350  cmp r4,0xd3b4
0da354  jmpr cc_SLE,0x0da35c
0da356  mov 0xd400,r4
0da35a  jmpr cc_UC,0x0da368
0da35c  LAB_0da35c: mov r4,0xd3b4
0da360  mov 0xd400,r4
0da364  movb 0xe35b,0xff1c
0da368  LAB_0da368: mov r4,0xd45e
0da36c  cmp r4,0xe4e0
0da370  jmpr cc_SGE,0x0da37a
0da372  jmpr cc_UC,0x0da374
0da374  LAB_0da374: mov r4,0xe4e0
0da378  jmpr cc_UC,0x0da37e
0da37a  LAB_0da37a: mov r4,0xd45e
0da37e  LAB_0da37e: mov 0xd402,r4
0da382  mov r5,0xd3fa
0da386  cmp r5,0xd418
0da38a  jmpr cc_SGE,0x0da394
0da38c  jmpr cc_UC,0x0da38e
0da38e  LAB_0da38e: mov r9,0xd3fa
0da392  jmpr cc_UC,0x0da398
0da394  LAB_0da394: mov r9,0xd418
0da398  LAB_0da398: mov r4,0xd402
0da39c  cmp r4,0xd400
0da3a0  jmpr cc_SLE,0x0da3e6
0da3a2  bset 0xfd82.0xe
0da3a4  cmp r9,0xd402
0da3a8  jmpr cc_SGE,0x0da3c4
0da3aa  mov 0xd3e0,r9
0da3ae  cmp r9,0xd3fa
0da3b2  jmpr cc_NE,0x0da3bc
0da3b4  movb RL4,#0x2
0da3b6  movb 0xe35b,RL4
0da3ba  jmpr cc_UC,0x0da410
0da3bc  LAB_0da3bc: movb RL4,#0x1
0da3be  movb 0xe35b,RL4
0da3c2  jmpr cc_UC,0x0da410
0da3c4  LAB_0da3c4: mov r4,0xd402
0da3c8  mov 0xd3e0,r4
0da3cc  mov r5,0xd402
0da3d0  cmp r5,0xe4e0
0da3d4  jmpr cc_NE,0x0da3de
0da3d6  movb RL4,#0x5
0da3d8  movb 0xe35b,RL4
0da3dc  jmpr cc_UC,0x0da410
0da3de  LAB_0da3de: movb RL4,#0x3
0da3e0  movb 0xe35b,RL4
0da3e4  jmpr cc_UC,0x0da410
0da3e6  LAB_0da3e6: bclr 0xfd82.0xe
0da3e8  cmp r9,0xd400
0da3ec  jmpr cc_SGE,0x0da408
0da3ee  mov 0xd3e0,r9
0da3f2  cmp r9,0xd3fa
0da3f6  jmpr cc_EQ,0x0da400
0da3f8  movb RL4,#0x1
0da3fa  movb 0xe35b,RL4
0da3fe  jmpr cc_UC,0x0da410
0da400  LAB_0da400: movb RL4,#0x2
0da402  movb 0xe35b,RL4
0da406  jmpr cc_UC,0x0da410
0da408  LAB_0da408: mov r4,0xd400
0da40c  mov 0xd3e0,r4
0da410  LAB_0da410: mov r6,[r0+]
0da412  mov r9,[r0+]
0da414  rets
*/
