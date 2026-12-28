// crk_cam_monitor @ 0b3082  (28 bytes)

/* Task 0x36, two times per engine cycle: checks the crank sensor (0b30ac), and from the second call
   after a start also the intake cam sensor (0b3198), the summary (0b336c) and the learning of the
   cam wheel reference teeth (0d4fc8). Then clears the 'cam edge seen' flag 0xFD8C.7 */

void crk_cam_monitor(void)

{
  crk_sensor_monitor();
  if ((v_crk_flags2 & 2) == 0) {
    v_crk_flags2 = v_crk_flags2 | 2;
    return;
  }
  cam_in_monitor();
  cam_fault_summary();
  diag_adapt_value_store();
  v_crk_flags = v_crk_flags & 0xff7f;
  return;
}


/* ---- disassembly ----
0b3082  calls 0x0b30ac
0b3086  jnb 0xfd8e.0x1,0x0b309a
0b308a  calls 0x0b3198
0b308e  calls 0x0b336c
0b3092  calls 0x0d4fc8
0b3096  bclr 0xfd8c.0x7
0b3098  rets
0b309a  LAB_0b309a: bset 0xfd8e.0x1
0b309c  rets
*/
