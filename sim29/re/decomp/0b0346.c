// FUN_0b0346 @ 0b0346  (36 bytes)

void FUN_0b0346(void)

{
  byte bVar1;
  byte bVar2;
  
  for (bVar2 = 0; bVar1 = DAT_00c3d0, bVar2 < bVar1; bVar2 = bVar2 + 1) {
    FUN_0b01e0(bVar2);
  }
  FUN_0b16f6();
  FUN_0b182c();
  FUN_0b15ac();
  return;
}


/* ---- disassembly ----
0b0346  mov [-r0],r6
0b0348  movb RL6,#0x0
0b034a  jmpr cc_UC,0x0b0354
0b034c  LAB_0b034c: movbz r12,RL6
0b034e  calls 0x0b01e0
0b0352  addb RL6,#0x1
0b0354  LAB_0b0354: cmpb RL6,0xc3d0
0b0358  jmpr cc_C,0x0b034c
0b035a  calls 0x0b16f6
0b035e  calls 0x0b182c
0b0362  calls 0x0b15ac
0b0366  mov r6,[r0+]
0b0368  rets
*/
