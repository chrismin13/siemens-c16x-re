// ign_tq_angle_init @ 0bac8a  (14 bytes)

/* 0xC927 = 0xFF (no torque-angle cap), 0xC92A = cal 0x70307 (200 post-cut passes) */

void ign_tq_angle_init(void)

{
  v_ign_tq_angle = 0xff;
  v_ign_postcut_tmr = c_ign_postcut_passes;
  return;
}


/* ---- disassembly ----
0bac8a  movb 0xc927,0xff1e
0bac8e  movb RL1,0x307
0bac92  movb 0xc92a,RL1
0bac96  rets
*/
