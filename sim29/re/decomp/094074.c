// mon_ped2_init @ 094074  (14 bytes)

/* clears WDM pedal-2 compare fault 0xFD18.14 (~0xFDEE.0) and counter 0xE022 (~0xE023); called by
   mon_init 09494a (S75 0a4f7a) */

void mon_ped2_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar1 & 0xbfff;
  v_mon_ped2_cnt = 0;
  uVar1 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar1 | 1;
  v_mon_ped2_cnt_cpl = 0xff;
  return;
}


/* ---- disassembly ----
094074  bclr 0xfd18.0xe
094076  movb 0xe022,0xff1c
09407a  bset 0xfdee.0x0
09407c  movb 0xe023,0xff1e
094080  rets
*/
