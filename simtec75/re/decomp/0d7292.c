// obd_m06_list_a0 @ 0d7292  (44 bytes)

/* Mode $06, test A0: the list of supported misfire tests A1 to A5 (switch 7022f), no result */

undefined1 obd_m06_list_a0(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0xa0;
  *(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = DAT_07022f & 0xf8;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = 0;
  return 5;
}


/* ---- disassembly ----
0d7292  movb RL1,#0xa0
0d7296  mov r13,r12
0d7298  add r12,#0x1
0d729a  movb [r13],RL1
0d729c  movb RL2,0x22f
0d72a0  andb RL2,#0xf8
0d72a4  mov r13,r12
0d72a6  add r12,#0x1
0d72a8  movb [r13],RL2
0d72aa  movb RL2,#0x0
0d72ac  mov r13,r12
0d72ae  add r12,#0x1
0d72b0  movb [r13],RL2
0d72b2  mov r13,r12
0d72b4  add r12,#0x1
0d72b6  movb [r13],RL2
0d72b8  movb [r12],RL2
0d72ba  movb RL4,#0x5
0d72bc  rets
*/
