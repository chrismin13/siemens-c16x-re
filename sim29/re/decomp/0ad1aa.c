// FUN_0ad1aa @ 0ad1aa  (306 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0ad1aa(void)

{
  ushort uVar1;
  undefined1 uVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  ushort uVar9;
  ushort uVar10;
  
  uVar2 = DAT_00e2c0;
  bVar7 = FUN_09836c(0x600c,uVar2);
  bVar8 = FUN_09853e(bVar7,DAT_001d74);
  bVar5 = DAT_00e2d7;
  bVar6 = DAT_00e2d7;
  if (bVar8 == bVar6 || bVar8 < bVar5) {
    uVar1 = DAT_00fd32;
    DAT_00fd32 = uVar1 | 0x800;
  }
  else {
    bVar5 = DAT_00e2d7;
    bVar6 = DAT_00e2d7;
    if (bVar7 != bVar6 && bVar5 <= bVar7) {
      uVar1 = DAT_00fd32;
      DAT_00fd32 = uVar1 & 0xf7ff;
    }
  }
  uVar2 = DAT_00e2c0;
  uVar9 = FUN_098332(0x6014,uVar2);
  uVar1 = DAT_00e4a8;
  uVar10 = DAT_00e4a8;
  if (uVar9 == uVar10 || uVar9 < uVar1) {
    uVar1 = DAT_00fd32;
    if (((uVar1 & 0x400) != 0) && (cVar3 = DAT_00e11d, cVar3 != '\0')) {
      DAT_00e11d = cVar3 + -1;
    }
  }
  else if (DAT_001e57 == '\0') {
    DAT_00e11d = 1;
  }
  else {
    DAT_00e11d = DAT_001e57;
  }
  uVar1 = DAT_00fd2c;
  if ((((uVar1 & 0x2000) == 0) && (uVar1 = DAT_00fd32, (uVar1 & 0x800) != 0)) ||
     ((uVar1 = DAT_00fd82, (uVar1 & 0x10) != 0 && (cVar3 = DAT_00e11d, cVar3 == '\0')))) {
    uVar1 = DAT_00fd32;
    DAT_00fd32 = uVar1 | 0x10;
  }
  else {
    uVar1 = DAT_00fd32;
    DAT_00fd32 = uVar1 & 0xffef;
  }
  uVar2 = DAT_00e013;
  uVar4 = DAT_00e2c0;
  uVar10 = FUN_097e3e(0x601c,uVar2,uVar4);
  uVar1 = DAT_00d046;
  if (uVar10 < uVar1) {
    uVar1 = DAT_00fd32;
    DAT_00fd32 = uVar1 | 0x20;
  }
  else {
    uVar9 = FUN_09909e(uVar10,_DAT_001b70);
    uVar1 = DAT_00d046;
    uVar10 = DAT_00d046;
    if (uVar9 != uVar10 && uVar1 <= uVar9) {
      uVar1 = DAT_00fd32;
      DAT_00fd32 = uVar1 & 0xffdf;
    }
  }
  uVar1 = DAT_00fd2c;
  if ((((((uVar1 & 0x2000) == 0) && (bVar5 = DAT_00e2c0, DAT_001cfe <= bVar5)) &&
       (bVar5 = DAT_00e30e, DAT_001f54 <= bVar5)) &&
      ((uVar1 = DAT_00fd8c, (uVar1 & 0x10) != 0 || (bVar5 = DAT_00e39e, DAT_0021f0 <= bVar5)))) &&
     (((uVar1 = DAT_00fd32, (uVar1 & 0x10) != 0 && (uVar1 = DAT_00fd60, (uVar1 & 0x200) == 0)) ||
      (uVar1 = DAT_00fd32, (uVar1 & 0x20) != 0)))) {
    uVar1 = DAT_00fd32;
    if ((uVar1 & 0x400) != 0) {
      cVar3 = DAT_00e11e;
      if (cVar3 == '\0') {
        uVar1 = DAT_00fd30;
        DAT_00fd30 = uVar1 | 0x4000;
      }
      else {
        DAT_00e11e = cVar3 + -1;
      }
    }
  }
  else {
    uVar1 = DAT_00fd30;
    DAT_00fd30 = uVar1 & 0xbfff;
    DAT_00e11e = DAT_001e48;
  }
  uVar1 = DAT_00fd2c;
  if ((((uVar1 & 0x2000) == 0) || (uVar1 = DAT_00fd5a, (uVar1 & 8) != 0)) ||
     ((uVar1 = DAT_00fd78, (uVar1 & 0x800) != 0 ||
      ((bVar5 = DAT_00e2c0, DAT_001ce9 <= bVar5 || (cVar3 = DAT_00e2c1, DAT_001ccd <= cVar3)))))) {
    uVar1 = DAT_00fd32;
    DAT_00fd32 = uVar1 & 0xfffe;
  }
  else {
    uVar1 = DAT_00fd32;
    DAT_00fd32 = uVar1 | 1;
  }
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0xfbff;
  return;
}


