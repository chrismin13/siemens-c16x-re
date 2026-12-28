// FUN_09cc72 @ 09cc72  (506 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09cc72(void)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  ushort uVar5;
  byte bVar6;
  undefined1 uVar7;
  byte bVar8;
  undefined2 uVar9;
  
  FUN_09d6a8();
  FUN_09d364();
  FUN_09d380();
  if (DAT_002225 != '\0') {
    bVar4 = DAT_00e01b;
    if (bVar4 < DAT_0017be) {
      uVar2 = DAT_00fd16;
      DAT_00fd16 = uVar2 | 2;
    }
    else {
      bVar6 = FUN_09853e(DAT_0017be,DAT_0017b9);
      bVar4 = DAT_00e01b;
      if (bVar6 < bVar4) {
        uVar2 = DAT_00fd16;
        DAT_00fd16 = uVar2 & 0xfffd;
      }
    }
    bVar4 = DAT_00e01b;
    if (DAT_0017ba < bVar4) {
      uVar2 = DAT_00fd16;
      DAT_00fd16 = uVar2 | 4;
    }
    else {
      bVar8 = FUN_099064(DAT_0017ba,DAT_0017b8);
      bVar4 = DAT_00e01b;
      bVar6 = DAT_00e01b;
      if (bVar8 != bVar6 && bVar4 <= bVar8) {
        uVar2 = DAT_00fd16;
        DAT_00fd16 = uVar2 & 0xfffb;
      }
    }
  }
  uVar2 = DAT_00fd16;
  if ((uVar2 & 8) == 0) {
    cVar3 = DAT_00e014;
    DAT_00e014 = cVar3 + '\x01';
    cVar3 = DAT_00e014;
    if (cVar3 != '\n') {
      bVar4 = DAT_00e014;
      if (10 < bVar4) {
        DAT_00e014 = 1;
      }
      goto LAB_09cdce;
    }
  }
  uVar2 = DAT_00fd18;
  if ((uVar2 & 0x20) == 0) {
LAB_09ccea:
    uVar2 = DAT_00fd16;
    if ((uVar2 & 0x2000) != 0) {
      uVar7 = DAT_00e02f;
      uVar9 = FUN_09808a(0x50d2,uVar7);
      DAT_00c8e6 = uVar9;
    }
  }
  else {
    FUN_09d400();
    uVar2 = PSW;
    if ((uVar2 & 0x40) == 0) goto LAB_09ccea;
  }
  uVar2 = DAT_00fd16;
  if (((uVar2 & 0x2000) == 0) && (sVar1 = DAT_00c8e6, sVar1 != 0)) {
    uVar9 = FUN_09909e(sVar1,1);
    DAT_00c8e6 = uVar9;
  }
  uVar2 = DAT_00fd30;
  if ((uVar2 & 0x20) == 0) {
    uVar2 = DAT_00fd30;
    if (((uVar2 & 0x100) == 0) && (uVar2 = DAT_00fd16, (uVar2 & 0x4000) != 0)) {
      DAT_00c8e4 = _DAT_00194c;
    }
  }
  else {
    sVar1 = DAT_00c8e4;
    if (sVar1 != 0) {
      uVar9 = FUN_09909e(sVar1,1);
      DAT_00c8e4 = uVar9;
    }
  }
  uVar5 = DAT_00fd30;
  uVar2 = DAT_00fd16;
  DAT_00fd16 = uVar2 & 0xbfff | ((uVar5 & 0x20) >> 5) << 0xe;
  uVar2 = DAT_00c8de;
  if (uVar2 < 2) {
    DAT_00e015 = 0;
    DAT_00c8de = 0;
  }
  else {
    uVar9 = FUN_09909e(uVar2,1);
    DAT_00c8de = uVar9;
  }
  sVar1 = DAT_00c8da;
  if (sVar1 != 0) {
    FUN_09d30e();
    uVar9 = DAT_00fd16;
    uVar5 = PSW;
    uVar2 = DAT_00fd16;
    DAT_00fd16 = uVar2 & 0xffdf | ((uVar5 & 0x40) >> 6) << 5;
    FUN_09d232();
    uVar5 = PSW;
    uVar2 = DAT_00fd16;
    DAT_00fd16 = uVar2 & 0xffbf | uVar5 & 0x40;
  }
  uVar2 = DAT_00c948;
  if ((uVar2 & 0x40) == 0) {
    DAT_00e01a = 0;
  }
  else {
    uVar2 = DAT_00fd16;
    if ((uVar2 & 0x8000) == 0) {
      DAT_00e01a = DAT_001e61;
    }
    else {
      cVar3 = DAT_00e01a;
      if (cVar3 != '\0') {
        uVar7 = FUN_099064(cVar3,1);
        DAT_00e01a = uVar7;
      }
    }
  }
  uVar9 = PSW;
  uVar2 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar9 = DAT_00fd16;
  uVar5 = PSW;
  uVar2 = DAT_00fd16;
  DAT_00fd16 = uVar2 & 0x7fff | ((uVar5 & 0x40) >> 6) << 0xf;
