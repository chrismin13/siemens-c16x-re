// obd_m06_list_40 @ 0d7060  (50 bytes)

/* Mode $06, test 40: the list of supported tests 41 to 60 (switches 7023a and 70225), no result */

undefined1 obd_m06_list_40(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0x40;
  *(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = DAT_07023a & 0xc0;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
  *(byte *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = DAT_070225 & 1;
  return 5;
}


/* ---- disassembly ----
0d7060  movb RL1,#0x40
0d7064  mov r13,r12
0d7066  add r12,#0x1
0d7068  movb [r13],RL1
0d706a  movb RL2,0x23a
0d706e  andb RL2,#0xc0
0d7072  mov r13,r12
0d7074  add r12,#0x1
0d7076  movb [r13],RL2
0d7078  movb RL2,#0x0
0d707a  mov r13,r12
0d707c  add r12,#0x1
0d707e  movb [r13],RL2
0d7080  mov r13,r12
0d7082  add r12,#0x1
0d7084  movb [r13],RL2
0d7086  movb RL3,0x225
0d708a  andb RL3,#0x1
0d708c  movb [r12],RL3
0d708e  movb RL4,#0x5
0d7090  rets
*/
