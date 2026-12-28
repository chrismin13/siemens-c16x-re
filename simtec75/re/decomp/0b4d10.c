// obd_o2_release_fd3e15 @ 0b4d10  (6 bytes)

/* FD3E.15 = NOT FD8A.11 (ignition on). Without effect: no instruction reads FD3E.15 */

void obd_o2_release_fd3e15(void)

{
  v_cru_flags2 = v_cru_flags2 & 0x7fff | ((v_pwr_flags & 0x800) >> 0xb ^ 1) << 0xf;
  return;
}


/* ---- disassembly ----
0b4d10  bmovn 0xfd3e.0xf,0xfd8a.0xb
0b4d14  rets
*/
