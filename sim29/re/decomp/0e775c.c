// FUN_0e775c @ 0e775c  (58 bytes)

void FUN_0e775c(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd9a;
  if ((uVar3 & 2) == 0) {
    sVar1 = DAT_00c0ba;
    if ((sVar1 == 1) || (sVar1 == 3)) {
      bVar2 = DAT_00e3e6;
      if (6 < bVar2) {
        DAT_00c0ba = 3;
      }
    }
    else {
      DAT_00c0ba = 1;
      uVar3 = DAT_00fd9a;
      DAT_00fd9a = uVar3 | 0x400;
    }
  }
  else {
    DAT_00c0ba = 2;
  }
  DAT_00e3e5 = 0x3b;
  return;
}


/* ---- disassembly ----
0e775c  jnb 0xfd9a.0x1,0x0e7768
0e7760  mov r4,#0x2
0e7762  mov 0xc0ba,r4
0e7766  jmpr cc_UC,0x0e778c
0e7768  LAB_0e7768: mov r4,0xc0ba
0e776c  cmp r4,#0x1
0e776e  jmpr cc_EQ,0x0e7774
0e7770  cmp r4,#0x3
0e7772  jmpr cc_NE,0x0e7784
0e7774  LAB_0e7774: movb RL4,0xe3e6
0e7778  cmpb RL4,#0x6
0e777a  jmpr cc_ULE,0x0e778c
0e777c  mov r4,#0x3
0e777e  mov 0xc0ba,r4
0e7782  jmpr cc_UC,0x0e778c
0e7784  LAB_0e7784: mov r4,#0x1
0e7786  mov 0xc0ba,r4
0e778a  bset 0xfd9a.0xa
0e778c  LAB_0e778c: movb RL4,#0x3b
0e7790  movb 0xe3e5,RL4
0e7794  rets
*/
