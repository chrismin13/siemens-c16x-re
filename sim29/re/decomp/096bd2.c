// mon_loss_tq_init @ 096bd2  (74 bytes)

/* clears loss-torque fault 0xFD84.10 (~0xFDF0.11), copy 0xD440 (~0xD442), cnt 0xE372, margin 0xE373
   (S75 0a7e68) */

void mon_loss_tq_init(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = v_mon_tq_flags;
  v_mon_tq_flags = uVar3 & 0xfbff;
  uVar3 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar3 | 0x800;
  uVar3 = v_mon_tq_flags;
  if ((uVar3 & 0x400) != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_loss_tq = 0;
  v_mon_loss_tq_cpl = 0xffff;
  sVar1 = v_mon_loss_tq;
  if (sVar1 != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_loss_tq_cnt = 0;
  v_mon_loss_tq_cnt_cpl = 0xff;
  cVar2 = v_mon_loss_tq_cnt;
  if (cVar2 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_loss_tq_margin = 0;
  v_mon_loss_tq_margin_cpl = 0xff;
  cVar2 = v_mon_loss_tq_margin;
  if (cVar2 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
096bd2  bclr 0xfd84.0xa
096bd4  bset 0xfdf0.0xb
096bd6  jnb 0xfd84.0xa,0x096bde
096bda  bset 0xfd9a.0x7
096bdc  bclr 0xfdf0.0xe
096bde  LAB_096bde: mov 0xd440,0xff1c
096be2  mov 0xd442,0xff1e
096be6  mov r4,0xd440
096bea  cmp r4,#0x0
096bec  jmpr cc_EQ,0x096bf2
096bee  bset 0xfd9a.0x7
096bf0  bclr 0xfdf0.0xe
096bf2  LAB_096bf2: movb 0xe372,0xff1c
096bf6  movb 0xe374,0xff1e
096bfa  movb RL4,0xe372
096bfe  cmpb RL4,#0x0
096c00  jmpr cc_EQ,0x096c06
096c02  bset 0xfd9a.0x7
096c04  bclr 0xfdf0.0xe
096c06  LAB_096c06: movb 0xe373,0xff1c
096c0a  movb 0xe375,0xff1e
096c0e  movb RL4,0xe373
096c12  cmpb RL4,#0x0
096c14  jmpr cc_EQ,0x096c1a
096c16  bset 0xfd9a.0x7
096c18  bclr 0xfdf0.0xe
096c1a  LAB_096c1a: rets
*/
