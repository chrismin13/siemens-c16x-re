// can2_hw_offline @ 0e3666  (18 bytes)

/* CAN2 HW stop: sets C2CSR.INIT=1 (0xEE00|=1), clears status byte [R12+2]=0 (S75 09bcc8) */

void can2_hw_offline(short param_1)

{
  DAT_0f2e00 = DAT_0f2e00 | 1;
  *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0xf0000) = 0;
  return;
}


/* ---- disassembly ----
0e3666  mov r13,#0xee00
0e366a  mov r4,[r13]
0e366c  or r4,#0x1
0e366e  mov [r13],r4
0e3670  movb RL4,#0x0
0e3672  movb [r12+#0x2],RL4
0e3676  rets
*/
