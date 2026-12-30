// mon_ext_tq_init @ 094100  (74 bytes)

/* clears AT/TCU ext torque-increase fault 0xFD22.0 (~0xFDEE.1), demand 0xE095, hold 0xE096, cnt
   0xE097 (S75 0a5968) */

void mon_ext_tq_init(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar2 & 0xfffe;
  uVar2 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar2 | 2;
  uVar2 = v_mon_flags_fd22;
  if ((uVar2 & 1) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_ext_tq_hold = 0;
  v_mon_ext_tq_hold_cpl = 0xff;
  cVar1 = v_mon_ext_tq_hold;
  if (cVar1 != '\0') {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_ext_tq_cnt = 0;
  v_mon_ext_tq_cnt_cpl = 0xff;
  cVar1 = v_mon_ext_tq_cnt;
  if (cVar1 != '\0') {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_ext_tq_req = 0;
  v_mon_ext_tq_req_cpl = 0xff;
  cVar1 = v_mon_ext_tq_req;
  if (cVar1 != '\0') {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
094100  bclr 0xfd22.0x0
094102  bset 0xfdee.0x1
094104  jnb 0xfd22.0x0,0x09410c
094108  bset 0xfd9a.0x7
09410a  bclr 0xfdf0.0xe
09410c  LAB_09410c: movb 0xe096,0xff1c
094110  movb 0xe099,0xff1e
094114  movb RL4,0xe096
094118  cmpb RL4,#0x0
09411a  jmpr cc_EQ,0x094120
09411c  bset 0xfd9a.0x7
09411e  bclr 0xfdf0.0xe
094120  LAB_094120: movb 0xe097,0xff1c
094124  movb 0xe09a,0xff1e
094128  movb RL4,0xe097
09412c  cmpb RL4,#0x0
09412e  jmpr cc_EQ,0x094134
094130  bset 0xfd9a.0x7
094132  bclr 0xfdf0.0xe
094134  LAB_094134: movb 0xe095,0xff1c
094138  movb 0xe098,0xff1e
09413c  movb RL4,0xe095
094140  cmpb RL4,#0x0
094142  jmpr cc_EQ,0x094148
094144  bset 0xfd9a.0x7
094146  bclr 0xfdf0.0xe
094148  LAB_094148: rets
*/
