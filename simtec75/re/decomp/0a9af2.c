// cool_thst_diag_init @ 0a9af2  (32 bytes)

/* init for cool_thst_mode_bounds: sets FD20.3, 0xC1B0=0xCB44, 0xC1AE=0xC1AF=0x40 (-0 C),
   0xC1B1=0x80 */

void cool_thst_diag_init(void)

{
  v_mon_faults_a = v_mon_faults_a | 8;
  v_thst_amb = v_amb_temp;
  v_thst_target_min = 0x40;
  v_thst_target_max = 0x40;
  v_thst_ca60_f = 0x80;
  return;
}


/* ---- disassembly ----
0a9af2  bset 0xfd20.0x3
0a9af4  movb RL1,0xcb44
0a9af8  movb 0xc1b0,RL1
0a9afc  movb RL2,#0x40
0a9b00  movb 0xc1ae,RL2
0a9b04  movb 0xc1af,RL2
0a9b08  movb RL3,#0x80
0a9b0c  movb 0xc1b1,RL3
0a9b10  rets
*/
