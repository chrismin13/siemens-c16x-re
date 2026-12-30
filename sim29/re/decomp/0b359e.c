// ign_tq_angle_init @ 0b359e  (6 bytes)

/* Cold init (0dd90c): disable torque spark cap 0xE164 = 0xFF (homolog S75 0bac8a) */

void ign_tq_angle_init(void)

{
  v_ign_tq_angle_cap = 0xff;
  return;
}


/* ---- disassembly ----
0b359e  movb 0xe164,0xff1e
0b35a2  rets
*/
