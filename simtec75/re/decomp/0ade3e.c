// diag_tester_timeout_cb @ 0ade3e  (10 bytes)

/* CORRECTS diag_return_to_normal: this is not the $20 handler but the tester time-out. Called when
   10 ms timer 10 (0xF604, pointer 0x92E04) runs out, 5 s after the last request: sends the answer
   60 (return to normal) unasked and ends the session with 0d8fb2. A real $20 request goes straight
   to 0d8fb2 (service table 0x919FA) */

void diag_tester_timeout_cb(void)

{
  diag_send_60();
  diag_svc_20_exec();
  return;
}


/* ---- disassembly ----
0ade3e  calls 0x0ade48
0ade42  calls 0x0d8fb2
0ade46  rets
*/
