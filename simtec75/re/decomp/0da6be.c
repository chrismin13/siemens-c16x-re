// obd_heal_2b @ 0da6be  (14 bytes)

/* At start-up (0dcf6e): marks fault 0x2B (P0230, fuel pump relay) as not failing through 0b7548 and
   copies the result to FDA2.11 */

void obd_heal_2b(void)

{
  obd_fault_heal(0x2b);
  DAT_00fda2 = DAT_00fda2 & 0xf7ff | ((v_flt_status_tmp & 2) >> 1) << 0xb;
  return;
}


/* ---- disassembly ----
0da6be  mov r12,#0x2b
0da6c2  calls 0x0b7548
0da6c6  bmov 0xfda2.0xb,0xfd9c.0x1
0da6ca  rets
*/
