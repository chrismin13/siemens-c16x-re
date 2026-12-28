// FUN_0da416 @ 0da416  (1044 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0da416(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  short sVar7;
  undefined2 uVar8;
  short sVar9;
  short sVar10;
  short sVar11;
  
  uVar5 = DAT_00fd30;
  if ((uVar5 & 0x100) != 0) {
    return;
  }
  if (DAT_002244 == '\0') {
    uVar8 = DAT_00d3be;
    DAT_00d408 = uVar8;
  }
  else {
    uVar6 = DAT_00d3be;
    uVar8 = DAT_00d358;
    uVar8 = FUN_09904a(uVar6,uVar8);
    DAT_00e4e8 = uVar8;
    DAT_00d408 = uVar8;
  }
  sVar10 = DAT_00d3e0;
  sVar11 = DAT_00d408;
  sVar9 = DAT_00d408;
  if (sVar10 - sVar9 < 0 == SBORROW2(sVar10,sVar11)) {
    uVar8 = DAT_00d408;
  }
  else {
    uVar8 = DAT_00d3e0;
  }
  DAT_00d3ee = uVar8;
  if (DAT_0022cf != '\0') {
    DAT_00d3e4 = _DAT_0020e6;
    goto LAB_0da6b4;
  }
  uVar6 = DAT_00d3ee;
  uVar8 = DAT_00cb28;
  uVar6 = FUN_0984b2(uVar6,uVar8);
  uVar8 = DAT_00d312;
  sVar10 = FUN_0984b2(uVar6,uVar8);
  if (sVar10 < 1) {
    sVar10 = 0;
  }
  DAT_00d410 = sVar10;
  uVar8 = DAT_00cb0e;
  uVar1 = DAT_00d3ee;
  uVar6 = DAT_00cb10;
  sVar10 = FUN_098924(uVar8,uVar1,uVar6);
  sVar11 = DAT_00d3d2;
  sVar9 = DAT_00d3d2;
  if (sVar10 == sVar9 || sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00d3d2;
  }
  sVar11 = DAT_00d39a;
  sVar9 = DAT_00d39a;
  if (sVar10 - sVar9 < 0 == SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00d39a;
  }
  DAT_00d40c = sVar10;
  sVar10 = DAT_00cb52;
  sVar11 = DAT_00d3d6;
  sVar9 = DAT_00d3d6;
  if (sVar10 == sVar9 || sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00d3d6;
  }
  else {
    sVar10 = DAT_00cb52;
  }
  sVar11 = DAT_00d36e;
  sVar9 = DAT_00d36e;
  if (sVar10 == sVar9 || sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00d36e;
  }
  sVar11 = DAT_00d38c;
  sVar9 = DAT_00d38c;
  if (sVar10 == sVar9 || sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00d38c;
  }
  sVar11 = DAT_00c8bc;
  sVar9 = DAT_00c8bc;
  if (sVar10 == sVar9 || sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00c8bc;
  }
  sVar11 = DAT_00c8b8;
  sVar9 = DAT_00c8b8;
  if (sVar10 == sVar9 || sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00c8b8;
  }
  sVar11 = DAT_00d368;
  sVar9 = DAT_00d368;
  if (sVar10 == sVar9 || sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00d368;
  }
  sVar11 = DAT_00f716;
  sVar9 = DAT_00f716;
  if (sVar10 == sVar9 || sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00f716;
  }
  if (0x7ffe < sVar10) {
    sVar10 = 0x7fff;
  }
  DAT_00d3fc = sVar10;
  uVar8 = DAT_00d3d2;
  uVar8 = FUN_0984b2(uVar8,sVar10);
  DAT_00d40a = uVar8;
  uVar8 = DAT_00cb0e;
  uVar1 = DAT_00d3d2;
  uVar6 = DAT_00cb18;
  sVar10 = FUN_098924(uVar8,uVar1,uVar6);
  sVar11 = DAT_00d3d2;
  sVar9 = DAT_00d3d2;
  if (sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00d3d2;
  }
  sVar11 = DAT_00d39a;
  sVar9 = DAT_00d39a;
  if (sVar10 != sVar9 && sVar10 - sVar9 < 0 == SBORROW2(sVar10,sVar11)) {
    sVar10 = DAT_00d39a;
  }
  uVar6 = DAT_00d3d2;
  uVar8 = DAT_00d356;
  sVar7 = FUN_0984b2(uVar6,uVar8);
  sVar11 = DAT_00d40c;
  sVar9 = DAT_00d40c;
  if (sVar7 - sVar9 < 0 == SBORROW2(sVar7,sVar11)) {
    sVar7 = DAT_00d40c;
  }
  sVar11 = DAT_00d40a;
  if (sVar11 < 1) {
    sVar11 = 0;
  }
  else {
    sVar11 = DAT_00d40a;
  }
  if (sVar10 <= sVar11) {
    sVar11 = sVar10;
  }
  sVar10 = DAT_00d40c;
  sVar9 = DAT_00d40c;
  if (sVar11 - sVar9 < 0 == SBORROW2(sVar11,sVar10)) {
    sVar11 = DAT_00d40c;
  }
  if (sVar11 <= sVar7) {
    sVar11 = sVar7;
  }
  DAT_00d3f4 = sVar11;
  uVar8 = DAT_00d376;
  uVar8 = FUN_0984b2(sVar11,uVar8);
  DAT_00d40e = uVar8;
  sVar10 = DAT_00d3f4;
  if (sVar10 == 0) {
    DAT_00d3ea = 0;
  }
  else {
    uVar6 = DAT_00d3d2;
    uVar8 = DAT_00d3be;
    uVar8 = FUN_0988b6(uVar6,uVar8,sVar10);
    DAT_00d3ea = uVar8;
  }
  uVar5 = DAT_00fd3c;
  if ((uVar5 & 0x4000) == 0) {
    DAT_00d404 = _DAT_002094;
    DAT_00d406 = _DAT_002096;
    uVar8 = _DAT_002098;
    uVar6 = _DAT_00209a;
  }
  else {
    DAT_00d404 = _DAT_0020a0;
    DAT_00d406 = _DAT_0020a2;
    uVar8 = _DAT_00209c;
    uVar6 = _DAT_00209e;
  }
  uVar2 = DAT_00d410;
  uVar1 = DAT_00d3ea;
  sVar9 = FUN_09904a(uVar2,uVar1);
  sVar10 = DAT_00d404;
  sVar11 = DAT_00d404;
  if (sVar9 - sVar11 < 0 == SBORROW2(sVar9,sVar10)) {
    sVar10 = DAT_00d406;
    sVar11 = DAT_00d406;
    if (sVar9 != sVar11 && sVar9 - sVar11 < 0 == SBORROW2(sVar9,sVar10)) goto LAB_0da65a;
    uVar1 = DAT_00d404;
    sVar10 = FUN_0984b2(uVar1,uVar8);
    if (sVar10 < sVar9) {
      uVar8 = DAT_00d406;
      sVar10 = FUN_09904a(uVar8,uVar6);
      if (sVar9 < sVar10) {
        uVar5 = DAT_00fd84;
        DAT_00fd84 = uVar5 & 0xfffe;
      }
    }
  }
  else {
LAB_0da65a:
    uVar5 = DAT_00fd84;
    DAT_00fd84 = uVar5 | 1;
  }
  if ((DAT_0022c5 == '\0') &&
     ((DAT_0022c4 != '\0' ||
      ((uVar5 = DAT_00fd82, (uVar5 & 0x80) != 0 && (uVar5 = DAT_00fd84, (uVar5 & 1) != 0)))))) {
    uVar5 = DAT_00fd82;
    DAT_00fd82 = uVar5 | 0x2000;
    uVar8 = DAT_00d410;
    DAT_00d3e4 = uVar8;
  }
  else {
    uVar5 = DAT_00fd82;
    DAT_00fd82 = uVar5 & 0xdfff;
    uVar8 = DAT_00d3ea;
    DAT_00d3e4 = uVar8;
  }
