// idle_ctrl_reset @ 0bb62a  (30 bytes)

/* clears idle P/D and I states: 0xC93A, 0xD3C0, 0xC93C, 0xD3BA, 0xD3B8, 0xD3D4:0xD3D2 */

void idle_ctrl_reset(void)

{
  v_idle_pd_state = 0;
  v_idle_pd_tq = 0;
  v_idle_i_state = 0;
  v_idle_err_f = 0;
  v_idle_tq_i = 0;
  v_idle_i_acc = 0;
  v_idle_i_acc_lo = 0;
  return;
}


/* ---- disassembly ----
0bb62a  movb 0xc93a,0xff1c
0bb62e  mov 0xd3c0,0xff1c
0bb632  movb 0xc93c,0xff1c
0bb636  mov 0xd3ba,0xff1c
0bb63a  mov 0xd3b8,0xff1c
0bb63e  mov 0xd3d4,0xff1c
0bb642  mov 0xd3d2,0xff1c
0bb646  rets
*/
