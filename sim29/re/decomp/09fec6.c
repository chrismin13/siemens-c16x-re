// eng_time_start_to_run @ 09fec6  (12 bytes)

/* Start-to-run hook (0dde06): clears crank/abort flags 0xFD1E.2/.3 & 0xFDF4.4 and zeroes crank
   segment counter 0xC92C */

void eng_time_start_to_run(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_thst_flags;
  v_eng_thst_flags = uVar1 & 0xfffb;
  uVar1 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar1 & 0xffef;
  uVar1 = v_eng_thst_flags;
  v_eng_thst_flags = uVar1 & 0xfff7;
  v_eng_sync_seg_cnt = 0;
  return;
}


/* ---- disassembly ----
09fec6  bclr 0xfd1e.0x2
09fec8  bclr 0xfdf4.0x4
09feca  bclr 0xfd1e.0x3
09fecc  mov 0xc92c,0xff1c
09fed0  rets
*/
