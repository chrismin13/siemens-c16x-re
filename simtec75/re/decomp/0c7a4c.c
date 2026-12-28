// thr_diag_init @ 0c7a4c  (26 bytes)

/* called by thr_init (0acf2e): loads throttle fault debounce counters 0xCAD7 (0x70346), 0xCAD9
   (0x70333), 0xCAD8 (0x70348) */

void thr_diag_init(void)

{
  v_thr_pos_err_deb = c_thr_deb_pos_err;
  v_thr_ctrl_err_deb = c_thr_deb_ctrl_effort;
  v_thr_limp_err_deb = c_thr_deb_spring;
  return;
}


/* ---- disassembly ----
0c7a4c  movb RL1,0x346
0c7a50  movb 0xcad7,RL1
0c7a54  movb RL2,0x333
0c7a58  movb 0xcad9,RL2
0c7a5c  movb RL3,0x348
0c7a60  movb 0xcad8,RL3
0c7a64  rets
*/
