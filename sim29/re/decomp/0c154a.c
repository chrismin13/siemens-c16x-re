// knk_diag_500ms_cb @ 0c154a  (12 bytes)

/* 10ms soft-timer 4 (0xF7DA) callback: sets 500ms knock diag tick 0xFD48.6 and reloads 0xF7DA = 50
   (500ms) */

void knk_diag_500ms_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_knk_flags_b;
  v_knk_flags_b = uVar1 | 0x40;
  DAT_00f7da = 0x32;
  return;
}


/* ---- disassembly ----
0c154a  bset 0xfd48.0x6
0c154c  mov r4,#0x32
0c1550  mov 0xf7da,r4
0c1554  rets
*/
