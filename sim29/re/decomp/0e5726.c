// can_isotp_timeout_task @ 0e5726  (6 bytes)

/* Task 0x4B: calls can_isotp_reset 0e572c on ISO-TP N_Bs/N_Cr timeout (S75 0994d4) */

void can_isotp_timeout_task(void)

{
  can_isotp_reset();
  return;
}


/* ---- disassembly ----
0e5726  calls 0x0e572c
0e572a  rets
*/
