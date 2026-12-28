// FUN_0a2c94 @ 0a2c94  (50 bytes)

void FUN_0a2c94(void)

{
  char cVar1;
  short sVar2;
  
  sVar2 = DAT_00c108;
  if ((((sVar2 != 1) || (cVar1 = DAT_00c05c, cVar1 != '\x01')) ||
      (cVar1 = DAT_00e072, cVar1 != '\0')) || (cVar1 = DAT_00e073, cVar1 == '\x02')) {
    FUN_0a21b0();
    DAT_00c108 = 1;
    DAT_00c05c = 1;
  }
  return;
}


/* ---- disassembly ----
0a2c94  mov r4,0xc108
0a2c98  cmp r4,#0x1
0a2c9a  jmpr cc_NE,0x0a2cb4
0a2c9c  movbz r5,0xc05c
0a2ca0  cmp r5,#0x1
0a2ca2  jmpr cc_NE,0x0a2cb4
0a2ca4  movb RL4,0xe072
0a2ca8  cmpb RL4,#0x0
0a2caa  jmpr cc_NE,0x0a2cb4
0a2cac  movb RL5,0xe073
0a2cb0  cmpb RL5,#0x2
0a2cb2  jmpr cc_NE,0x0a2cc4
0a2cb4  LAB_0a2cb4: calls 0x0a21b0
0a2cb8  mov r4,#0x1
0a2cba  mov 0xc108,r4
0a2cbe  movb RL4,#0x1
0a2cc0  movb 0xc05c,RL4
0a2cc4  LAB_0a2cc4: rets
*/
