// evap_purge_task @ 0b2ed2  (16 bytes)

/* Task 0x13, every 10 ms (pointer 92f44): flips FD3A.15 and on every second call, so every 20 ms,
   runs the purge valve output 0ac646 and the purge flow calculation 0b2d0e. (Ghidra prints the
   constant in the flip as 0xfd1e; it is 0xFF1E) */

void evap_purge_task(void)

{
  ushort uVar1;
  
  uVar1 = v_drv_misc_flags >> 0xf;
  v_drv_misc_flags = v_drv_misc_flags & 0x7fff | (v_drv_misc_flags >> 0xf ^ 1) << 0xf;
  if ((bool)((byte)uVar1 ^ 1)) {
    evap_valve_pwm();
    evap_purge_flow_calc();
  }
  return;
}


/* ---- disassembly ----
0b2ed2  bxor 0xfd3a.0xf,0xfd1e.0x0
0b2ed6  jmpr cc_NN,0x0b2ee0
0b2ed8  calls 0x0ac646
0b2edc  calls 0x0b2d0e
0b2ee0  LAB_0b2ee0: rets
*/
