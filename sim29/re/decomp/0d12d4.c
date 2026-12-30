// sys_powerdown_eng_started @ 0d12d4  (4 bytes)

/* Start-to-run hook (0dde06): sets 0xFD66.6 (engine started in current ignition cycle) */

void sys_powerdown_eng_started(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0d12d4  bset 0xfd66.0x6
0d12d6  rets
*/
