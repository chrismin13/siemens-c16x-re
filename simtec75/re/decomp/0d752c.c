// obd_m09_supported_00 @ 0d752c  (44 bytes)

/* OBD service 09, item 00 (pointer 90b94): which vehicle information exists, 7023f & 54 = 02 VIN,
   04 calibration ID, 06 check numbers. Sets the reply length to 6 */

void obd_m09_supported_00(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0;
  *(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = DAT_07023f & 0x54;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = 0;
  v_diag_len = 6;
  return;
}


/* ---- disassembly ----
0d752c  movb RL1,#0x0
0d752e  mov r13,r12
0d7530  add r12,#0x1
0d7532  movb [r13],RL1
0d7534  movb RL2,0x23f
0d7538  andb RL2,#0x54
0d753c  mov r13,r12
0d753e  add r12,#0x1
0d7540  movb [r13],RL2
0d7542  mov r13,r12
0d7544  add r12,#0x1
0d7546  movb [r13],RL1
0d7548  mov r13,r12
0d754a  add r12,#0x1
0d754c  movb [r13],RL1
0d754e  movb [r12],RL1
0d7550  mov r12,#0x6
0d7552  mov 0xf428,r12
0d7556  rets
*/
