// thr_track_diag_kl15_init @ 0cccde  (12 bytes)

/* KL15 init (0ddb62): clears 0xFD5A.4 and reloads 0xF6D2=0xF1F00 */

void thr_track_diag_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_state_flags;
  v_mon_state_flags = uVar1 & 0xffef;
  v_thr_track_deb_tmr = c_thr_track_deb;
  return;
}


/* ---- disassembly ----
0cccde  bclr 0xfd5a.0x4
0ccce0  mov r4,0x1f00
0ccce4  mov 0xf6d2,r4
0ccce8  rets
*/