LAB_09cdce:
  uVar2 = DAT_00fd16;
  if ((uVar2 & 1) == 0) {
    FUN_09d3b6();
    uVar2 = PSW;
    if ((uVar2 & 0x40) == 0) {
      uVar2 = DAT_00fdfe;
      if ((uVar2 & 2) != 0) {
        DAT_00f7d4 = 0;
      }
    }
    else {
      uVar2 = DAT_00fd16;
      DAT_00fd16 = uVar2 | 1;
    }
  }
  else {
    bVar8 = FUN_099064(DAT_002134,DAT_002147);
    bVar4 = DAT_00e382;
    bVar6 = DAT_00e382;
    if ((bVar8 == bVar6 || bVar8 < bVar4) && (uVar2 = DAT_00fd30, (uVar2 & 0x100) == 0)) {
      cVar3 = DAT_00e018;
      if ((cVar3 == '\0') || (cVar3 = DAT_00e019, cVar3 == '\0')) {
        uVar2 = DAT_00fd16;
        DAT_00fd16 = uVar2 & 0xfffe;
        uVar2 = DAT_00fdfe;
        DAT_00fdfe = uVar2 | 2;
        DAT_00e7a2 = 2;
        DAT_00e7a3 = 3;
        DAT_00f7d4 = 0;
      }
    }
    else {
      uVar2 = DAT_00fd16;
      DAT_00fd16 = uVar2 & 0xfffe;
      DAT_00f7d4 = 0;
    }
  }
  uVar2 = DAT_00c8da;
  if (uVar2 < 5) {
                    /* WARNING: Could not emulate address calculation at 0x09ce3a */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)(uVar2 * 2 + 0x50da & 0x3fff) | 0x90000))();
    return;
  }
  uVar2 = DAT_00fd16;
  DAT_00fd16 = uVar2 & 0xdfff;
  FUN_09d1ee();
  uVar2 = DAT_00fd14;
  DAT_00fd14 = uVar2 & 0xbfff;
  DAT_00e015 = 0;
  DAT_00c8de = 0;
  DAT_00c8e0 = 0;
  DAT_00c8e2 = 0;
  DAT_00c8dc = 0;
  uVar2 = DAT_00fd16;
  DAT_00fd16 = uVar2 & 0xffef;
  DAT_00c8da = 0;
  uVar2 = DAT_00fd16;
  DAT_00fd16 = uVar2 | 8;
  uVar9 = DAT_00fd16;
  uVar2 = DAT_00fd16;
  uVar5 = DAT_00fd16;
  DAT_00fd16 = uVar5 & 0xefff | (uVar2 & 1) << 0xc;
  FUN_09d1ee();
  return;
}


