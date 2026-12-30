// obd_simcond_thresh_init @ 0b17ba  (18 bytes)

/* Copy similar-conditions thresholds 0xF1D3D/0xF1D3E into RAM 0xC3E3/0xC3E4 */

void obd_simcond_thresh_init(void)

{
  DAT_00c3e3 = c_obd_rdy_supp_b;
  DAT_00c3e4 = c_obd_rdy_supp_c;
  return;
}


/* ---- disassembly ----
0b17ba  movb RL4,0x1d3d
0b17be  movb 0xc3e3,RL4
0b17c2  movb RL5,0x1d3e
0b17c6  movb 0xc3e4,RL5
0b17ca  rets
*/
