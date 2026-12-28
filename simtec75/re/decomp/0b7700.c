// obd_dtc_clear_by_cal @ 0b7700  (32 bytes)

/* Every 100 ms (0ce842): if 70472 is not 0, clears all codes once (latch FD46.14). Does nothing
   here, 70472 = 0; meant for a tester that changes calibration while the engine runs */

void obd_dtc_clear_by_cal(void)

{
  if ((c_dtc_clear_cal != '\0') && ((DAT_00fd46 & 0x4000) == 0)) {
    obd_dtc_clear(0xff);
    DAT_00fd46 = DAT_00fd46 | 0x4000;
    return;
  }
  if (c_dtc_clear_cal == '\0') {
    DAT_00fd46 = DAT_00fd46 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
0b7700  movb RL1,0x472
0b7704  jmpr cc_EQ,0x0b7716
0b7706  jb 0xfd46.0xe,0x0b7716
0b770a  mov r12,#0xff
0b770e  calls 0x0b75cc
0b7712  bset 0xfd46.0xe
0b7714  rets
0b7716  LAB_0b7716: movb RL1,0x472
0b771a  jmpr cc_NE,0x0b771e
0b771c  bclr 0xfd46.0xe
0b771e  LAB_0b771e: rets
*/
