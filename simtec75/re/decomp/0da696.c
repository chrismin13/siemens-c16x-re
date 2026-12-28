// obd_heal_36_38 @ 0da696  (40 bytes)

/* At start-up (0dcf82): marks faults 0x36, 0x37, 0x38 (P2008, P2010, P2015) as not failing through
   0b7548, copies the results to FDA4.6 to .8 and clears FD82.2 */

void obd_heal_36_38(void)

{
  obd_fault_heal(0x36);
  DAT_00fda4 = DAT_00fda4 & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
  obd_fault_heal(0x37);
  DAT_00fda4 = DAT_00fda4 & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
  obd_fault_heal(0x38);
  DAT_00fda4 = DAT_00fda4 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
  DAT_00fd82 = DAT_00fd82 & 0xfffb;
  return;
}


/* ---- disassembly ----
0da696  mov r12,#0x36
0da69a  calls 0x0b7548
0da69e  bmov 0xfda4.0x6,0xfd9c.0x1
0da6a2  mov r12,#0x37
0da6a6  calls 0x0b7548
0da6aa  bmov 0xfda4.0x7,0xfd9c.0x1
0da6ae  mov r12,#0x38
0da6b2  calls 0x0b7548
0da6b6  bmov 0xfda4.0x8,0xfd9c.0x1
0da6ba  bclr 0xfd82.0x2
0da6bc  rets
*/
