// sys_inc_d1f6 @ 0d4fba  (14 bytes)

/* Runs every 360 s (when the 1 s timer 0xF66A ends) and starts its own timer again: adds 1 to
   0xD1F6, a running-time counter in steps of 6 minutes = 0.1 h, which the fault memory uses
   (0b75cc, 0b7850) */

void sys_inc_d1f6(void)

{
  DAT_00d1f6 = DAT_00d1f6 + 1;
  v_swtmr_1s = 0x168;
  return;
}


/* ---- disassembly ----
0d4fba  sub 0xd1f6,0xff1e
0d4fbe  mov r12,#0x168
0d4fc2  mov 0xf66a,r12
0d4fc6  rets
*/
