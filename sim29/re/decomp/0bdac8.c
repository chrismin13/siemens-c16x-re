// FUN_0bdac8 @ 0bdac8  (42 bytes)

ushort FUN_0bdac8(ushort param_1)

{
  undefined2 uVar1;
  char extraout_RL4;
  ushort uVar2;
  
  uVar2 = FUN_0afa92();
  DAT_00e1b1 = extraout_RL4;
  if (extraout_RL4 == '\x01') {
    *(undefined1 *)(uint3)param_1 = 0;
  }
  else {
    uVar1 = DAT_00f688;
    uVar2 = DAT_00f68a;
    uVar2 = uVar2 >> 8;
    *(char *)(uint3)param_1 = (char)((ushort)uVar1 >> 8);
  }
  return uVar2;
}


/* ---- disassembly ----
0bdac8  mov [-r0],r9
0bdaca  mov r9,r12
0bdacc  calls 0x0afa92
0bdad0  movb 0xe1b1,RL4
0bdad4  cmpb RL4,#0x1
0bdad6  jmpr cc_EQ,0x0bdaea
0bdad8  mov r4,0xf688
0bdadc  mov r5,0xf68a
0bdae0  movb RL4,RH4
0bdae2  movb RH4,RL5
0bdae4  shr r5,#0x8
0bdae6  movb [r9],RL4
0bdae8  jmpr cc_UC,0x0bdaee
0bdaea  LAB_0bdaea: movb RL4,#0x0
0bdaec  movb [r9],RL4
0bdaee  LAB_0bdaee: mov r9,[r0+]
0bdaf0  rets
*/
