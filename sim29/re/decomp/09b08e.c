// thr_pid_boot_init @ 09b08e  (18 bytes)

/* Boot init (0dd90c): sets previous ETC error v_thr_pid_err_prev 0xF5CA=0x7FFF and anti-windup
   timer v_thr_pid_aw_tmr 0xF5D0=cal 0xF1F02 */

void thr_pid_boot_init(void)

{
  v_thr_pid_err_prev = 0x7fff;
  v_thr_pid_aw_tmr = c_thr_pid_aw_tmr;
  return;
}


/* ---- disassembly ----
09b08e  mov r4,#0x7fff
09b092  mov 0xf5ca,r4
09b096  mov r5,0x1f02
09b09a  mov 0xf5d0,r5
09b09e  rets
*/
