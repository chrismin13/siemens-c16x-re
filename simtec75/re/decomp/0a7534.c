// mon_tq_actual_init @ 0a7534  (42 bytes)

/* WARNING: Removing unreachable block (ram,0x0a7544) */
/* WARNING: Removing unreachable block (ram,0x0a7558) */
/* init for mon_tq_actual: 0xCB6D/0xCB6E = 0 with complements */

void mon_tq_actual_init(void)

{
  v_mon_tq_actual = 0;
  DAT_00cb6f = 0xff;
  v_mon_cyl_factor = 0;
  DAT_00cb71 = 0xff;
  return;
}


/* ---- disassembly ----
0a7534  movb 0xcb6d,0xff1c
0a7538  movb 0xcb6f,0xff1e
0a753c  movb RL1,0xcb6d
0a7540  cmpb RL1,#0x0
0a7542  jmpr cc_EQ,0x0a7548
0a7544  bset 0xfd94.0x7
0a7546  bclr 0xfdfe.0xb
0a7548  LAB_0a7548: movb 0xcb6e,0xff1c
0a754c  movb 0xcb71,0xff1e
0a7550  movb RL1,0xcb6e
0a7554  cmpb RL1,#0x0
0a7556  jmpr cc_EQ,0x0a755c
0a7558  bset 0xfd94.0x7
0a755a  bclr 0xfdfe.0xb
0a755c  LAB_0a755c: rets
*/
