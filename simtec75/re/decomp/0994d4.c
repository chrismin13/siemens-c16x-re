// can_isotp_timeout_task @ 0994d4  (6 bytes)

/* task 0x4A: can_isotp_reset */

void can_isotp_timeout_task(void)

{
  can_isotp_reset();
  return;
}


/* ---- disassembly ----
0994d4  calls 0x0994da
0994d8  rets
*/
