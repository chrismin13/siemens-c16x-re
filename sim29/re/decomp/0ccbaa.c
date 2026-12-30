// thr_track_diag_boot_init @ 0ccbaa  (12 bytes)

/* Boot init (0dd90c): clears 0xFD5A.4 and reloads ETC tracking-error debounce timer 0xF6D2=0xF1F00
   (94 * 5 ms) */

void thr_track_diag_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_state_flags;
  v_mon_state_flags = uVar1 & 0xffef;
  v_thr_track_deb_tmr = c_thr_track_deb;
  return;
}


/* ---- disassembly ----
0ccbaa  bclr 0xfd5a.0x4
0ccbac  mov r4,0x1f00
0ccbb0  mov 0xf6d2,r4
0ccbb4  rets
*/
