// obd_m06_supported_00 @ 0d6b4a  (46 bytes)

/* OBD service 06, test 00 (table 90b2a, key 00, not 01 as older text said): answers which test
   numbers exist: 01 and 02 (7022d & C0) and 20 (70235 & 01). 5 bytes */

undefined1 obd_m06_supported_00(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0;
  *(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = DAT_07022d & 0xc0;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
  *(byte *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = DAT_070235 & 1;
  return 5;
}


/* ---- disassembly ----
0d6b4a  movb RL1,#0x0
0d6b4c  mov r13,r12
0d6b4e  add r12,#0x1
0d6b50  movb [r13],RL1
0d6b52  movb RL2,0x22d
0d6b56  andb RL2,#0xc0
0d6b5a  mov r13,r12
0d6b5c  add r12,#0x1
0d6b5e  movb [r13],RL2
0d6b60  mov r13,r12
0d6b62  add r12,#0x1
0d6b64  movb [r13],RL1
0d6b66  mov r13,r12
0d6b68  add r12,#0x1
0d6b6a  movb [r13],RL1
0d6b6c  movb RL2,0x235
0d6b70  andb RL2,#0x1
0d6b72  movb [r12],RL2
0d6b74  movb RL4,#0x5
0d6b76  rets
*/
