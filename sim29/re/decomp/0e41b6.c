// can_event_task @ 0e41b6  (10 bytes)

/* Called by event bit 2 handler 0x0DE032: runs can_drv_process 0e4e46 with ISR event block 0xF9D8
   (S75 0981b2) */

void can_event_task(void)

{
  can_drv_process(0xf9d8);
  return;
}


/* ---- disassembly ----
0e41b6  mov r12,#0xf9d8
0e41ba  calls 0x0e4e46
0e41be  rets
*/
