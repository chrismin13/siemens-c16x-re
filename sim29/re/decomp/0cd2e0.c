// FUN_0cd2e0 @ 0cd2e0  (500 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0cd2e0(void)

{
  undefined1 uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  byte bVar7;
  char cVar8;
  byte bVar9;
  byte bVar10;
  ushort uVar11;
  undefined2 uVar12;
  
  bVar10 = DAT_00e39e;
  bVar7 = DAT_00e2ca;
  bVar9 = DAT_00e2ca;
  if ((bVar10 == bVar9 || bVar10 < bVar7) || (uVar11 = DAT_00fd1c, (uVar11 & 0x2000) != 0)) {
    bVar7 = DAT_00e39e;
    if ((bVar7 < DAT_001d1c) || (uVar11 = DAT_00fd1c, (uVar11 & 0x2000) != 0)) {
      uVar11 = DAT_00fd5a;
      DAT_00fd5a = uVar11 & 0xefff;
    }
  }
  else {
    uVar11 = DAT_00fd5a;
    DAT_00fd5a = uVar11 | 0x1000;
  }
  bVar7 = DAT_00e2c0;
  if (bVar7 < 0x5e) {
    uVar11 = DAT_00fd5a;
    if ((uVar11 & 0x1000) == 0) {
      uVar11 = DAT_00fd18;
      if ((uVar11 & 0x10) == 0) {
        uVar12 = DAT_00d1c2;
        DAT_00d1ac = uVar12;
      }
      else {
        uVar12 = DAT_00d1c4;
        DAT_00d1ac = uVar12;
      }
    }
    else {
      uVar11 = DAT_00fd18;
      if ((uVar11 & 0x10) == 0) {
        uVar12 = DAT_00d1c6;
        DAT_00d1ac = uVar12;
      }
      else {
        uVar12 = DAT_00d1c8;
        DAT_00d1ac = uVar12;
      }
    }
    uVar11 = DAT_00fd0e;
    if ((uVar11 & 1) != 0) {
      sVar6 = DAT_00d1ce;
      sVar2 = DAT_00d1ac;
      DAT_00d1ac = sVar2 + sVar6;
    }
    sVar2 = DAT_00d1ba;
    if ((sVar2 == 0) && (sVar2 = DAT_00e48e, sVar2 != 0)) {
      DAT_00e2c7 = 0;
      uVar11 = DAT_00fd5a;
      if ((uVar11 & 0x1000) == 0) {
        uVar12 = DAT_00d1ca;
        DAT_00d1c0 = uVar12;
      }
      else {
        uVar12 = DAT_00d1cc;
        DAT_00d1c0 = uVar12;
      }
    }
    else {
      sVar2 = DAT_00d1ba;
      if (sVar2 == 0) {
        bVar7 = DAT_00e2c7;
        if (bVar7 < DAT_001eb0) {
          bVar7 = DAT_00e2c8;
          if (bVar7 < 9) {
            cVar8 = DAT_00e2c8;
            DAT_00e2c8 = cVar8 + '\x01';
          }
          else {
            DAT_00e2c8 = 0;
            cVar8 = DAT_00e2c7;
            DAT_00e2c7 = cVar8 + '\x01';
          }
        }
        else {
          DAT_00d1c0 = 0;
        }
      }
    }
    sVar2 = DAT_00d1c0;
    DAT_00d1b8 = sVar2;
    uVar12 = DAT_00e48e;
    DAT_00d1ba = uVar12;
    uVar11 = sVar2 * 4;
    uVar3 = DAT_00d1be;
    uVar5 = DAT_00d1be;
    uVar1 = DAT_001d1b;
    if (uVar11 == uVar5 || uVar11 < uVar3) {
      uVar1 = DAT_001d1a;
    }
    uVar12 = DAT_00d1be;
    uVar11 = FUN_098a88(uVar11,uVar12,uVar1);
    DAT_00d1be = uVar11;
    DAT_00d1b8 = uVar11 >> 2;
    uVar11 = DAT_00fd1a;
    if (((uVar11 & 8) != 0) && (uVar11 = DAT_00fd5a, (uVar11 & 0x1000) == 0)) {
      uVar11 = DAT_00d1d0;
      uVar3 = DAT_00e410;
      if (uVar11 < uVar3) {
        uVar11 = DAT_00e410;
      }
      uVar12 = DAT_00d1ac;
      uVar12 = FUN_09854e(uVar12,uVar11);
      DAT_00d1ac = uVar12;
    }
    uVar5 = DAT_00d1b8;
    uVar11 = DAT_00d1ac;
    uVar3 = DAT_00d1ac;
    if (uVar5 != uVar3 && uVar11 <= uVar5) {
      DAT_00d1ac = uVar5;
    }
    uVar11 = DAT_00fd80;
    if ((uVar11 & 0x4000) != 0) {
      uVar1 = DAT_00e2d7;
      uVar12 = FUN_09808a(0x7618,uVar1);
      DAT_00f6d4 = uVar12;
    }
    uVar12 = DAT_00d1ac;
    uVar4 = DAT_00f6d4;
    uVar12 = FUN_098a34(uVar12,uVar4);
    DAT_00d1ac = uVar12;
    uVar11 = DAT_00fdfe;
    if ((((uVar11 & 0x80) != 0) && (uVar11 = DAT_00fdfe, (uVar11 & 0x100) != 0)) &&
       (uVar11 = DAT_00fd1e, (uVar11 & 0x40) == 0)) {
      uVar12 = FUN_098a34(uVar12,_DAT_001d16);
      DAT_00d1ac = uVar12;
    }
    uVar11 = DAT_00caae;
    if ((uVar11 & 0x80) != 0) {
      uVar4 = DAT_00d1ac;
      uVar12 = DAT_00caac;
      uVar12 = FUN_098a34(uVar4,uVar12);
      DAT_00d1ac = uVar12;
    }
    uVar12 = DAT_00d1ac;
    uVar4 = DAT_00e7e0;
    uVar11 = FUN_0989c6(uVar12,uVar4);
    DAT_00d1ac = uVar11;
    if (0x5dc < uVar11) {
      DAT_00d1ac = 0x5dc;
    }
    sVar2 = DAT_00d1ac;
    uVar11 = sVar2 * 4;
    uVar3 = DAT_00d1bc;
    uVar5 = DAT_00d1bc;
    uVar1 = DAT_001d19;
    if (uVar11 == uVar5 || uVar11 < uVar3) {
      uVar1 = DAT_001d18;
    }
    uVar12 = DAT_00d1bc;
    uVar11 = FUN_098a88(uVar11,uVar12,uVar1);
    DAT_00d1bc = uVar11;
    DAT_00d1ac = uVar11 >> 2;
  }
  uVar12 = DAT_00d198;
  sVar2 = DAT_00d1ac;
  uVar12 = FUN_098770(uVar12,sVar2 << 3);
  DAT_00d1ae = uVar12;
  return;
}


