// FUN_0bdfaa @ 0bdfaa  (74 bytes)

undefined2 FUN_0bdfaa(void)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  
  cVar2 = FUN_0afa92();
  if (cVar2 == '\x01') {
    uVar3 = 3;
  }
  else {
    uVar1 = DAT_00f68a;
    if ((uVar1 & 0x80) == 0x80) {
      uVar1 = DAT_00f688;
      if ((uVar1 & 0x80) == 0x80) {
        uVar3 = 1;
      }
      else {
        uVar3 = 0;
      }
    }
    else {
      uVar3 = 2;
    }
  }
  return uVar3;
}


/* ---- disassembly ----
0bdfaa  mov [-r0],r6
0bdfac  calls 0x0afa92
0bdfb0  movb RL6,RL4
0bdfb2  cmpb RL6,#0x1
0bdfb4  jmpr cc_NE,0x0bdfba
0bdfb6  movb RL4,#0x3
0bdfb8  jmpr cc_UC,0x0bdff0
0bdfba  LAB_0bdfba: mov r4,0xf688
0bdfbe  mov r5,0xf68a
0bdfc2  and r4,#0x0
0bdfc4  and r5,#0x80
0bdfc8  sub r4,#0x0
0bdfca  subc r5,#0x80
0bdfce  jmpr cc_NE,0x0bdfee
0bdfd0  mov r4,0xf688
0bdfd4  mov r5,0xf68a
0bdfd8  and r4,#0x80
0bdfdc  and r5,#0x0
0bdfde  sub r4,#0x80
0bdfe2  subc r5,#0x0
0bdfe4  jmpr cc_NE,0x0bdfea
0bdfe6  movb RL4,#0x1
0bdfe8  jmpr cc_UC,0x0bdff0
0bdfea  LAB_0bdfea: movb RL4,#0x0
0bdfec  jmpr cc_UC,0x0bdff0
0bdfee  LAB_0bdfee: movb RL4,#0x2
0bdff0  LAB_0bdff0: mov r6,[r0+]
0bdff2  rets
*/
