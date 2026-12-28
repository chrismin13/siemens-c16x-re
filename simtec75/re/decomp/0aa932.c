// cam_tgt_default_a @ 0aa932  (30 bytes)

/* sets default targets 0xD506 = 70104 (216) when 0xD40C==0 and 0xD63A = 70103 (171) when 0xD540==0
    */

void cam_tgt_default_a(void)

{
  if (v_cam_in_struct == '\0') {
    DAT_00d506 = c_cam_in_park;
  }
  if (v_cam_ex_struct == '\0') {
    DAT_00d63a = c_cam_ex_park;
  }
  return;
}


/* ---- disassembly ----
0aa932  movb RL1,0xd40c
0aa936  jmpr cc_NE,0x0aa940
0aa938  movb RL2,0x104
0aa93c  movb 0xd506,RL2
0aa940  LAB_0aa940: movb RL1,0xd540
0aa944  jmpr cc_NE,0x0aa94e
0aa946  movb RL2,0x103
0aa94a  movb 0xd63a,RL2
0aa94e  LAB_0aa94e: rets
*/
