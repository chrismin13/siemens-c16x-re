// FUN_0deed6 @ 0deed6  (28 bytes)

ushort FUN_0deed6(short param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = 0;
  while ((uVar1 < param_2 && ((*(byte *)(uint3)(param_1 + uVar1) & 1) != 0))) {
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}


/* ---- disassembly ----
0deed6  mov r14,#0x0
0deed8  jmpr cc_UC,0x0deedc
0deeda  LAB_0deeda: add r14,#0x1
0deedc  LAB_0deedc: cmp r14,r13
0deede  jmpr cc_NC,0x0deeee
0deee0  mov r4,r12
0deee2  add r4,r14
0deee4  movb RL5,[r4]
0deee6  movbz r4,RL5
0deee8  and r4,#0x1
0deeea  cmp r4,#0x0
0deeec  jmpr cc_NE,0x0deeda
0deeee  LAB_0deeee: mov r4,r14
0deef0  rets
*/
