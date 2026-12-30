// tq_gear_limit_init_boot @ 0d8b22  (22 bytes)

/* boot init (0dd90c): sets v_tq_gear_lim=0x7FFF, v_tq_rpm_grad_ofs=32000, v_tq_rpm_grad_filt=0 */

void tq_gear_limit_init_boot(void)

{
  v_tq_gear_lim = 0x7fff;
  v_tq_rpm_grad_ofs = 32000;
  v_tq_rpm_grad_filt = 0;
  return;
}


/* ---- disassembly ----
0d8b22  mov r4,#0x7fff
0d8b26  mov 0xd370,r4
0d8b2a  mov r5,#0x7d00
0d8b2e  mov 0xd374,r5
0d8b32  mov 0xd372,0xff1c
0d8b36  rets
*/
