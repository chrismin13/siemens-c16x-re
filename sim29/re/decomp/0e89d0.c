// io_ubatt_timer_init @ 0e89d0  (8 bytes)

/* Arms 10 ms soft-timer 6 (0xF7DE = 3 -> 30 ms) to launch periodic battery-supply plausibility task
   0x2B */

void io_ubatt_timer_init(void)

{
  DAT_00f7de = 3;
  return;
}


/* ---- disassembly ----
0e89d0  mov r4,#0x3
0e89d2  mov 0xf7de,r4
0e89d6  rets
*/
