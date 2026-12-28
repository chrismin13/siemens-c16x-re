// FUN_0d25b8 @ 0d25b8  (110 bytes)

void FUN_0d25b8(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = DAT_00fd72;
  if ((uVar1 & 4) == 0) {
    uVar1 = DAT_00fdf4;
    if ((uVar1 & 8) == 0) {
      uVar1 = DAT_00fd72;
      DAT_00fd72 = uVar1 | 2;
    }
    else {
      uVar1 = DAT_00c948;
      if (((uVar1 & 8) == 0) || (uVar1 = DAT_00fd22, (uVar1 & 0x8000) != 0)) {
        uVar1 = DAT_00fd72;
        DAT_00fd72 = uVar1 & 0xfffd;
      }
      else {
        uVar1 = DAT_00fd72;
        DAT_00fd72 = uVar1 | 2;
      }
    }
    cVar2 = DAT_00e302;
    if (cVar2 != '\0') {
      DAT_00e302 = cVar2 + -1;
    }
    uVar1 = DAT_00fdaa;
    if ((((uVar1 & 0x1000) == 0) || (uVar1 = DAT_00fd72, (uVar1 & 0x10) == 0)) ||
       (cVar2 = DAT_00e302, cVar2 != '\0')) {
      uVar1 = DAT_00fd72;
      DAT_00fd72 = uVar1 & 0xfff7;
    }
    else {
      uVar1 = DAT_00fd72;
      DAT_00fd72 = uVar1 | 8;
    }
    FUN_0d2458();
    FUN_0d2662();
    uVar1 = DAT_00fd72;
    if ((((((uVar1 & 0x20) != 0) || (uVar1 = DAT_00fd72, (uVar1 & 0x40) != 0)) ||
         ((uVar1 = DAT_00fdec, (uVar1 & 0x10) == 0 ||
          ((uVar1 = DAT_00fd72, (uVar1 & 2) == 0 || (uVar1 = DAT_00fd72, (uVar1 & 8) == 0)))))) ||
        (uVar1 = DAT_00fd70, (uVar1 & 0x400) == 0)) || (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) == 0))
    {
      uVar1 = P2;
      P2 = uVar1 & 0xfbff;
      return;
    }
    uVar1 = P2;
    P2 = uVar1 | 0x400;
  }
  return;
}


/* ---- disassembly ----
0d25b8  jb 0xfd72.0x2,0x0d2624
0d25bc  jnb 0xfdf4.0x3,0x0d25d4
0d25c0  mov r4,0xc948
0d25c4  jnb r4.0x3,0x0d25d0
0d25c8  jb 0xfd22.0xf,0x0d25d0
0d25cc  bset 0xfd72.0x1
0d25ce  jmpr cc_UC,0x0d25d6
0d25d0  LAB_0d25d0: bclr 0xfd72.0x1
0d25d2  jmpr cc_UC,0x0d25d6
0d25d4  LAB_0d25d4: bset 0xfd72.0x1
0d25d6  LAB_0d25d6: movb RL4,0xe302
0d25da  cmpb RL4,#0x0
0d25dc  jmpr cc_EQ,0x0d25e4
0d25de  subb RL4,#0x1
0d25e0  movb 0xe302,RL4
0d25e4  LAB_0d25e4: jnb 0xfdaa.0xc,0x0d25f8
0d25e8  jnb 0xfd72.0x4,0x0d25f8
0d25ec  movb RL4,0xe302
0d25f0  cmpb RL4,#0x0
0d25f2  jmpr cc_NE,0x0d25f8
0d25f4  bset 0xfd72.0x3
0d25f6  jmpr cc_UC,0x0d25fa
0d25f8  LAB_0d25f8: bclr 0xfd72.0x3
0d25fa  LAB_0d25fa: calls 0x0d2458
0d25fe  calls 0x0d2662
0d2602  jb 0xfd72.0x5,0x0d261e
0d2606  jb 0xfd72.0x6,0x0d261e
0d260a  jnb 0xfdec.0x4,0x0d261e
0d260e  jnb 0xfd72.0x1,0x0d261e
0d2612  jnb 0xfd72.0x3,0x0d261e
0d2616  jnb 0xfd70.0xa,0x0d261e
0d261a  jb 0xfdaa.0xc,0x0d2622
0d261e  LAB_0d261e: bclr 0xffc0.0xa
0d2620  rets
0d2622  LAB_0d2622: bset 0xffc0.0xa
0d2624  LAB_0d2624: rets
*/
