// FUN_0da866 @ 0da866  (312 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0da866(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  byte bVar5;
  char cVar6;
  ushort uVar7;
  short sVar8;
  undefined2 uVar9;
  
  uVar7 = DAT_00fd58;
  if ((uVar7 & 0x8000) != 0) {
    uVar4 = DAT_00e2c0;
    FUN_0973ea(0x577,0x3d,uVar4);
    uVar4 = DAT_00d46a._1_1_;
    FUN_09738c(0xe1a,0x3d,uVar4);
    sVar8 = FUN_0974f2(0x374e,0x3f);
    DAT_00d41e = sVar8 + -0x8000;
    bVar5 = DAT_00d46a._1_1_;
    uVar9 = FUN_0984b2(sVar8 + -0x8000,(ushort)bVar5 << 6);
    DAT_00d41c = uVar9;
    if (DAT_0022c8 == '\0') {
      sVar8 = DAT_00d3c4;
      sVar1 = DAT_00d41c;
      sVar2 = DAT_00d41c;
      if (sVar8 == sVar2 || sVar8 - sVar2 < 0 != SBORROW2(sVar8,sVar1)) {
        uVar7 = DAT_00fd84;
        DAT_00fd84 = uVar7 & 0xfffb;
      }
      else {
        uVar7 = DAT_00fd84;
        DAT_00fd84 = uVar7 | 4;
      }
    }
    else {
      uVar7 = DAT_00fd84;
      DAT_00fd84 = uVar7 & 0xfffb;
    }
    cVar6 = DAT_00e35e;
    if ((cVar6 == '\0') || (uVar7 = DAT_00fd84, (uVar7 & 4) == 0)) {
      uVar7 = DAT_00fd84;
      DAT_00fd84 = uVar7 & 0xfff7;
    }
    else {
      uVar7 = DAT_00fd84;
      DAT_00fd84 = uVar7 | 8;
    }
    uVar7 = DAT_00fd84;
    DAT_00e35e = (char)((uVar7 & 4) >> 2);
    uVar7 = DAT_00fd84;
    if ((uVar7 & 8) == 0) {
      sVar8 = DAT_00d426;
      if (sVar8 == 0) {
        uVar7 = DAT_00fd84;
        DAT_00fd84 = uVar7 & 0xfffd;
      }
      else {
        sVar8 = DAT_00d426;
        DAT_00d426 = sVar8 + -1;
      }
      DAT_00d420 = _DAT_0020e4;
    }
    else {
      uVar7 = DAT_00fd84;
      DAT_00fd84 = uVar7 | 2;
      DAT_00d426 = _DAT_001f0a;
      uVar9 = DAT_00d41c;
      DAT_00d420 = uVar9;
    }
    uVar9 = DAT_00d420;
    uVar3 = DAT_00d422;
    uVar9 = FUN_0989d2(uVar9,uVar3,_DAT_0020b4);
    DAT_00d422 = uVar9;
    if (DAT_0022c9 == '\0') {
      uVar9 = DAT_00d422;
      DAT_00d418 = uVar9;
    }
    else {
      DAT_00d418 = 0x7fff;
    }
    if (DAT_0022cb == '\0') {
      uVar9 = DAT_00d422;
      DAT_00d424 = uVar9;
    }
    else {
      DAT_00d424 = 0x7fff;
    }
    uVar3 = DAT_00d424;
    uVar9 = DAT_00d41a;
    uVar9 = FUN_098a40(uVar3,uVar9,_DAT_0020b2);
    DAT_00d41a = uVar9;
    cVar6 = DAT_00e35d;
    if (((cVar6 == '\0') && (uVar7 = DAT_00fd84, (uVar7 & 2) != 0)) &&
       (sVar8 = DAT_00c370, sVar8 != -1)) {
      DAT_00c370 = sVar8 + 1;
    }
    uVar7 = DAT_00fd84;
    DAT_00e35d = (char)((uVar7 & 2) >> 1);
  }
  return;
}


