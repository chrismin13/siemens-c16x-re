// misf_ign_step_thresh_100ms @ 0cc53e  (50 bytes)

/* Called by sens_slow_100ms_rr (0d394c): looks up 2D map 0xF738C(0xD112, ECT) -> 0xE28B spark-step
   misfire blanking threshold */

void misf_ign_step_thresh_100ms(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  
  uVar1 = DAT_00d112;
  lib_axis_set_a_u16(0x2cc,0x3d,uVar1);
  uVar2 = v_ect;
  lib_axis_set_b_u8(0xaac,0x3d,uVar2);
  uVar2 = lib_split2d_u8(0x338c,0x3d);
  v_misf_ign_step_thr = uVar2;
  return;
}


/* ---- disassembly ----
0cc53e  mov r12,#0x2cc
0cc542  mov r13,#0x3d
0cc546  mov r14,0xd112
0cc54a  calls 0x09749e
0cc54e  mov r12,#0xaac
0cc552  mov r13,#0x3d
0cc556  movbz r14,0xe30e
0cc55a  calls 0x09738c
0cc55e  mov r12,#0x338c
0cc562  mov r13,#0x3d
0cc566  calls 0x097624
0cc56a  movb 0xe28b,RL4
0cc56e  rets
*/
