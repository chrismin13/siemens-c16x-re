// diag_buf_reset @ 0ad664  (20 bytes)

/* Makes the receive buffer the working buffer again: F40C = F40A, and the data pointers F422 and
   F424 = F40A + 1 (the first byte holds the service number). Runs after each sent answer (0ad5c0)
    */

void diag_buf_reset(void)

{
  v_isotp_buf_ptr = DAT_00f40a;
  v_diag_req_ptr = DAT_00f40a + 1;
  DAT_00f424 = DAT_00f40a + 1;
  return;
}


/* ---- disassembly ----
0ad664  mov r12,0xf40a
0ad668  mov 0xf40c,r12
0ad66c  add r12,#0x1
0ad66e  mov 0xf422,r12
0ad672  mov 0xf424,r12
0ad676  rets
*/
