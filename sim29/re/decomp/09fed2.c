// eng_time_nvm_clear @ 09fed2  (8 bytes)

/* NVM adapt-clear hook (0dde54): zeroes saved previous run-time 0xC2B0 and clears 0xFDF4.4 */

void eng_time_nvm_clear(void)

{
  ushort uVar1;
  
  v_nvm_prev_run_time = 0;
  uVar1 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
09fed2  mov 0xc2b0,0xff1c
09fed6  bclr 0xfdf4.0x4
09fed8  rets
*/
