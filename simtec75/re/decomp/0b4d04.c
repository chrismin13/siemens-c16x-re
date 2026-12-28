// obd_o2_release_fd3e13 @ 0b4d04  (6 bytes)

/* Allows the front oxygen sensor range check (P0130, 0c3510) while the ignition is on: FD3E.13 =
   NOT FD8A.11. Called at ignition on/off */

void obd_o2_release_fd3e13(void)

{
  v_cru_flags2 = v_cru_flags2 & 0xdfff | ((v_pwr_flags & 0x800) >> 0xb ^ 1) << 0xd;
  return;
}


/* ---- disassembly ----
0b4d04  bmovn 0xfd3e.0xd,0xfd8a.0xb
0b4d08  rets
*/
