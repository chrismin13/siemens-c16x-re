// can2_hw_resume @ 09c1a2  (22 bytes)

/* [unused] Would set the CAN2 driver state 0xFBB0 to 0x20 (running) and hand it an empty request
   (09c1a2). No call, jump or pointer to it in the program: the listing has none and the address
   does not appear as a pointer */

void can2_hw_resume(void)

{
  v_can2_hw_state = 0x20;
  DAT_00f7d4 = 0;
  can2_hw_request(0xf7d4);
  return;
}


/* ---- disassembly ----
09c1a2  mov r12,#0x20
09c1a6  mov 0xfbb0,r12
09c1aa  movb 0xf7d4,0xff1c
09c1ae  mov r12,#0xf7d4
09c1b2  calls 0x09ba44
09c1b6  rets
*/
