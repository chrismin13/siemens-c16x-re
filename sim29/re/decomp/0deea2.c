// FUN_0deea2 @ 0deea2  (28 bytes)

ushort FUN_0deea2(short param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = 0;
  while ((uVar1 < param_2 && ((*(byte *)(uint3)(param_1 + uVar1) & 1) == 0))) {
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}


/* ---- disassembly ----
0deea2  mov r14,#0x0
0deea4  jmpr cc_UC,0x0deea8
0deea6  LAB_0deea6: add r14,#0x1
0deea8  LAB_0deea8: cmp r14,r13
0deeaa  jmpr cc_NC,0x0deeba
0deeac  mov r4,r12
0deeae  add r4,r14
0deeb0  movb RL5,[r4]
0deeb2  movbz r4,RL5
0deeb4  and r4,#0x1
0deeb6  cmp r4,#0x0
0deeb8  jmpr cc_EQ,0x0deea6
0deeba  LAB_0deeba: mov r4,r14
0deebc  rets
*/
