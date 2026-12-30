// thr_pid_kl15_init @ 09b888  (22 bytes)

/* KL15-on init (0ddb62): reloads anti-windup timer 0xF5D0=0xF1F02, clears peak error 0xF5C6=0x7FFF,
   sets 0xFD0E.6=1 and clears 0xFD0E.5 (5 ms rate) */

void thr_pid_kl15_init(void)

{
  ushort uVar1;
  
  v_thr_pid_aw_tmr = c_thr_pid_aw_tmr;
  v_thr_pid_err_peak = 0x7fff;
  uVar1 = v_thr_misf_flags;
  v_thr_misf_flags = uVar1 | 0x40;
  uVar1 = v_thr_misf_flags;
  v_thr_misf_flags = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
09b888  mov r4,0x1f02
09b88c  mov 0xf5d0,r4
09b890  mov r5,#0x7fff
09b894  mov 0xf5c6,r5
09b898  bset 0xfd0e.0x6
09b89a  bclr 0xfd0e.0x5
09b89c  rets
*/
