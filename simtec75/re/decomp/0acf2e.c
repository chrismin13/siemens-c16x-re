// thr_init @ 0acf2e  (56 bytes)

/* Throttle start values, once at start (from 0dcd76): angle 0xD0BC and fast angle 0xD0BA = cal
   0x707EA (12339 = 90 degrees, 137.1 counts per degree), angle history 0xC1F6 to 0xC1FA = 0xFF;
   starts the adaptation (0d0000), the throttle checks (0cfb08, 0c7a4c), the air-to-angle part
   (0c5770); clears the after-key-off run-down flag 0xFD28.14 and its timer 0xF640 */

void thr_init(void)

{
  v_thr_angle = c_thr_angle_max;
  v_thr_angle_fast = c_thr_angle_max;
  DAT_00c1f7 = 0xff;
  DAT_00c1fa = 0xff;
  DAT_00c1f9 = 0xff;
  DAT_00c1f8 = 0xff;
  v_thr_angle_b = 0xff;
  thr_adapt_init();
  thr_tps_diag_init();
  thr_diag_init();
  air_thr_inv_init();
  v_mon_faults_c = v_mon_faults_c & 0xbfff;
  DAT_00f640 = 0;
  return;
}


/* ---- disassembly ----
0acf2e  mov r12,0x7ea
0acf32  mov 0xd0bc,r12
0acf36  mov 0xd0ba,r12
0acf3a  movb 0xc1f7,0xff1e
0acf3e  movb 0xc1fa,0xff1e
0acf42  movb 0xc1f9,0xff1e
0acf46  movb 0xc1f8,0xff1e
0acf4a  movb 0xc1f6,0xff1e
0acf4e  calls 0x0d0000
0acf52  calls 0x0cfb08
0acf56  calls 0x0c7a4c
0acf5a  calls 0x0c5770
0acf5e  bclr 0xfd28.0xe
0acf60  mov 0xf640,0xff1c
0acf64  rets
*/