LAB_0da6b4:
  uVar5 = DAT_00fdf4;
  if ((uVar5 & 8) == 0) {
    uVar5 = DAT_00fd1c;
    if ((uVar5 & 0x1000) == 0) {
      uVar3 = DAT_00e2c0;
      uVar4 = DAT_00e30e;
      uVar8 = FUN_097e3e(0x7b66,uVar3,uVar4);
      DAT_00d3f2 = uVar8;
    }
    else {
      uVar3 = DAT_00e2c0;
      uVar4 = DAT_00e30e;
      uVar8 = FUN_097e3e(0x7b72,uVar3,uVar4);
      DAT_00d3f2 = uVar8;
    }
  }
  else {
    uVar5 = DAT_00fd1c;
    if ((uVar5 & 0x1000) == 0) {
      uVar3 = DAT_00e2c0;
      uVar4 = DAT_00e30e;
      uVar8 = FUN_097e3e(0x7b7e,uVar3,uVar4);
      DAT_00d3f2 = uVar8;
    }
    else {
      uVar3 = DAT_00e2c0;
      uVar4 = DAT_00e30e;
      uVar8 = FUN_097e3e(0x7b8a,uVar3,uVar4);
      DAT_00d3f2 = uVar8;
    }
  }
  uVar6 = DAT_00d3c0;
  uVar8 = DAT_00cb10;
  uVar8 = FUN_098ba0(uVar6,uVar8);
  DAT_00d3e8 = uVar8;
  sVar10 = DAT_00d3e4;
  sVar11 = DAT_00d3e8;
  sVar9 = DAT_00d3e8;
  if (sVar10 - sVar9 < 0 == SBORROW2(sVar10,sVar11)) {
    uVar8 = DAT_00d3e8;
    sVar9 = FUN_0984b2(uVar8,_DAT_0020ce);
    sVar10 = DAT_00d3e4;
    sVar11 = DAT_00d3e4;
    if (sVar9 - sVar11 < 0 != SBORROW2(sVar9,sVar10)) {
      uVar5 = DAT_00fd82;
      DAT_00fd82 = uVar5 & 0x7fff;
    }
  }
  else {
    uVar5 = DAT_00fd82;
    DAT_00fd82 = uVar5 | 0x8000;
  }
  sVar10 = _DAT_0020e6;
  if (DAT_0022cf == '\0') {
    sVar9 = DAT_00d3f4;
    sVar10 = DAT_00d33e;
    sVar11 = DAT_00d33e;
    if (sVar9 - sVar11 < 0 == SBORROW2(sVar9,sVar10)) {
      sVar10 = DAT_00d33e;
    }
    else {
      sVar10 = DAT_00d3f4;
    }
    sVar11 = DAT_00d464;
    if (sVar11 <= sVar10) {
      sVar10 = DAT_00d464;
    }
    DAT_00d412 = sVar10;
    sVar11 = DAT_00e4de;
    sVar9 = DAT_00e4de;
    if (sVar10 == sVar9 || sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
      sVar10 = DAT_00e4de;
    }
    else {
      sVar10 = DAT_00d412;
    }
    sVar11 = DAT_00d3b4;
    sVar9 = DAT_00d3b4;
    if (sVar10 == sVar9 || sVar10 - sVar9 < 0 != SBORROW2(sVar10,sVar11)) {
      sVar10 = DAT_00d3b4;
    }
    sVar11 = DAT_00d462;
    if (sVar10 <= sVar11) {
      sVar10 = sVar11;
    }
    sVar11 = DAT_00d41a;
    sVar9 = DAT_00d41a;
    if (sVar10 - sVar9 < 0 == SBORROW2(sVar10,sVar11)) {
      sVar10 = DAT_00d41a;
    }
    sVar11 = DAT_00d3fa;
    sVar9 = DAT_00d3fa;
    if (sVar10 - sVar9 < 0 == SBORROW2(sVar10,sVar11)) {
      sVar10 = DAT_00d3fa;
    }
    DAT_00d3f6 = sVar10;
    uVar8 = DAT_00cb26;
    sVar10 = FUN_0984b2(sVar10,uVar8);
  }
  uVar8 = DAT_00d3d0;
  sVar9 = FUN_0986d2(sVar10 >> 1,uVar8);
  DAT_00d3ec = sVar9;
  sVar10 = DAT_00d3f2;
  sVar11 = DAT_00d3f2;
  if (sVar9 == sVar11 || sVar9 - sVar11 < 0 != SBORROW2(sVar9,sVar10)) {
    uVar8 = DAT_00d3f2;
  }
  else {
    uVar8 = DAT_00d3ec;
  }
  DAT_00d3e6 = uVar8;
  uVar8 = FUN_098e8e(uVar8);
  DAT_00d3f0 = uVar8;
  uVar3 = DAT_00e2c0;
  uVar8 = FUN_097b7c(0x7b5a,uVar3,uVar8);
  DAT_00d3e2 = uVar8;
  return;
}


