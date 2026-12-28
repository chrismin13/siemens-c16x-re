// obd_o2_release_fd40_2 @ 0b4d4a  (6 bytes)

/* FD40.2 = NOT FD8A.11 (ignition on). Without effect: no instruction reads FD40.2 */

void obd_o2_release_fd40_2(void)

{
  v_drv_flags = v_drv_flags & 0xfffb | ((v_pwr_flags & 0x800) >> 0xb ^ 1) << 2;
  return;
}


/* ---- disassembly ----
0b4d4a  bmovn 0xfd40.0x2,0xfd8a.0xb
0b4d4e  rets
*/
