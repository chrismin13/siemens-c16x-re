// FUN_0ef84e @ 0ef84e  (86 bytes)

void FUN_0ef84e(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = CC0IC;
  CC0IC = uVar1 & 0xffbf;
  uVar1 = P2;
  P2 = uVar1 & 0xfffe;
  uVar1 = CCM0;
  CCM0 = uVar1 | 7;
  uVar1 = DAT_00fdd4;
  if ((uVar1 & 0x4000) == 0) {
    DAT_00f42a = '\t';
  }
  else {
    DAT_00f42a = '-';
  }
  uVar1 = DAT_00fdd4;
  if ((uVar1 & 0x4000) == 0) {
    DAT_00f429 = 3;
  }
  else {
    DAT_00f429 = 1;
  }
  uVar1 = DAT_00f786;
  uVar2 = DAT_00f788;
  CC0 = (ushort)(byte)(((char)(uVar1 >> 4) + DAT_00f42a) - 1);
  uVar1 = CCM0;
  CCM0 = uVar1 & 0xfff9 | 0xf;
  uVar1 = CC0IC;
  CC0IC = uVar1 & 0xff7f;
  uVar1 = CC0IC;
  CC0IC = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0ef84e  scxt 0xfe10,#0xfc5c
0ef852  bclr 0xff78.0x6
0ef854  bclr 0xffc0.0x0
0ef856  bfldl 0xff52,#0x0,#0x7
0ef85a  jb 0xfdd4.0xe,0x0ef866
0ef85e  movb RL0,#0x9
0ef860  movb 0xf42a,RL0
0ef864  jmpr cc_UC,0x0ef86e
0ef866  LAB_0ef866: movb RL0,#0x2d
0ef86a  movb 0xf42a,RL0
0ef86e  LAB_0ef86e: jb 0xfdd4.0xe,0x0ef87a
0ef872  movb RL0,#0x3
0ef874  movb 0xf429,RL0
0ef878  jmpr cc_UC,0x0ef880
0ef87a  LAB_0ef87a: movb RL0,#0x1
0ef87c  movb 0xf429,RL0
0ef880  LAB_0ef880: mov r2,0xf786
0ef884  mov r3,0xf788
0ef888  mov r0,r2
0ef88a  shr r0,#0x4
0ef88c  movb RH0,0xf42a
0ef890  addb RL0,RH0
0ef892  subb RL0,#0x1
0ef894  movbz 0xfe80,RL0
0ef898  bfldl 0xff52,#0x6,#0xf
0ef89c  bclr 0xff78.0x7
0ef89e  bset 0xff78.0x6
0ef8a0  pop 0xfe10
0ef8a2  reti
*/
