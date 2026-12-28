// obd_m06_list_20 @ 0d6f8a  (50 bytes)

/* Mode $06, test 20: the list of supported tests 21 to 40 (switches 70236 and 70239), no result */

undefined1 obd_m06_list_20(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0x20;
  *(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = DAT_070236 & 0x80;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
  *(byte *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = DAT_070239 & 1;
  return 5;
}


/* ---- disassembly ----
0d6f8a  movb RL1,#0x20
0d6f8e  mov r13,r12
0d6f90  add r12,#0x1
0d6f92  movb [r13],RL1
0d6f94  movb RL2,0x236
0d6f98  andb RL2,#0x80
0d6f9c  mov r13,r12
0d6f9e  add r12,#0x1
0d6fa0  movb [r13],RL2
0d6fa2  movb RL2,#0x0
0d6fa4  mov r13,r12
0d6fa6  add r12,#0x1
0d6fa8  movb [r13],RL2
0d6faa  mov r13,r12
0d6fac  add r12,#0x1
0d6fae  movb [r13],RL2
0d6fb0  movb RL3,0x239
0d6fb4  andb RL3,#0x1
0d6fb6  movb [r12],RL3
0d6fb8  movb RL4,#0x5
0d6fba  rets
*/
