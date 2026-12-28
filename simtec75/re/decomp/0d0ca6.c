// knk_retard_copy_signed @ 0d0ca6  (62 bytes)

/* CORRECTS can_rx_signed_offsets in the coordinator TSVs: copies knock retard CA5A..CA5D and
   average CA60, minus 0x80, to CB7B..CB7E/CB7A. Nothing comes from CAN */

void knk_retard_copy_signed(void)

{
  v_knk_retard_cyl_s = v_knk_retard_cyl + -0x80;
  DAT_00cb7c = DAT_00ca5b + -0x80;
  DAT_00cb7d = DAT_00ca5c + -0x80;
  DAT_00cb7e = DAT_00ca5d + -0x80;
  v_knk_retard_avg_s = v_knk_retard_avg + -0x80;
  return;
}


/* ---- disassembly ----
0d0ca6  movb RL1,0xca5a
0d0caa  subb RL1,#0x80
0d0cae  movb 0xcb7b,RL1
0d0cb2  movb RL2,0xca5b
0d0cb6  subb RL2,#0x80
0d0cba  movb 0xcb7c,RL2
0d0cbe  movb RL3,0xca5c
0d0cc2  subb RL3,#0x80
0d0cc6  movb 0xcb7d,RL3
0d0cca  movb RL4,0xca5d
0d0cce  subb RL4,#0x80
0d0cd2  movb 0xcb7e,RL4
0d0cd6  movb RL5,0xca60
0d0cda  subb RL5,#0x80
0d0cde  movb 0xcb7a,RL5
0d0ce2  rets
*/
