// can2_nm_busoff_cb @ 09c338  (28 bytes)

/* [unused] Would add 1 to 0xCC55, clear 0xFD92.10 and send request 0x23 to can2_mode_sm_a (09c338).
   No call, jump or pointer to it in the program; real bus-off goes through 09c2ce. CORRECTS "called
   through a function pointer when the bus goes off" */

void can2_nm_busoff_cb(void)

{
  lib_inc_sat_u8(0xcc55);
  DAT_00fd92 = DAT_00fd92 & 0xfbff;
  DAT_00fb7e = 0x23;
  can2_mode_sm_a(0xfb7e);
  return;
}


/* ---- disassembly ----
09c338  mov r12,#0xcc55
09c33c  calls 0x09c326
09c340  bclr 0xfd92.0xa
09c342  movb RL1,#0x23
09c346  movb 0xfb7e,RL1
09c34a  mov r12,#0xfb7e
09c34e  calls 0x09c06a
09c352  rets
*/