/* ---- disassembly ----
0ad1aa  mov [-r0],r9
0ad1ac  mov [-r0],r6
0ad1ae  mov r12,#0x600c
0ad1b2  movbz r13,0xe2c0
0ad1b6  calls 0x09836c
0ad1ba  movb RL6,RL4
0ad1bc  movbz r12,RL6
0ad1be  movbz r13,0x1d74
0ad1c2  calls 0x09853e
0ad1c6  cmpb RL4,0xe2d7
0ad1ca  jmpr cc_UGT,0x0ad1d0
0ad1cc  bset 0xfd32.0xb
0ad1ce  jmpr cc_UC,0x0ad1d8
0ad1d0  LAB_0ad1d0: cmpb RL6,0xe2d7
0ad1d4  jmpr cc_ULE,0x0ad1d8
0ad1d6  bclr 0xfd32.0xb
0ad1d8  LAB_0ad1d8: mov r12,#0x6014
0ad1dc  movbz r13,0xe2c0
0ad1e0  calls 0x098332
0ad1e4  cmp r4,0xe4a8
0ad1e8  jmpr cc_UGT,0x0ad1fe
0ad1ea  jnb 0xfd32.0xa,0x0ad212
0ad1ee  movb RL4,0xe11d
0ad1f2  cmpb RL4,#0x0
0ad1f4  jmpr cc_EQ,0x0ad212
0ad1f6  subb RL4,#0x1
0ad1f8  movb 0xe11d,RL4
0ad1fc  jmpr cc_UC,0x0ad212
0ad1fe  LAB_0ad1fe: movb RL4,0x1e57
0ad202  cmpb RL4,#0x0
0ad204  jmpr cc_ULE,0x0ad20c
0ad206  movb 0xe11d,RL4
0ad20a  jmpr cc_UC,0x0ad212
0ad20c  LAB_0ad20c: movb RL4,#0x1
0ad20e  movb 0xe11d,RL4
0ad212  LAB_0ad212: jb 0xfd2c.0xd,0x0ad21a
0ad216  jb 0xfd32.0xb,0x0ad226
0ad21a  LAB_0ad21a: jnb 0xfd82.0x4,0x0ad22a
0ad21e  movb RL4,0xe11d
0ad222  cmpb RL4,#0x0
0ad224  jmpr cc_NE,0x0ad22a
0ad226  LAB_0ad226: bset 0xfd32.0x4
0ad228  jmpr cc_UC,0x0ad22c
0ad22a  LAB_0ad22a: bclr 0xfd32.0x4
0ad22c  LAB_0ad22c: mov r12,#0x601c
0ad230  movbz r13,0xe013
0ad234  movbz r14,0xe2c0
0ad238  calls 0x097e3e
0ad23c  mov r9,r4
0ad23e  cmp r9,0xd046
0ad242  jmpr cc_NC,0x0ad248
0ad244  bset 0xfd32.0x5
0ad246  jmpr cc_UC,0x0ad25a
0ad248  LAB_0ad248: mov r12,r9
0ad24a  mov r13,0x1b70
0ad24e  calls 0x09909e
0ad252  cmp r4,0xd046
0ad256  jmpr cc_ULE,0x0ad25a
0ad258  bclr 0xfd32.0x5
0ad25a  LAB_0ad25a: jb 0xfd2c.0xd,0x0ad2a4
0ad25e  movb RL4,0xe2c0
0ad262  cmpb RL4,0x1cfe
0ad266  jmpr cc_C,0x0ad2a4
0ad268  movb RL5,0xe30e
0ad26c  cmpb RL5,0x1f54
0ad270  jmpr cc_C,0x0ad2a4
0ad272  jb 0xfd8c.0x4,0x0ad280
0ad276  movb RL3,0xe39e
0ad27a  cmpb RL3,0x21f0
0ad27e  jmpr cc_C,0x0ad2a4
0ad280  LAB_0ad280: jnb 0xfd32.0x4,0x0ad288
0ad284  jnb 0xfd60.0x9,0x0ad28c
0ad288  LAB_0ad288: jnb 0xfd32.0x5,0x0ad2a4
0ad28c  LAB_0ad28c: jnb 0xfd32.0xa,0x0ad2ae
0ad290  movb RL4,0xe11e
0ad294  cmpb RL4,#0x0
0ad296  jmpr cc_EQ,0x0ad2a0
0ad298  subb RL4,#0x1
0ad29a  movb 0xe11e,RL4
0ad29e  jmpr cc_UC,0x0ad2ae
0ad2a0  LAB_0ad2a0: bset 0xfd30.0xe
0ad2a2  jmpr cc_UC,0x0ad2ae
0ad2a4  LAB_0ad2a4: bclr 0xfd30.0xe
0ad2a6  movb RL4,0x1e48
0ad2aa  movb 0xe11e,RL4
0ad2ae  LAB_0ad2ae: jnb 0xfd2c.0xd,0x0ad2d2
0ad2b2  jb 0xfd5a.0x3,0x0ad2d2
0ad2b6  jb 0xfd78.0xb,0x0ad2d2
0ad2ba  movb RL4,0xe2c0
0ad2be  cmpb RL4,0x1ce9
0ad2c2  jmpr cc_NC,0x0ad2d2
0ad2c4  movb RL5,0xe2c1
0ad2c8  cmpb RL5,0x1ccd
0ad2cc  jmpr cc_SGE,0x0ad2d2
0ad2ce  bset 0xfd32.0x0
0ad2d0  jmpr cc_UC,0x0ad2d4
0ad2d2  LAB_0ad2d2: bclr 0xfd32.0x0
0ad2d4  LAB_0ad2d4: bclr 0xfd32.0xa
0ad2d6  mov r6,[r0+]
0ad2d8  mov r9,[r0+]
0ad2da  rets
*/
