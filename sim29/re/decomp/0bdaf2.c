// FUN_0bdaf2 @ 0bdaf2  (42 bytes)

undefined2 FUN_0bdaf2(ushort param_1)

{
  undefined2 uVar1;
  char extraout_RL4;
  undefined2 uVar2;
  
  uVar2 = FUN_0afa92();
  DAT_00e1b1 = extraout_RL4;
  if (extraout_RL4 == '\x01') {
    *(undefined1 *)(uint3)param_1 = 0;
  }
  else {
    uVar2 = DAT_00f688;
    uVar1 = DAT_00f68a;
    uVar2 = 0;
    *(char *)(uint3)param_1 = (char)uVar1;
  }
  return uVar2;
}


/* ---- disassembly ----
0bdaf2  mov [-r0],r9
0bdaf4  mov r9,r12
0bdaf6  calls 0x0afa92
0bdafa  movb 0xe1b1,RL4
0bdafe  cmpb RL4,#0x1
0bdb00  jmpr cc_EQ,0x0bdb14
0bdb02  mov r4,0xf688
0bdb06  mov r5,0xf68a
0bdb0a  mov r4,r5
0bdb0c  mov r5,0xff1c
0bdb10  movb [r9],RL4
0bdb12  jmpr cc_UC,0x0bdb18
0bdb14  LAB_0bdb14: movb RL4,#0x0
0bdb16  movb [r9],RL4
0bdb18  LAB_0bdb18: mov r9,[r0+]
0bdb1a  rets
*/
