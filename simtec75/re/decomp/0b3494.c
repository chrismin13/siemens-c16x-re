// cru_init @ 0b3494  (48 bytes)

/* cruise init: cmd=1 (off), divider 0xC7BF=9, startup delay 0xC7BE=9, clears 0xC7C0 and FD3C.5,
   calls switch/counters/state/controller/fuelcut/speed_filter init */

void cru_init(void)

{
  v_cru_cmd = 1;
  v_cru_div = 9;
  v_cru_start_delay = 9;
  v_cru_cancel_status = 0;
  v_cru_flags = v_cru_flags & 0xffdf;
  cru_switch_init();
  cru_counters_reset();
  cru_state_reset();
  cru_controller_reset();
  cru_fuelcut_gate_init();
  cru_speed_filter_init();
  return;
}


/* ---- disassembly ----
0b3494  movb RL1,#0x1
0b3496  movb 0xc7bd,RL1
0b349a  movb RL2,#0x9
0b349c  movb 0xc7bf,RL2
0b34a0  movb 0xc7be,RL2
0b34a4  movb 0xc7c0,0xff1c
0b34a8  bclr 0xfd3c.0x5
0b34aa  calls 0x0b45b4
0b34ae  calls 0x0b35a0
0b34b2  calls 0x0b3ecc
0b34b6  calls 0x0b39ba
0b34ba  calls 0x0b3e38
0b34be  calls 0x0b4bea
0b34c2  rets
*/
