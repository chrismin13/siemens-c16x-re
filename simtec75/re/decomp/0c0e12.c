// cam_tgt_rate_init @ 0c0e12  (66 bytes)

/* init cam target enable flags (D529/D65D) and max slew rates (0xFFFF) */

void cam_tgt_rate_init(void)

{
  if (v_cam_in_struct == '\0') {
    DAT_00d529 = 1;
    DAT_00d52f = 1;
    DAT_00d52e = 1;
    DAT_00d533 = 1;
    v_cam_in_slew_adv = 0xffff;
    v_cam_in_slew_ret = 0xffff;
  }
  if (v_cam_ex_struct == '\0') {
    DAT_00d65d = 1;
    DAT_00d663 = 1;
    DAT_00d662 = 1;
    DAT_00d667 = 1;
    v_cam_ex_slew_ret = 0xffff;
    v_cam_ex_slew_adv = 0xffff;
  }
  return;
}


/* ---- disassembly ----
0c0e12  movb RL1,0xd40c
0c0e16  jmpr cc_NE,0x0c0e32
0c0e18  movb RL2,#0x1
0c0e1a  movb 0xd529,RL2
0c0e1e  movb 0xd52f,RL2
0c0e22  movb 0xd52e,RL2
0c0e26  movb 0xd533,RL2
0c0e2a  mov 0xd52a,0xff1e
0c0e2e  mov 0xd52c,0xff1e
0c0e32  LAB_0c0e32: movb RL1,0xd540
0c0e36  jmpr cc_NE,0x0c0e52
0c0e38  movb RL2,#0x1
0c0e3a  movb 0xd65d,RL2
0c0e3e  movb 0xd663,RL2
0c0e42  movb 0xd662,RL2
0c0e46  movb 0xd667,RL2
0c0e4a  mov 0xd65e,0xff1e
0c0e4e  mov 0xd660,0xff1e
0c0e52  LAB_0c0e52: rets
*/
