// mon_tq_cmp_init @ 096330  (54 bytes)

/* clears core torque-check fault 0xFD84.4 (~0xFDF0.5), counter 0xE35F, tol copy 0xE360 (S75 0a58b4)
    */

void mon_tq_cmp_init(void)

{
  char cVar1;
  ushort uVar2;
  
  v_mon_tq_cmp_cnt = 0;
  v_mon_tq_cmp_cnt_cpl = 0xff;
  cVar1 = v_mon_tq_cmp_cnt;
  if (cVar1 != '\0') {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_tq_flags;
  v_mon_tq_flags = uVar2 & 0xffef;
  uVar2 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar2 | 0x20;
  uVar2 = v_mon_tq_flags;
  if ((uVar2 & 0x10) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_tq_tol = 0;
  v_mon_tq_tol_cpl = 0xff;
  cVar1 = v_mon_tq_tol;
  if (cVar1 != '\0') {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
096330  movb 0xe35f,0xff1c
096334  movb 0xe362,0xff1e
096338  movb RL4,0xe35f
09633c  cmpb RL4,#0x0
09633e  jmpr cc_EQ,0x096344
096340  bset 0xfd9a.0x7
096342  bclr 0xfdf0.0xe
096344  LAB_096344: bclr 0xfd84.0x4
096346  bset 0xfdf0.0x5
096348  jnb 0xfd84.0x4,0x096350
09634c  bset 0xfd9a.0x7
09634e  bclr 0xfdf0.0xe
096350  LAB_096350: movb 0xe360,0xff1c
096354  movb 0xe363,0xff1e
096358  movb RL4,0xe360
09635c  cmpb RL4,#0x0
09635e  jmpr cc_EQ,0x096364
096360  bset 0xfd9a.0x7
096362  bclr 0xfdf0.0xe
096364  LAB_096364: rets
*/
