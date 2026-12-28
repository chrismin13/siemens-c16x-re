// obd_o2_release_init @ 0b4ce0  (26 bytes)

/* Ignition on and off (0dfdb0, 0dfe0c): sets the start state of the permission flags for the oxygen
   sensor checks. FD40.0/.3 = 1 (fuel-cut checks wait until enough air has passed); FD3E.13-.15 and
   FD40.1/.2 = opposite of ignition on (FD8A.11). A set flag means 'check not allowed'. Not 'engine
   running' as the older text said */

void obd_o2_release_init(void)

{
  obd_o2_release_fd3e13();
  obd_o2_release_fd3e14();
  obd_o2_release_fd3e15();
  v_drv_flags = v_drv_flags | 1;
  obd_o2_release_fd40_1();
  obd_o2_release_fd40_2();
  v_drv_flags = v_drv_flags | 8;
  return;
}


/* ---- disassembly ----
0b4ce0  calls 0x0b4d04
0b4ce4  calls 0x0b4d0a
0b4ce8  calls 0x0b4d10
0b4cec  bset 0xfd40.0x0
0b4cee  calls 0x0b4d44
0b4cf2  calls 0x0b4d4a
0b4cf6  bset 0xfd40.0x3
0b4cf8  rets
*/