/* ---- disassembly ----
0da416  mov [-r0],r9
0da418  mov [-r0],r8
0da41a  mov [-r0],r7
0da41c  mov [-r0],r6
0da41e  jnb 0xfd30.0x8,0x0da426
0da422  jmpa cc_UC,0x0da820
0da426  LAB_0da426: movb RL4,0x2244
0da42a  cmpb RL4,#0x0
0da42c  jmpr cc_EQ,0x0da444
0da42e  mov r12,0xd3be
0da432  mov r13,0xd358
0da436  calls 0x09904a
0da43a  mov 0xe4e8,r4
0da43e  mov 0xd408,r4
0da442  jmpr cc_UC,0x0da44c
0da444  LAB_0da444: mov r4,0xd3be
0da448  mov 0xd408,r4
0da44c  LAB_0da44c: mov r4,0xd3e0
0da450  cmp r4,0xd408
0da454  jmpr cc_SGE,0x0da45e
0da456  jmpr cc_UC,0x0da458
0da458  LAB_0da458: mov r4,0xd3e0
0da45c  jmpr cc_UC,0x0da462
0da45e  LAB_0da45e: mov r4,0xd408
0da462  LAB_0da462: mov 0xd3ee,r4
0da466  movb RL4,0x22cf
0da46a  cmpb RL4,#0x0
0da46c  jmpa cc_NE,0x0da6ac
0da470  mov r12,0xd3ee
0da474  mov r13,0xcb28
0da478  calls 0x0984b2
0da47c  mov r12,r4
0da47e  mov r13,0xd312
0da482  calls 0x0984b2
0da486  mov r7,r4
0da488  cmp r7,#0x0
0da48a  jmpr cc_SLE,0x0da492
0da48c  jmpr cc_UC,0x0da48e
0da48e  LAB_0da48e: mov r4,r7
0da490  jmpr cc_UC,0x0da494
0da492  LAB_0da492: mov r4,#0x0
0da494  LAB_0da494: mov 0xd410,r4
0da498  mov r12,0xcb0e
0da49c  mov r13,0xd3ee
0da4a0  mov r14,0xcb10
0da4a4  calls 0x098924
0da4a8  mov r7,r4
0da4aa  cmp r7,0xd3d2
0da4ae  jmpr cc_SLE,0x0da4b4
0da4b0  jmpr cc_UC,0x0da4b2
0da4b2  LAB_0da4b2: jmpr cc_UC,0x0da4b8
0da4b4  LAB_0da4b4: mov r7,0xd3d2
0da4b8  LAB_0da4b8: cmp r7,0xd39a
0da4bc  jmpr cc_SGE,0x0da4c4
0da4be  jmpr cc_UC,0x0da4c0
0da4c0  LAB_0da4c0: mov r4,r7
0da4c2  jmpr cc_UC,0x0da4c8
0da4c4  LAB_0da4c4: mov r4,0xd39a
0da4c8  LAB_0da4c8: mov 0xd40c,r4
0da4cc  mov r5,0xcb52
0da4d0  cmp r5,0xd3d6
0da4d4  jmpr cc_SLE,0x0da4de
0da4d6  jmpr cc_UC,0x0da4d8
0da4d8  LAB_0da4d8: mov r7,0xcb52
0da4dc  jmpr cc_UC,0x0da4e2
0da4de  LAB_0da4de: mov r7,0xd3d6
0da4e2  LAB_0da4e2: cmp r7,0xd36e
0da4e6  jmpr cc_SLE,0x0da4ec
0da4e8  jmpr cc_UC,0x0da4ea
0da4ea  LAB_0da4ea: jmpr cc_UC,0x0da4f0
0da4ec  LAB_0da4ec: mov r7,0xd36e
0da4f0  LAB_0da4f0: cmp r7,0xd38c
0da4f4  jmpr cc_SLE,0x0da4fa
0da4f6  jmpr cc_UC,0x0da4f8
0da4f8  LAB_0da4f8: jmpr cc_UC,0x0da4fe
0da4fa  LAB_0da4fa: mov r7,0xd38c
0da4fe  LAB_0da4fe: cmp r7,0xc8bc
0da502  jmpr cc_SLE,0x0da508
0da504  jmpr cc_UC,0x0da506
0da506  LAB_0da506: jmpr cc_UC,0x0da50c
0da508  LAB_0da508: mov r7,0xc8bc
0da50c  LAB_0da50c: cmp r7,0xc8b8
0da510  jmpr cc_SLE,0x0da516
0da512  jmpr cc_UC,0x0da514
0da514  LAB_0da514: jmpr cc_UC,0x0da51a
0da516  LAB_0da516: mov r7,0xc8b8
0da51a  LAB_0da51a: cmp r7,0xd368
0da51e  jmpr cc_SLE,0x0da524
0da520  jmpr cc_UC,0x0da522
0da522  LAB_0da522: jmpr cc_UC,0x0da528
0da524  LAB_0da524: mov r7,0xd368
0da528  LAB_0da528: cmp r7,0xf716
0da52c  jmpr cc_SLE,0x0da532
0da52e  jmpr cc_UC,0x0da530
0da530  LAB_0da530: jmpr cc_UC,0x0da536
0da532  LAB_0da532: mov r7,0xf716
0da536  LAB_0da536: cmp r7,#0x7fff
0da53a  jmpr cc_SGE,0x0da542
0da53c  jmpr cc_UC,0x0da53e
0da53e  LAB_0da53e: mov r4,r7
0da540  jmpr cc_UC,0x0da546
0da542  LAB_0da542: mov r4,#0x7fff
0da546  LAB_0da546: mov 0xd3fc,r4
0da54a  mov r12,0xd3d2
0da54e  mov r13,r4
0da550  calls 0x0984b2
0da554  mov 0xd40a,r4
0da558  mov r12,0xcb0e
0da55c  mov r13,0xd3d2
0da560  mov r14,0xcb18
0da564  calls 0x098924
0da568  mov r7,r4
0da56a  cmp r7,0xd3d2
0da56e  jmpr cc_SGE,0x0da578
0da570  jmpr cc_UC,0x0da572
0da572  LAB_0da572: mov r7,0xd3d2
0da576  jmpr cc_UC,0x0da578
0da578  LAB_0da578: cmp r7,0xd39a
0da57c  jmpr cc_SLE,0x0da586
0da57e  jmpr cc_UC,0x0da580
0da580  LAB_0da580: mov r7,0xd39a
0da584  jmpr cc_UC,0x0da586
0da586  LAB_0da586: mov r12,0xd3d2
0da58a  mov r13,0xd356
0da58e  calls 0x0984b2
0da592  mov r8,r4
0da594  cmp r8,0xd40c
0da598  jmpr cc_SGE,0x0da59e
0da59a  jmpr cc_UC,0x0da59c
0da59c  LAB_0da59c: jmpr cc_UC,0x0da5a2
0da59e  LAB_0da59e: mov r8,0xd40c
0da5a2  LAB_0da5a2: mov r4,0xd40a
0da5a6  cmp r4,#0x0
0da5a8  jmpr cc_SLE,0x0da5b2
0da5aa  jmpr cc_UC,0x0da5ac
0da5ac  LAB_0da5ac: mov r9,0xd40a
0da5b0  jmpr cc_UC,0x0da5b4
0da5b2  LAB_0da5b2: mov r9,#0x0
0da5b4  LAB_0da5b4: cmp r9,r7
0da5b6  jmpr cc_SGE,0x0da5bc
0da5b8  jmpr cc_UC,0x0da5ba
0da5ba  LAB_0da5ba: jmpr cc_UC,0x0da5be
0da5bc  LAB_0da5bc: mov r9,r7
0da5be  LAB_0da5be: cmp r9,0xd40c
0da5c2  jmpr cc_SGE,0x0da5c8
0da5c4  jmpr cc_UC,0x0da5c6
0da5c6  LAB_0da5c6: jmpr cc_UC,0x0da5cc
0da5c8  LAB_0da5c8: mov r9,0xd40c
0da5cc  LAB_0da5cc: cmp r9,r8
0da5ce  jmpr cc_SLE,0x0da5d6
0da5d0  jmpr cc_UC,0x0da5d2
0da5d2  LAB_0da5d2: mov r4,r9
0da5d4  jmpr cc_UC,0x0da5d8
0da5d6  LAB_0da5d6: mov r4,r8
0da5d8  LAB_0da5d8: mov 0xd3f4,r4
0da5dc  mov r12,r4
0da5de  mov r13,0xd376
0da5e2  calls 0x0984b2
0da5e6  mov 0xd40e,r4
0da5ea  mov r5,0xd3f4
0da5ee  cmp r5,#0x0
0da5f0  jmpr cc_EQ,0x0da606
0da5f2  mov r12,0xd3d2
0da5f6  mov r13,0xd3be
0da5fa  mov r14,r5
0da5fc  calls 0x0988b6
0da600  mov 0xd3ea,r4
0da604  jmpr cc_UC,0x0da60a
0da606  LAB_0da606: mov 0xd3ea,0xff1c
0da60a  LAB_0da60a: jnb 0xfd3c.0xe,0x0da628
0da60e  mov r4,0x20a0
0da612  mov 0xd404,r4
0da616  mov r5,0x20a2
0da61a  mov 0xd406,r5
0da61e  mov r7,0x209c
0da622  mov r8,0x209e
0da626  jmpr cc_UC,0x0da640
0da628  LAB_0da628: mov r4,0x2094
0da62c  mov 0xd404,r4
0da630  mov r5,0x2096
0da634  mov 0xd406,r5
0da638  mov r7,0x2098
0da63c  mov r8,0x209a
0da640  LAB_0da640: mov r12,0xd410
0da644  mov r13,0xd3ea
0da648  calls 0x09904a
0da64c  mov r9,r4
0da64e  cmp r9,0xd404
0da652  jmpr cc_SLT,0x0da65a
0da654  cmp r9,0xd406
0da658  jmpr cc_SLE,0x0da65e
0da65a  LAB_0da65a: bset 0xfd84.0x0
0da65c  jmpr cc_UC,0x0da67c
0da65e  LAB_0da65e: mov r12,0xd404
0da662  mov r13,r7
0da664  calls 0x0984b2
0da668  cmp r9,r4
0da66a  jmpr cc_SLE,0x0da67c
0da66c  mov r12,0xd406
0da670  mov r13,r8
0da672  calls 0x09904a
0da676  cmp r9,r4
0da678  jmpr cc_SGE,0x0da67c
0da67a  bclr 0xfd84.0x0
0da67c  LAB_0da67c: movb RL4,0x22c5
0da680  cmpb RL4,#0x0
0da682  jmpr cc_NE,0x0da6a0
0da684  movb RL5,0x22c4
0da688  cmpb RL5,#0x0
0da68a  jmpr cc_NE,0x0da694
0da68c  jnb 0xfd82.0x7,0x0da6a0
0da690  jnb 0xfd84.0x0,0x0da6a0
0da694  LAB_0da694: bset 0xfd82.0xd
0da696  mov r4,0xd410
0da69a  mov 0xd3e4,r4
0da69e  jmpr cc_UC,0x0da6b4
0da6a0  LAB_0da6a0: bclr 0xfd82.0xd
0da6a2  mov r4,0xd3ea
0da6a6  mov 0xd3e4,r4
0da6aa  jmpr cc_UC,0x0da6b4
0da6ac  LAB_0da6ac: mov r4,0x20e6
0da6b0  mov 0xd3e4,r4
0da6b4  LAB_0da6b4: jnb 0xfdf4.0x3,0x0da6e8
0da6b8  jb 0xfd1c.0xc,0x0da6d2
0da6bc  mov r12,#0x7b7e
0da6c0  movbz r13,0xe2c0
0da6c4  movbz r14,0xe30e
0da6c8  calls 0x097e3e
0da6cc  mov 0xd3f2,r4
0da6d0  jmpr cc_UC,0x0da716
0da6d2  LAB_0da6d2: mov r12,#0x7b8a
0da6d6  movbz r13,0xe2c0
0da6da  movbz r14,0xe30e
0da6de  calls 0x097e3e
0da6e2  mov 0xd3f2,r4
0da6e6  jmpr cc_UC,0x0da716
0da6e8  LAB_0da6e8: jb 0xfd1c.0xc,0x0da702
0da6ec  mov r12,#0x7b66
0da6f0  movbz r13,0xe2c0
0da6f4  movbz r14,0xe30e
0da6f8  calls 0x097e3e
0da6fc  mov 0xd3f2,r4
0da700  jmpr cc_UC,0x0da716
0da702  LAB_0da702: mov r12,#0x7b72
0da706  movbz r13,0xe2c0
0da70a  movbz r14,0xe30e
0da70e  calls 0x097e3e
0da712  mov 0xd3f2,r4
0da716  LAB_0da716: mov r12,0xd3c0
0da71a  mov r13,0xcb10
0da71e  calls 0x098ba0
0da722  mov 0xd3e8,r4
0da726  mov r5,0xd3e4
0da72a  cmp r5,0xd3e8
0da72e  jmpr cc_SGE,0x0da734
0da730  bset 0xfd82.0xf
0da732  jmpr cc_UC,0x0da748
0da734  LAB_0da734: mov r12,0xd3e8
0da738  mov r13,0x20ce
0da73c  calls 0x0984b2
0da740  cmp r4,0xd3e4
0da744  jmpr cc_SGE,0x0da748
0da746  bclr 0xfd82.0xf
0da748  LAB_0da748: movb RL4,0x22cf
0da74c  cmpb RL4,#0x0
0da74e  jmpr cc_NE,0x0da7da
0da750  mov r4,0xd3f4
0da754  cmp r4,0xd33e
0da758  jmpr cc_SGE,0x0da762
0da75a  jmpr cc_UC,0x0da75c
0da75c  LAB_0da75c: mov r7,0xd3f4
0da760  jmpr cc_UC,0x0da766
0da762  LAB_0da762: mov r7,0xd33e
0da766  LAB_0da766: mov r4,0xd464
0da76a  cmp r7,r4
0da76c  jmpr cc_SGE,0x0da774
0da76e  jmpr cc_UC,0x0da770
0da770  LAB_0da770: mov r4,r7
0da772  jmpr cc_UC,0x0da778
0da774  LAB_0da774: mov r4,0xd464
0da778  LAB_0da778: mov 0xd412,r4
0da77c  cmp r4,0xe4de
0da780  jmpr cc_SLE,0x0da78a
0da782  jmpr cc_UC,0x0da784
0da784  LAB_0da784: mov r7,0xd412
0da788  jmpr cc_UC,0x0da78e
0da78a  LAB_0da78a: mov r7,0xe4de
0da78e  LAB_0da78e: cmp r7,0xd3b4
0da792  jmpr cc_SLE,0x0da798
0da794  jmpr cc_UC,0x0da796
0da796  LAB_0da796: jmpr cc_UC,0x0da79c
0da798  LAB_0da798: mov r7,0xd3b4
0da79c  LAB_0da79c: mov r6,0xd462
0da7a0  cmp r7,r6
0da7a2  jmpr cc_SLE,0x0da7a8
0da7a4  jmpr cc_UC,0x0da7a6
0da7a6  LAB_0da7a6: jmpr cc_UC,0x0da7aa
0da7a8  LAB_0da7a8: mov r7,r6
0da7aa  LAB_0da7aa: cmp r7,0xd41a
0da7ae  jmpr cc_SGE,0x0da7b4
0da7b0  jmpr cc_UC,0x0da7b2
0da7b2  LAB_0da7b2: jmpr cc_UC,0x0da7b8
0da7b4  LAB_0da7b4: mov r7,0xd41a
0da7b8  LAB_0da7b8: cmp r7,0xd3fa
0da7bc  jmpr cc_SGE,0x0da7c4
0da7be  jmpr cc_UC,0x0da7c0
0da7c0  LAB_0da7c0: mov r4,r7
0da7c2  jmpr cc_UC,0x0da7c8
0da7c4  LAB_0da7c4: mov r4,0xd3fa
0da7c8  LAB_0da7c8: mov 0xd3f6,r4
0da7cc  mov r12,r4
0da7ce  mov r13,0xcb26
0da7d2  calls 0x0984b2
0da7d6  mov r7,r4
0da7d8  jmpr cc_UC,0x0da7de
0da7da  LAB_0da7da: mov r7,0x20e6
0da7de  LAB_0da7de: mov r12,r7
0da7e0  ashr r12,#0x1
0da7e2  mov r13,0xd3d0
0da7e6  calls 0x0986d2
0da7ea  mov 0xd3ec,r4
0da7ee  cmp r4,0xd3f2
0da7f2  jmpr cc_SLE,0x0da7fc
0da7f4  jmpr cc_UC,0x0da7f6
0da7f6  LAB_0da7f6: mov r4,0xd3ec
0da7fa  jmpr cc_UC,0x0da800
0da7fc  LAB_0da7fc: mov r4,0xd3f2
0da800  LAB_0da800: mov 0xd3e6,r4
0da804  mov r12,r4
0da806  calls 0x098e8e
0da80a  mov 0xd3f0,r4
0da80e  mov r12,#0x7b5a
0da812  movbz r13,0xe2c0
0da816  mov r14,r4
0da818  calls 0x097b7c
0da81c  mov 0xd3e2,r4
0da820  LAB_0da820: mov r6,[r0+]
0da822  mov r7,[r0+]
0da824  mov r8,[r0+]
0da826  mov r9,[r0+]
0da828  rets
*/
