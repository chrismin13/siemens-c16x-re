// mon_limp_rpm_init @ 09595c  (34 bytes)

/* clears limp-rpm fault 0xFD5C.3 (~0xFDEE.15) and counter 0xE2CC (~0xE2CD) (S75 0a543e) */

void mon_limp_rpm_init(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar2 & 0xfff7;
  uVar2 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar2 | 0x8000;
  uVar2 = v_mon_flags_fd5c;
  if ((uVar2 & 8) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_limp_rpm_cnt = 0;
  v_mon_limp_rpm_cnt_cpl = 0xff;
  cVar1 = v_mon_limp_rpm_cnt;
  if (cVar1 != '\0') {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
09595c  bclr 0xfd5c.0x3
09595e  bset 0xfdee.0xf
095960  jnb 0xfd5c.0x3,0x095968
095964  bset 0xfd9a.0x7
095966  bclr 0xfdf0.0xe
095968  LAB_095968: movb 0xe2cc,0xff1c
09596c  movb 0xe2cd,0xff1e
095970  movb RL4,0xe2cc
095974  cmpb RL4,#0x0
095976  jmpr cc_EQ,0x09597c
095978  bset 0xfd9a.0x7
09597a  bclr 0xfdf0.0xe
09597c  LAB_09597c: rets
*/
