// obd_o2_release_fd3e14 @ 0b4d0a  (6 bytes)

/* Second permission flag of the front oxygen sensor range check (P0130, 0c3510): FD3E.14 = NOT
   FD8A.11 (ignition on) */

void obd_o2_release_fd3e14(void)

{
  v_cru_flags2 = v_cru_flags2 & 0xbfff | ((v_pwr_flags & 0x800) >> 0xb ^ 1) << 0xe;
  return;
}


/* ---- disassembly ----
0b4d0a  bmovn 0xfd3e.0xe,0xfd8a.0xb
0b4d0e  rets
*/
