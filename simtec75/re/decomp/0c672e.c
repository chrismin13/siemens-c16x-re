// sens_map_puls_reset @ 0c672e  (14 bytes)

/* engine-stop init (0d97a8): resets MAP pulsation/load stability counters 0xCA90/0xCA91 and flags
   0xFD58.1/.2 */

void sens_map_puls_reset(void)

{
  v_map_grad_ok_cnt = 0;
  v_map_thr_ok_cnt = 0;
  v_misf_map_flags = v_misf_map_flags & 0xfff9;
  return;
}


/* ---- disassembly ----
0c672e  movb 0xca90,0xff1c
0c6732  bclr 0xfd58.0x1
0c6734  movb 0xca91,0xff1c
0c6738  bclr 0xfd58.0x2
0c673a  rets
*/
