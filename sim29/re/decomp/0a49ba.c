// FUN_0a49ba @ 0a49ba  (108 bytes)

void FUN_0a49ba(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fda8;
  if ((uVar1 & 0x4000) != 0) {
    uVar1 = DAT_00fda8;
    DAT_00fda8 = uVar1 & 0xbfff;
    *(undefined1 *)(uint3)(DAT_00f433 - 0xbaa) = 0x23;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == DAT_00f432) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x80;
      DAT_00f432 = DAT_00f432 + 1 & 0x7f;
    }
  }
  uVar1 = DAT_00fda8;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = DAT_00fda8;
    DAT_00fda8 = uVar1 & 0x7fff;
    *(undefined1 *)(uint3)(DAT_00f431 - 0xbca) = 4;
    DAT_00f431 = DAT_00f431 + 1 & 0x1f;
    if (DAT_00f431 == DAT_00f430) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x40;
      DAT_00f430 = DAT_00f430 + 1 & 0x1f;
    }
  }
  return;
}


/* ---- disassembly ----
0a49ba  jnb 0xfda8.0xe,0x0a49f0
0a49be  bclr 0xfda8.0xe
0a49c0  movb RL4,#0x23
0a49c4  movbz r5,0xf433
0a49c8  movb [r5+#0xf456],RL4
0a49cc  movb RL4,0xf433
0a49d0  addb RL4,#0x1
0a49d2  andb RL4,#0x7f
0a49d6  movb 0xf433,RL4
0a49da  cmpb RL4,0xf432
0a49de  jmpr cc_NE,0x0a49f0
0a49e0  bset 0xfd96.0x7
0a49e2  movb RL5,0xf432
0a49e6  addb RL5,#0x1
0a49e8  andb RL5,#0x7f
0a49ec  movb 0xf432,RL5
0a49f0  LAB_0a49f0: jnb 0xfda8.0xf,0x0a4a24
0a49f4  bclr 0xfda8.0xf
0a49f6  movb RL4,#0x4
0a49f8  movbz r5,0xf431
0a49fc  movb [r5+#0xf436],RL4
0a4a00  movb RL4,0xf431
0a4a04  addb RL4,#0x1
0a4a06  andb RL4,#0x1f
0a4a0a  movb 0xf431,RL4
0a4a0e  cmpb RL4,0xf430
0a4a12  jmpr cc_NE,0x0a4a24
0a4a14  bset 0xfd96.0x6
0a4a16  movb RL5,0xf430
0a4a1a  addb RL5,#0x1
0a4a1c  andb RL5,#0x1f
0a4a20  movb 0xf430,RL5
0a4a24  LAB_0a4a24: rets
*/
