// FUN_0e9882 @ 0e9882  (308 bytes)

void FUN_0e9882(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  
  uVar2 = DAT_00fd96;
  DAT_00fd96 = uVar2 | 0x400;
  FUN_09acd8((short)&DAT_00c051,(short)&UNK_00c052);
  uVar2 = PSW;
  if ((uVar2 & 0x40) == 0) {
    cVar1 = DAT_00c051;
    if (cVar1 == -0x5b) {
      uVar2 = DAT_00fd96;
      DAT_00fd96 = uVar2 | 0x200;
    }
    else {
      cVar1 = DAT_00c051;
      if (cVar1 != 'i') {
        uVar2 = DAT_00c0b6;
        DAT_00c0b6 = uVar2 | 4;
        uVar2 = DAT_00c0b8;
        DAT_00c0b8 = uVar2 | 4;
      }
    }
  }
  else {
    uVar2 = DAT_00c0b6;
    DAT_00c0b6 = uVar2 | 4;
    uVar2 = DAT_00c0b8;
    DAT_00c0b8 = uVar2 | 4;
  }
  uVar2 = DAT_00fd96;
  if ((uVar2 & 0x200) == 0) {
    DAT_00f4f7 = 0;
  }
  else {
    DAT_00f4f7 = 3;
    FUN_099a8a();
    FUN_099acc();
    FUN_099a68();
    FUN_0e31fe();
  }
  FUN_0e87b2();
  FUN_0e88c4();
  FUN_0e8794();
  FUN_0e302a();
  FUN_0e6a48();
  FUN_0e8764();
  FUN_0e68ea();
  FUN_0e41a8();
  uVar2 = PSW;
  PSW = uVar2 | 0x800;
  DAT_00f564 = 0xc;
  DAT_00f565 = 0x30;
  FUN_0e69c4();
  FUN_0e699e();
  FUN_0e3084();
  FUN_0e8782();
  FUN_0e8692();
  FUN_0ddf18();
  uVar2 = DAT_00fd0a;
  if ((uVar2 & 0x80) == 0) {
    sVar3 = DAT_00c380;
    DAT_00c380 = sVar3 + 1;
    sVar4 = DAT_00c382;
    DAT_00c382 = (sVar4 + 1) - (ushort)(sVar3 != -1);
  }
  else {
    sVar3 = DAT_00e778;
    DAT_00e778 = sVar3 + 1;
  }
  FUN_09a2ae();
  FUN_0e787e();
  uVar2 = DAT_00c088;
  DAT_00c088 = uVar2 | 0x1084;
  FUN_0e6634();
  FUN_0e6586();
  FUN_0e6340(0x80);
  FUN_0e621e();
  FUN_0e61d6();
  FUN_0e638a();
  FUN_0e6896();
  FUN_0e5dcc();
  FUN_0e8a9c();
  FUN_0e839c();
  FUN_0e5ff0();
  FUN_0e6fb0();
  FUN_0e319c();
  FUN_0e82aa();
  FUN_0e31e0();
  uVar2 = DAT_00fd02;
  DAT_00fd02 = uVar2 | 0x1000;
  FUN_0e639c();
  uVar2 = DAT_00fd96;
  if ((uVar2 & 0x200) != 0) {
    uVar2 = DAT_00fd02;
    DAT_00fd02 = uVar2 | 0x10;
    FUN_0e3b28(0);
    uVar2 = DAT_00fd02;
    DAT_00fd02 = uVar2 | 0x100;
  }
  FUN_09a6ba();
  uVar2 = DAT_00fd96;
  DAT_00fd96 = uVar2 | 0x800;
  FUN_0e89d0();
  uVar2 = DAT_00fd96;
  DAT_00fd96 = uVar2 & 0xffef;
  do {
    uVar2 = DAT_00fd96;
  } while ((uVar2 & 0x10) == 0);
  FUN_09a92c();
  return;
}