/* ---- disassembly ----
0da866  jb 0xfd58.0xf,0x0da86e
0da86a  jmpa cc_UC,0x0da99c
0da86e  LAB_0da86e: mov r12,#0x577
0da872  mov r13,#0x3d
0da876  movbz r14,0xe2c0
0da87a  calls 0x0973ea
0da87e  mov r12,#0xe1a
0da882  mov r13,#0x3d
0da886  movbz r14,0xd46b
0da88a  calls 0x09738c
0da88e  mov r12,#0x374e
0da892  mov r13,#0x3f
0da896  calls 0x0974f2
0da89a  add r4,#0x8000
0da89e  mov 0xd41e,r4
0da8a2  mov r12,r4
0da8a4  movbz r13,0xd46b
0da8a8  shl r13,#0x6
0da8aa  calls 0x0984b2
0da8ae  mov 0xd41c,r4
0da8b2  movb RL4,0x22c8
0da8b6  cmpb RL4,#0x0
0da8b8  jmpr cc_EQ,0x0da8be
0da8ba  bclr 0xfd84.0x2
0da8bc  jmpr cc_UC,0x0da8ce
0da8be  LAB_0da8be: mov r4,0xd3c4
0da8c2  cmp r4,0xd41c
0da8c6  jmpr cc_SLE,0x0da8cc
0da8c8  bset 0xfd84.0x2
0da8ca  jmpr cc_UC,0x0da8ce
0da8cc  LAB_0da8cc: bclr 0xfd84.0x2
0da8ce  LAB_0da8ce: movb RL4,0xe35e
0da8d2  cmpb RL4,#0x0
0da8d4  jmpr cc_EQ,0x0da8de
0da8d6  jnb 0xfd84.0x2,0x0da8de
0da8da  bset 0xfd84.0x3
0da8dc  jmpr cc_UC,0x0da8e0
0da8de  LAB_0da8de: bclr 0xfd84.0x3
0da8e0  LAB_0da8e0: movb RL4,#0x0
0da8e2  bmov r4.0x0,0xfd84.0x2
0da8e6  movb 0xe35e,RL4
0da8ea  jnb 0xfd84.0x3,0x0da902
0da8ee  bset 0xfd84.0x1
0da8f0  mov r4,0x1f0a
0da8f4  mov 0xd426,r4
0da8f8  mov r5,0xd41c
0da8fc  mov 0xd420,r5
0da900  jmpr cc_UC,0x0da91a
0da902  LAB_0da902: mov r4,0xd426
0da906  cmp r4,#0x0
0da908  jmpr cc_NE,0x0da90e
0da90a  bclr 0xfd84.0x1
0da90c  jmpr cc_UC,0x0da912
0da90e  LAB_0da90e: add 0xd426,0xff1e
0da912  LAB_0da912: mov r4,0x20e4
0da916  mov 0xd420,r4
0da91a  LAB_0da91a: mov r12,0xd420
0da91e  mov r13,0xd422
0da922  mov r14,0x20b4
0da926  calls 0x0989d2
0da92a  mov 0xd422,r4
0da92e  movb RL4,0x22c9
0da932  cmpb RL4,#0x0
0da934  jmpr cc_NE,0x0da940
0da936  mov r4,0xd422
0da93a  mov 0xd418,r4
0da93e  jmpr cc_UC,0x0da948
0da940  LAB_0da940: mov r4,#0x7fff
0da944  mov 0xd418,r4
0da948  LAB_0da948: movb RL4,0x22cb
0da94c  cmpb RL4,#0x0
0da94e  jmpr cc_NE,0x0da95a
0da950  mov r4,0xd422
0da954  mov 0xd424,r4
0da958  jmpr cc_UC,0x0da962
0da95a  LAB_0da95a: mov r4,#0x7fff
0da95e  mov 0xd424,r4
0da962  LAB_0da962: mov r12,0xd424
0da966  mov r13,0xd41a
0da96a  mov r14,0x20b2
0da96e  calls 0x098a40
0da972  mov 0xd41a,r4
0da976  movb RL4,0xe35d
0da97a  cmpb RL4,#0x0
0da97c  jmpr cc_NE,0x0da992
0da97e  jnb 0xfd84.0x1,0x0da992
0da982  mov r4,0xc370
0da986  cmp r4,#0xffff
0da98a  jmpr cc_NC,0x0da992
0da98c  add r4,#0x1
0da98e  mov 0xc370,r4
0da992  LAB_0da992: movb RL4,#0x0
0da994  bmov r4.0x0,0xfd84.0x1
0da998  movb 0xe35d,RL4
0da99c  LAB_0da99c: rets
*/
