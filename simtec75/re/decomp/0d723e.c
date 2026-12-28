// obd_m06_list_60 @ 0d723e  (42 bytes)

/* Mode $06, test 60: the list of supported tests 61 to 80 (switch 70229), no result */

undefined1 obd_m06_list_60(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0x60;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
  *(byte *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = DAT_070229 & 1;
  return 5;
}


/* ---- disassembly ----
0d723e  movb RL1,#0x60
0d7242  mov r13,r12
0d7244  add r12,#0x1
0d7246  movb [r13],RL1
0d7248  movb RL2,#0x0
0d724a  mov r13,r12
0d724c  add r12,#0x1
0d724e  movb [r13],RL2
0d7250  mov r13,r12
0d7252  add r12,#0x1
0d7254  movb [r13],RL2
0d7256  mov r13,r12
0d7258  add r12,#0x1
0d725a  movb [r13],RL2
0d725c  movb RL3,0x229
0d7260  andb RL3,#0x1
0d7262  movb [r12],RL3
0d7264  movb RL4,#0x5
0d7266  rets
*/
