// cam_tgt_offset_reset @ 0c1524  (66 bytes)

/* zero cam target offsets, overrun ramps, unstick state and re-init slew limits (0c0e12) */

void cam_tgt_offset_reset(void)

{
  if (v_cam_in_struct == '\0') {
    v_cam_in_tgt_ofs = 0;
    DAT_00d528 = 0;
    DAT_00d524 = 0;
    DAT_00d531 = 0;
    DAT_00d526 = 0;
    DAT_00d532 = 0;
  }
  if (v_cam_ex_struct == '\0') {
    v_cam_ex_tgt_ofs = 0;
    DAT_00d65c = 0;
    DAT_00d658 = 0;
    DAT_00d665 = 0;
    DAT_00d65a = 0;
    DAT_00d666 = 0;
  }
  cam_tgt_rate_init();
  return;
}


/* ---- disassembly ----
0c1524  movb RL1,0xd40c
0c1528  jmpr cc_NE,0x0c1542
0c152a  mov 0xd51e,0xff1c
0c152e  movb 0xd528,0xff1c
0c1532  mov 0xd524,0xff1c
0c1536  movb 0xd531,0xff1c
0c153a  mov 0xd526,0xff1c
0c153e  movb 0xd532,0xff1c
0c1542  LAB_0c1542: movb RL1,0xd540
0c1546  jmpr cc_NE,0x0c1560
0c1548  mov 0xd652,0xff1c
0c154c  movb 0xd65c,0xff1c
0c1550  mov 0xd658,0xff1c
0c1554  movb 0xd665,0xff1c
0c1558  mov 0xd65a,0xff1c
0c155c  movb 0xd666,0xff1c
0c1560  LAB_0c1560: calls 0x0c0e12
0c1564  rets
*/
