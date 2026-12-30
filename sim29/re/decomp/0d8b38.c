// tq_gear_limit_init_kl15 @ 0d8b38  (22 bytes)

/* KL15-on init (0ddb62): sets v_tq_gear_lim=0x7FFF, v_tq_rpm_grad_ofs=32000, v_tq_rpm_grad_filt=0
    */

void tq_gear_limit_init_kl15(void)

{
  v_tq_gear_lim = 0x7fff;
  v_tq_rpm_grad_ofs = 32000;
  v_tq_rpm_grad_filt = 0;
  return;
}


/* ---- disassembly ----
0d8b38  mov r4,#0x7fff
0d8b3c  mov 0xd370,r4
0d8b40  mov r5,#0x7d00
0d8b44  mov 0xd374,r5
0d8b48  mov 0xd372,0xff1c
0d8b4c  rets
*/
