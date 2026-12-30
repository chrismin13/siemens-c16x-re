// kwp_s3_timer_stop @ 0a2c8e  (6 bytes)

/* Stops KWP2000 S3 session timeout timer (0xF818=0; called by can1_app_event_cb 0a0fd0 event 0x0C)
    */

void kwp_s3_timer_stop(void)

{
  DAT_00f818 = 0;
  return;
}


/* ---- disassembly ----
0a2c8e  mov 0xf818,0xff1c
0a2c92  rets
*/
