// tq_revlim_boot_init @ 09c87a  (10 bytes)

/* Boot init (0dd90c): initializes rev-limiter torque cap v_tq_revlim_out (0xC8BE) = c_tq_revlim_max
   (0xF20E0 = 9600 = 300 Nm) */

void tq_revlim_boot_init(void)

{
  v_tq_revlim_out = c_tq_revlim_max;
  return;
}


/* ---- disassembly ----
09c87a  mov r4,0x20e0
09c87e  mov 0xc8be,r4
09c882  rets
*/
