// obd_m08_supported_00 @ 0d750c  (32 bytes)

/* OBD service 08, item 00 (its only entry, pointer 90b8c, called by 0ae45e): five zero bytes = this
   ECU offers no service 08 controls. CORRECTS obd_m09_supported_zero, which put it under service 09
    */

undefined1 obd_m08_supported_00(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = 0;
  return 5;
}


/* ---- disassembly ----
0d750c  movb RL1,#0x0
0d750e  mov r13,r12
0d7510  add r12,#0x1
0d7512  movb [r13],RL1
0d7514  mov r13,r12
0d7516  add r12,#0x1
0d7518  movb [r13],RL1
0d751a  mov r13,r12
0d751c  add r12,#0x1
0d751e  movb [r13],RL1
0d7520  mov r13,r12
0d7522  add r12,#0x1
0d7524  movb [r13],RL1
0d7526  movb [r12],RL1
0d7528  movb RL4,#0x5
0d752a  rets
*/
