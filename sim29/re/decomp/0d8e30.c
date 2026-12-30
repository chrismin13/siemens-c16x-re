// tq_cyl_cut_eff_init @ 0d8e30  (18 bytes)

/* boot init (0dd90c): sets v_tq_cyl_cut_eff (0xD384) and v_tq_cyl_cut_req_eff (0xD388) to 0x8000
   (1.0) */

void tq_cyl_cut_eff_init(void)

{
  v_tq_cyl_cut_eff = 0x8000;
  v_tq_cyl_cut_req_eff = 0x8000;
  return;
}


/* ---- disassembly ----
0d8e30  mov r4,#0x8000
0d8e34  mov 0xd384,r4
0d8e38  mov r5,#0x8000
0d8e3c  mov 0xd388,r5
0d8e40  rets
*/
