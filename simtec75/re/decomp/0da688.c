// obd_heal_33 @ 0da688  (14 bytes)

/* At start-up (0dcf7e): marks fault 0x33 (P0075) as not failing through 0b7548 and copies the
   result to FDA4.3. An entry that was never confirmed is deleted */

void obd_heal_33(void)

{
  obd_fault_heal(0x33);
  DAT_00fda4 = DAT_00fda4 & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
  return;
}


/* ---- disassembly ----
0da688  mov r12,#0x33
0da68c  calls 0x0b7548
0da690  bmov 0xfda4.0x3,0xfd9c.0x1
0da694  rets
*/
