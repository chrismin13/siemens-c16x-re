// thr_flt_clear_cb @ 0c7a32  (26 bytes)

/* gap function (t_flt_path clear callback for fault ids 0x3F/0x40/0x41 = P2101/P2118/P2119):
   reloads throttle fault debounce counters 0xCAD7..CAD9 from 0x70346/70333/70348 */

void thr_flt_clear_cb(void)

{
  v_thr_pos_err_deb = c_thr_deb_pos_err;
  v_thr_ctrl_err_deb = c_thr_deb_ctrl_effort;
  v_thr_limp_err_deb = c_thr_deb_spring;
  return;
}


/* ---- disassembly ----
0c7a32  movb RL1,0x346
0c7a36  movb 0xcad7,RL1
0c7a3a  movb RL2,0x333
0c7a3e  movb 0xcad9,RL2
0c7a42  movb RL3,0x348
0c7a46  movb 0xcad8,RL3
0c7a4a  rets
*/
