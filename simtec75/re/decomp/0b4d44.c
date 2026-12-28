// obd_o2_release_fd40_1 @ 0b4d44  (6 bytes)

/* Allows the rear oxygen sensor range check (P0136, 0c378c) while the ignition is on: FD40.1 = NOT
   FD8A.11 */

void obd_o2_release_fd40_1(void)

{
  v_drv_flags = v_drv_flags & 0xfffd | ((v_pwr_flags & 0x800) >> 0xb ^ 1) << 1;
  return;
}


/* ---- disassembly ----
0b4d44  bmovn 0xfd40.0x1,0xfd8a.0xb
0b4d48  rets
*/
