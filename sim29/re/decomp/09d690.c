// ac_relay_probe_reset @ 09d690  (6 bytes)

/* Adaptation reset hook (09b054): clears A/C relay probe flags v_mon_flags_fd18.1/.2 */

void ac_relay_probe_reset(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar1 & 0xfffb;
  uVar1 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar1 & 0xfffd;
  return;
}


/* ---- disassembly ----
09d690  bclr 0xfd18.0x2
09d692  bclr 0xfd18.0x1
09d694  rets
*/
