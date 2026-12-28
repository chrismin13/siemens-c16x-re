// evap_ctrl_task @ 0ab838  (28 bytes)

/* EVAP canister purge control (was misnamed cat_heat_task): evap_ctrl_cond_task, state machine
   0ab854, then if enabled (0xFD26.7) 0aba92/0abc5e, else evap_ctrl_reset */

void evap_ctrl_task(void)

{
  evap_ctrl_cond_task();
  evap_ctrl_state_machine();
  if ((v_evap_flags & 0x80) == 0) {
    evap_ctrl_reset();
    return;
  }
  evap_ctrl_transition();
  evap_ctrl_ramp();
  return;
}


/* ---- disassembly ----
0ab838  calls 0x0ac2e4
0ab83c  calls 0x0ab854
0ab840  jnb 0xfd26.0x7,0x0ab84e
0ab844  calls 0x0aba92
0ab848  calls 0x0abc5e
0ab84c  rets
0ab84e  LAB_0ab84e: calls 0x0ac250
0ab852  rets
*/