/* ---- disassembly ----
0e9882  bset 0xfd96.0xa
0e9884  mov r12,#0xc051
0e9888  mov r13,#0xc052
0e988c  calls 0x09acd8
0e9890  jb 0xff10.0x6,0x0e98b8
0e9894  movb RL4,0xc051
0e9898  cmpb RL4,#0xa5
0e989c  jmpr cc_NE,0x0e98a2
0e989e  bset 0xfd96.0x9
0e98a0  jmpr cc_UC,0x0e98c2
0e98a2  LAB_0e98a2: movb RL4,0xc051
0e98a6  cmpb RL4,#0x69
0e98aa  jmpr cc_EQ,0x0e98c2
0e98ac  mov r4,#0x4
0e98ae  or 0xc0b6,r4
0e98b2  or 0xc0b8,r4
0e98b6  jmpr cc_UC,0x0e98c2
0e98b8  LAB_0e98b8: mov r4,#0x4
0e98ba  or 0xc0b6,r4
0e98be  or 0xc0b8,r4
0e98c2  LAB_0e98c2: jnb 0xfd96.0x9,0x0e98de
0e98c6  movb RL4,#0x3
0e98c8  movb 0xf4f7,RL4
0e98cc  calls 0x099a8a
0e98d0  calls 0x099acc
0e98d4  calls 0x099a68
0e98d8  calls 0x0e31fe
0e98dc  jmpr cc_UC,0x0e98e2
0e98de  LAB_0e98de: movb 0xf4f7,0xff1c
0e98e2  LAB_0e98e2: calls 0x0e87b2
0e98e6  calls 0x0e88c4
0e98ea  calls 0x0e8794
0e98ee  calls 0x0e302a
0e98f2  calls 0x0e6a48
0e98f6  calls 0x0e8764
0e98fa  calls 0x0e68ea
0e98fe  calls 0x0e41a8
0e9902  bset 0xff10.0xb
0e9904  movb RL4,#0xc
0e9906  movb 0xf564,RL4
0e990a  movb RL5,#0x30
0e990e  movb 0xf565,RL5
0e9912  calls 0x0e69c4
0e9916  calls 0x0e699e
0e991a  calls 0x0e3084
0e991e  calls 0x0e8782
0e9922  calls 0x0e8692
0e9926  calls 0x0ddf18
0e992a  jnb 0xfd0a.0x7,0x0e9934
0e992e  sub 0xe778,0xff1e
0e9932  jmpr cc_UC,0x0e993c
0e9934  LAB_0e9934: sub 0xc380,0xff1e
0e9938  subc 0xc382,0xff1e
0e993c  LAB_0e993c: calls 0x09a2ae
0e9940  calls 0x0e787e
0e9944  mov r4,#0x1084
0e9948  or 0xc088,r4
0e994c  calls 0x0e6634
0e9950  calls 0x0e6586
0e9954  mov r12,#0x80
0e9958  calls 0x0e6340
0e995c  calls 0x0e621e
0e9960  calls 0x0e61d6
0e9964  calls 0x0e638a
0e9968  calls 0x0e6896
0e996c  calls 0x0e5dcc
0e9970  calls 0x0e8a9c
0e9974  calls 0x0e839c
0e9978  calls 0x0e5ff0
0e997c  calls 0x0e6fb0
0e9980  calls 0x0e319c
0e9984  calls 0x0e82aa
0e9988  calls 0x0e31e0
0e998c  bset 0xfd02.0xc
0e998e  calls 0x0e639c
0e9992  jnb 0xfd96.0x9,0x0e99a0
0e9996  bset 0xfd02.0x4
0e9998  mov r12,#0x0
0e999a  calls 0x0e3b28
0e999e  bset 0xfd02.0x8
0e99a0  LAB_0e99a0: calls 0x09a6ba
0e99a4  bset 0xfd96.0xb
0e99a6  calls 0x0e89d0
0e99aa  bclr 0xfd96.0x4
0e99ac  LAB_0e99ac: jnb 0xfd96.0x4,0x0e99ac
0e99b0  calls 0x09a92c
0e99b4  rets
*/
