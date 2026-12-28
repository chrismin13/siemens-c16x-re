// evap_ctrl_cond_task @ 0ac2e4  (26 bytes)

/* evap condition/phase scheduler wrapper */

void evap_ctrl_cond_task(void)

{
  evap_ctrl_enable();
  evap_ctrl_phase();
  if (((v_evap_flags & 0x80) != 0) && ((v_evap_flags & 0x20) == 0)) {
    evap_ctrl_conditions();
    return;
  }
  v_evap_flags = v_evap_flags & 0xdfff;
  return;
}


/* ---- disassembly ----
0ac2e4  calls 0x0ac2fe
0ac2e8  calls 0x0ac34a
0ac2ec  jnb 0xfd26.0x7,0x0ac2fa
0ac2f0  jb 0xfd26.0x5,0x0ac2fa
0ac2f4  calls 0x0ac448
0ac2f8  rets
0ac2fa  LAB_0ac2fa: bclr 0xfd26.0xd
0ac2fc  rets
*/
