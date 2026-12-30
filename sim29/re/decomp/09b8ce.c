// thr_cutoff_flag_kl15 @ 09b8ce  (6 bytes)

/* KL15-on init (0ddb62): copies L2 safety cutoff bit v_mon_state_flags.4 (0xFD5A.4) -> 0xFD0E.9 */

void thr_cutoff_flag_kl15(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_thr_misf_flags;
  uVar3 = v_mon_state_flags;
  uVar2 = v_thr_misf_flags;
  v_thr_misf_flags = uVar2 & 0xfdff | ((uVar3 & 0x10) >> 4) << 9;
  return;
}


/* ---- disassembly ----
09b8ce  bmov 0xfd0e.0x9,0xfd5a.0x4
09b8d2  rets
*/
