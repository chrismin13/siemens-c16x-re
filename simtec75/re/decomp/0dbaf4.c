// obd_p0606_check @ 0dbaf4  (28 bytes)

/* Every 10 ms straight from the scheduler (096722): reports P0606 (0x5D, symptom 1) while bit 2 of
   the processor register ISNC (F1DE, read by pointer) is set. It never reports a pass. CORRECTS
   "RAM 0xF1DE"; inferred: bit 2 means the clock circuit lost its lock or the crystal failed
   (PLLIR). The register name is from the C167CS list, the bit from the Infineon C161U addendum of
   2002, a sister chip with the same register at the same address. The C167CS manual itself would
   settle it */

void obd_p0606_check(void)

{
  if ((short)(DAT_0731de & 4) >> 2 != 0) {
    obd_fault_report(0x5d,1);
    v_flt_active_50 = v_flt_active_50 & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
  }
  return;
}


/* ---- disassembly ----
0dbaf4  mov r12,#0xf1de
0dbaf8  movb RL1,[r12]
0dbafa  and r1,#0x4
0dbafc  ashr r1,#0x2
0dbafe  jmpr cc_EQ,0x0dbb0e
0dbb00  mov r12,#0x5d
0dbb04  mov r13,#0x1
0dbb06  calls 0x0b6f98
0dbb0a  bmov 0xfda8.0xd,0xfd9c.0x1
0dbb0e  LAB_0dbb0e: rets
*/
