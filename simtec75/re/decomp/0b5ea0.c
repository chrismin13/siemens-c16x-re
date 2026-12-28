// obd_inhibit_init @ 0b5ea0  (14 bytes)

/* Start-up values of the flags that say which fault checks may run (from 0dcf5a): FD44.0-.2 = 1
   (allowed), FD44.3 = 0, FD42.15 = 0, FD44.7 = 1 (work it out again) */

void obd_inhibit_init(void)

{
  v_drv_flags2 = v_drv_flags2 & 0x7fff;
  v_obd_mon_inhibit = v_obd_mon_inhibit & 0xfff7 | 0x87;
  return;
}


/* ---- disassembly ----
0b5ea0  bclr 0xfd42.0xf
0b5ea2  bset 0xfd44.0x0
0b5ea4  bset 0xfd44.0x1
0b5ea6  bset 0xfd44.0x2
0b5ea8  bclr 0xfd44.0x3
0b5eaa  bset 0xfd44.0x7
0b5eac  rets
*/