/* ---- disassembly ----
09cc72  calls 0x09d6a8
09cc76  calla cc_UC,0x09d364
09cc7a  calla cc_UC,0x09d380
09cc7e  movb RL4,0x2225
09cc82  cmpb RL4,#0x0
09cc84  jmpr cc_EQ,0x09ccca
09cc86  movb RL5,0xe01b
09cc8a  cmpb RL5,0x17be
09cc8e  jmpr cc_NC,0x09cc94
09cc90  bset 0xfd16.0x1
09cc92  jmpr cc_UC,0x09cca8
09cc94  LAB_09cc94: movbz r12,0x17be
09cc98  movbz r13,0x17b9
09cc9c  calls 0x09853e
09cca0  cmpb RL4,0xe01b
09cca4  jmpr cc_NC,0x09cca8
09cca6  bclr 0xfd16.0x1
09cca8  LAB_09cca8: movb RL4,0xe01b
09ccac  cmpb RL4,0x17ba
09ccb0  jmpr cc_ULE,0x09ccb6
09ccb2  bset 0xfd16.0x2
09ccb4  jmpr cc_UC,0x09ccca
09ccb6  LAB_09ccb6: movbz r12,0x17ba
09ccba  movbz r13,0x17b8
09ccbe  calls 0x099064
09ccc2  cmpb RL4,0xe01b
09ccc6  jmpr cc_ULE,0x09ccca
09ccc8  bclr 0xfd16.0x2
09ccca  LAB_09ccca: jb 0xfd16.0x3,0x09ccde
09ccce  subb 0xe014,0xff1e
09ccd2  movb RL4,0xe014
09ccd6  cmpb RL4,#0xa
09ccda  jmpa cc_NE,0x09cdbe
09ccde  LAB_09ccde: jnb 0xfd18.0x5,0x09ccea
09cce2  calls 0x09d400
09cce6  jb 0xff10.0x6,0x09ccfe
09ccea  LAB_09ccea: jnb 0xfd16.0xd,0x09ccfe
09ccee  mov r12,#0x50d2
09ccf2  movbz r13,0xe02f
09ccf6  calls 0x09808a
09ccfa  mov 0xc8e6,r4
09ccfe  LAB_09ccfe: jb 0xfd16.0xd,0x09cd16
09cd02  mov r4,0xc8e6
09cd06  cmp r4,#0x0
09cd08  jmpr cc_ULE,0x09cd16
09cd0a  mov r12,r4
09cd0c  mov r13,#0x1
09cd0e  calls 0x09909e
09cd12  mov 0xc8e6,r4
09cd16  LAB_09cd16: jnb 0xfd30.0x5,0x09cd30
09cd1a  mov r4,0xc8e4
09cd1e  cmp r4,#0x0
09cd20  jmpr cc_ULE,0x09cd40
09cd22  mov r12,r4
09cd24  mov r13,#0x1
09cd26  calls 0x09909e
09cd2a  mov 0xc8e4,r4
09cd2e  jmpr cc_UC,0x09cd40
09cd30  LAB_09cd30: jb 0xfd30.0x8,0x09cd40
09cd34  jnb 0xfd16.0xe,0x09cd40
09cd38  mov r4,0x194c
09cd3c  mov 0xc8e4,r4
09cd40  LAB_09cd40: bmov 0xfd16.0xe,0xfd30.0x5
09cd44  mov r4,0xc8de
09cd48  cmp r4,#0x1
09cd4a  jmpr cc_ULE,0x09cd5a
09cd4c  mov r12,r4
09cd4e  mov r13,#0x1
09cd50  calls 0x09909e
09cd54  mov 0xc8de,r4
09cd58  jmpr cc_UC,0x09cd62
09cd5a  LAB_09cd5a: movb 0xe015,0xff1c
09cd5e  mov 0xc8de,0xff1c
09cd62  LAB_09cd62: mov r4,0xc8da
09cd66  cmp r4,#0x0
09cd68  jmpr cc_EQ,0x09cd7a
09cd6a  calls 0x09d30e
09cd6e  bmov 0xfd16.0x5,0xff10.0x6
09cd72  calls 0x09d232
09cd76  bmov 0xfd16.0x6,0xff10.0x6
09cd7a  LAB_09cd7a: mov r4,0xc948
09cd7e  jnb r4.0x6,0x09cda6
09cd82  jb 0xfd16.0xf,0x09cd90
09cd86  movb RL4,0x1e61
09cd8a  movb 0xe01a,RL4
09cd8e  jmpr cc_UC,0x09cdaa
09cd90  LAB_09cd90: movb RL4,0xe01a
09cd94  cmpb RL4,#0x0
09cd96  jmpr cc_ULE,0x09cdaa
09cd98  movbz r12,RL4
09cd9a  mov r13,#0x1
09cd9c  calls 0x099064
09cda0  movb 0xe01a,RL4
09cda4  jmpr cc_UC,0x09cdaa
09cda6  LAB_09cda6: movb 0xe01a,0xff1c
09cdaa  LAB_09cdaa: mov r4,0xc948
09cdae  shr r4,#0x6
09cdb0  and r4,#0x1
09cdb2  cmp r4,#0x0
09cdb4  bmovn 0xff10.0x6,0xff10.0x3
09cdb8  bmov 0xfd16.0xf,0xff10.0x6
09cdbc  jmpr cc_UC,0x09cdce
09cdbe  LAB_09cdbe: movb RL4,0xe014
09cdc2  cmpb RL4,#0xa
09cdc6  jmpr cc_ULE,0x09cdce
09cdc8  movb RL5,#0x1
09cdca  movb 0xe014,RL5
09cdce  LAB_09cdce: jnb 0xfd16.0x0,0x09ce16
09cdd2  movbz r12,0x2134
09cdd6  movbz r13,0x2147
09cdda  calls 0x099064
09cdde  cmpb RL4,0xe382
09cde2  jmpr cc_UGT,0x09cde8
09cde4  jnb 0xfd30.0x8,0x09cdf0
09cde8  LAB_09cde8: bclr 0xfd16.0x0
09cdea  mov 0xf7d4,0xff1c
09cdee  jmpr cc_UC,0x09ce2a
09cdf0  LAB_09cdf0: movb RL4,0xe018
09cdf4  cmpb RL4,#0x0
09cdf6  jmpr cc_EQ,0x09ce00
09cdf8  movb RL5,0xe019
09cdfc  cmpb RL5,#0x0
09cdfe  jmpr cc_NE,0x09ce2a
09ce00  LAB_09ce00: bclr 0xfd16.0x0
09ce02  bset 0xfdfe.0x1
09ce04  movb RL4,#0x2
09ce06  movb 0xe7a2,RL4
09ce0a  movb RL5,#0x3
09ce0c  movb 0xe7a3,RL5
09ce10  mov 0xf7d4,0xff1c
09ce14  jmpr cc_UC,0x09ce2a
09ce16  LAB_09ce16: calls 0x09d3b6
09ce1a  jnb 0xff10.0x6,0x09ce22
09ce1e  bset 0xfd16.0x0
09ce20  jmpr cc_UC,0x09ce2a
09ce22  LAB_09ce22: jnb 0xfdfe.0x1,0x09ce2a
09ce26  mov 0xf7d4,0xff1c
09ce2a  LAB_09ce2a: mov r4,0xc8da
09ce2e  cmp r4,#0x4
09ce30  jmpa cc_UGT,0x09d128
09ce34  shl r4,#0x1
09ce36  add r4,#0x50da
09ce3a  mov r4,[r4]
09ce3c  jmpi cc_UC,[r4]
09d128  LAB_09d128: bclr 0xfd16.0xd
09d12a  calla cc_UC,0x09d1ee
09d12e  bclr 0xfd14.0xe
09d130  movb 0xe015,0xff1c
09d134  mov 0xc8de,0xff1c
09d138  mov 0xc8e0,0xff1c
09d13c  mov 0xc8e2,0xff1c
09d140  mov 0xc8dc,0xff1c
09d144  bclr 0xfd16.0x4
09d146  mov 0xc8da,0xff1c
09d14a  bset 0xfd16.0x3
09d14c  bmov 0xfd16.0xc,0xfd16.0x0
09d150  calla cc_UC,0x09d1ee
09d154  rets
*/
