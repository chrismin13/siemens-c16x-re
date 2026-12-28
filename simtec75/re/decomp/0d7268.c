// obd_m06_list_80 @ 0d7268  (42 bytes)

/* Mode $06, test 80: the list of supported tests 81 to A0 (switch 7022e), no result */

undefined1 obd_m06_list_80(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0x80;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
  *(byte *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = DAT_07022e & 1;
  return 5;
}


/* ---- disassembly ----
0d7268  movb RL1,#0x80
0d726c  mov r13,r12
0d726e  add r12,#0x1
0d7270  movb [r13],RL1
0d7272  movb RL2,#0x0
0d7274  mov r13,r12
0d7276  add r12,#0x1
0d7278  movb [r13],RL2
0d727a  mov r13,r12
0d727c  add r12,#0x1
0d727e  movb [r13],RL2
0d7280  mov r13,r12
0d7282  add r12,#0x1
0d7284  movb [r13],RL2
0d7286  movb RL3,0x22e
0d728a  andb RL3,#0x1
0d728c  movb [r12],RL3
0d728e  movb RL4,#0x5
0d7290  rets
*/