/* ---- disassembly ----
0cd2e0  mov [-r0],r9
0cd2e2  mov [-r0],r8
0cd2e4  mov [-r0],r7
0cd2e6  movb RL4,0xe39e
0cd2ea  cmpb RL4,0xe2ca
0cd2ee  jmpr cc_ULE,0x0cd2f8
0cd2f0  jb 0xfd1c.0xd,0x0cd2f8
0cd2f4  bset 0xfd5a.0xc
0cd2f6  jmpr cc_UC,0x0cd308
0cd2f8  LAB_0cd2f8: movb RL4,0xe39e
0cd2fc  cmpb RL4,0x1d1c
0cd300  jmpr cc_C,0x0cd306
0cd302  jnb 0xfd1c.0xd,0x0cd308
0cd306  LAB_0cd306: bclr 0xfd5a.0xc
0cd308  LAB_0cd308: movb RL4,0xe2c0
0cd30c  cmpb RL4,#0x5e
0cd310  jmpa cc_NC,0x0cd4ba
0cd314  jnb 0xfd5a.0xc,0x0cd330
0cd318  jnb 0xfd18.0x4,0x0cd326
0cd31c  mov r4,0xd1c8
0cd320  mov 0xd1ac,r4
0cd324  jmpr cc_UC,0x0cd346
0cd326  LAB_0cd326: mov r4,0xd1c6
0cd32a  mov 0xd1ac,r4
0cd32e  jmpr cc_UC,0x0cd346
0cd330  LAB_0cd330: jnb 0xfd18.0x4,0x0cd33e
0cd334  mov r4,0xd1c4
0cd338  mov 0xd1ac,r4
0cd33c  jmpr cc_UC,0x0cd346
0cd33e  LAB_0cd33e: mov r4,0xd1c2
0cd342  mov 0xd1ac,r4
0cd346  LAB_0cd346: jnb 0xfd0e.0x0,0x0cd352
0cd34a  mov r4,0xd1ce
0cd34e  add 0xd1ac,r4
0cd352  LAB_0cd352: mov r4,0xd1ba
0cd356  cmp r4,#0x0
0cd358  jmpr cc_NE,0x0cd37e
0cd35a  mov r5,0xe48e
0cd35e  cmp r5,#0x0
0cd360  jmpr cc_EQ,0x0cd37e
0cd362  movb 0xe2c7,0xff1c
0cd366  jnb 0xfd5a.0xc,0x0cd374
0cd36a  mov r2,0xd1cc
0cd36e  mov 0xd1c0,r2
0cd372  jmpr cc_UC,0x0cd3ae
0cd374  LAB_0cd374: mov r4,0xd1ca
0cd378  mov 0xd1c0,r4
0cd37c  jmpr cc_UC,0x0cd3ae
0cd37e  LAB_0cd37e: mov r4,0xd1ba
0cd382  cmp r4,#0x0
0cd384  jmpr cc_NE,0x0cd3ae
0cd386  movb RL4,0xe2c7
0cd38a  cmpb RL4,0x1eb0
0cd38e  jmpr cc_C,0x0cd396
0cd390  mov 0xd1c0,0xff1c
0cd394  jmpr cc_UC,0x0cd3ae
0cd396  LAB_0cd396: movb RL4,0xe2c8
0cd39a  cmpb RL4,#0x9
0cd39e  jmpr cc_C,0x0cd3aa
0cd3a0  movb 0xe2c8,0xff1c
0cd3a4  subb 0xe2c7,0xff1e
0cd3a8  jmpr cc_UC,0x0cd3ae
0cd3aa  LAB_0cd3aa: subb 0xe2c8,0xff1e
0cd3ae  LAB_0cd3ae: mov r4,0xd1c0
0cd3b2  mov 0xd1b8,r4
0cd3b6  mov r5,0xe48e
0cd3ba  mov 0xd1ba,r5
0cd3be  mov r8,r4
0cd3c0  shl r8,#0x2
0cd3c2  cmp r8,0xd1be
0cd3c6  jmpr cc_ULE,0x0cd3ce
0cd3c8  movbz r9,0x1d1b
0cd3cc  jmpr cc_UC,0x0cd3d2
0cd3ce  LAB_0cd3ce: movbz r9,0x1d1a
0cd3d2  LAB_0cd3d2: mov r12,r8
0cd3d4  mov r13,0xd1be
0cd3d8  mov r14,r9
0cd3da  calls 0x098a88
0cd3de  mov 0xd1be,r4
0cd3e2  shr r4,#0x2
0cd3e4  mov 0xd1b8,r4
0cd3e8  jnb 0xfd1a.0x3,0x0cd40c
0cd3ec  jb 0xfd5a.0xc,0x0cd40c
0cd3f0  mov r7,0xd1d0
0cd3f4  cmp r7,0xe410
0cd3f8  jmpr cc_NC,0x0cd3fe
0cd3fa  mov r7,0xe410
0cd3fe  LAB_0cd3fe: mov r12,0xd1ac
0cd402  mov r13,r7
0cd404  calls 0x09854e
0cd408  mov 0xd1ac,r4
0cd40c  LAB_0cd40c: mov r4,0xd1b8
0cd410  cmp r4,0xd1ac
0cd414  jmpr cc_ULE,0x0cd41a
0cd416  mov 0xd1ac,r4
0cd41a  LAB_0cd41a: jnb 0xfd80.0xe,0x0cd42e
0cd41e  mov r12,#0x7618
0cd422  movbz r13,0xe2d7
0cd426  calls 0x09808a
0cd42a  mov 0xf6d4,r4
0cd42e  LAB_0cd42e: mov r12,0xd1ac
0cd432  mov r13,0xf6d4
0cd436  calls 0x098a34
0cd43a  mov 0xd1ac,r4
0cd43e  jnb 0xfdfe.0x7,0x0cd458
0cd442  jnb 0xfdfe.0x8,0x0cd458
0cd446  jb 0xfd1e.0x6,0x0cd458
0cd44a  mov r12,r4
0cd44c  mov r13,0x1d16
0cd450  calls 0x098a34
0cd454  mov 0xd1ac,r4
0cd458  LAB_0cd458: mov r4,0xcaae
0cd45c  jnb r4.0x7,0x0cd470
0cd460  mov r12,0xd1ac
0cd464  mov r13,0xcaac
0cd468  calls 0x098a34
0cd46c  mov 0xd1ac,r4
0cd470  LAB_0cd470: mov r12,0xd1ac
0cd474  mov r13,0xe7e0
0cd478  calls 0x0989c6
0cd47c  mov 0xd1ac,r4
0cd480  cmp r4,#0x5dc
0cd484  jmpr cc_ULE,0x0cd48e
0cd486  mov r5,#0x5dc
0cd48a  mov 0xd1ac,r5
0cd48e  LAB_0cd48e: mov r8,0xd1ac
0cd492  shl r8,#0x2
0cd494  cmp r8,0xd1bc
0cd498  jmpr cc_ULE,0x0cd4a0
0cd49a  movbz r9,0x1d19
0cd49e  jmpr cc_UC,0x0cd4a4
0cd4a0  LAB_0cd4a0: movbz r9,0x1d18
0cd4a4  LAB_0cd4a4: mov r12,r8
0cd4a6  mov r13,0xd1bc
0cd4aa  mov r14,r9
0cd4ac  calls 0x098a88
0cd4b0  mov 0xd1bc,r4
0cd4b4  shr r4,#0x2
0cd4b6  mov 0xd1ac,r4
0cd4ba  LAB_0cd4ba: mov r12,0xd198
0cd4be  mov r13,0xd1ac
0cd4c2  shl r13,#0x3
0cd4c4  calls 0x098770
0cd4c8  mov 0xd1ae,r4
0cd4cc  mov r7,[r0+]
0cd4ce  mov r8,[r0+]
0cd4d0  mov r9,[r0+]
0cd4d2  rets
*/
