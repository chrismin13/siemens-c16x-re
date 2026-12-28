// can2_mode_broadcast @ 09c288  (48 bytes)

/* Sends one mode letter ("o" on, "n" off, "p" passive, in R12) to both CAN2 upper layers (09c0c0
   and 09c06a) */

void can2_mode_broadcast(undefined1 param_1)

{
  DAT_00fb8a._0_1_ = 0x22;
  DAT_00fb8c._0_1_ = param_1;
  can2_mode_sm_b(0xfb8a);
  DAT_00fb7e = 0x22;
  DAT_00fb80 = param_1;
  can2_mode_sm_a(0xfb7e);
  return;
}


/* ---- disassembly ----
09c288  mov [-r0],r6
09c28a  mov r6,r12
09c28c  movb RL1,#0x22
09c290  movb 0xfb8a,RL1
09c294  movb 0xfb8c,RL6
09c298  mov r12,#0xfb8a
09c29c  calls 0x09c0c0
09c2a0  movb RL1,#0x22
09c2a4  movb 0xfb7e,RL1
09c2a8  movb 0xfb80,RL6
09c2ac  mov r12,#0xfb7e
09c2b0  calls 0x09c06a
09c2b4  mov r6,[r0+]
09c2b6  rets
*/
