// mon_max_tq_init @ 096d1a  (74 bytes)

/* clears max-torque fault 0xFD84.11 (~0xFDF0.12), copy 0xD444 (~0xD448), excess 0xD446, cnt 0xE376
   (S75 0a8172) */

void mon_max_tq_init(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = v_mon_tq_flags;
  v_mon_tq_flags = uVar3 & 0xf7ff;
  uVar3 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar3 | 0x1000;
  uVar3 = v_mon_tq_flags;
  if ((uVar3 & 0x800) != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_tq_max = 0;
  v_mon_tq_max_cpl = 0xffff;
  sVar1 = v_mon_tq_max;
  if (sVar1 != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_max_tq_cnt = 0;
  v_mon_max_tq_cnt_cpl = 0xff;
  cVar2 = v_mon_max_tq_cnt;
  if (cVar2 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_tq_max_excess = 0;
  v_mon_tq_max_excess_cpl = 0xffff;
  sVar1 = v_mon_tq_max_excess;
  if (sVar1 != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
096d1a  bclr 0xfd84.0xb
096d1c  bset 0xfdf0.0xc
096d1e  jnb 0xfd84.0xb,0x096d26
096d22  bset 0xfd9a.0x7
096d24  bclr 0xfdf0.0xe
096d26  LAB_096d26: mov 0xd444,0xff1c
096d2a  mov 0xd448,0xff1e
096d2e  mov r4,0xd444
096d32  cmp r4,#0x0
096d34  jmpr cc_EQ,0x096d3a
096d36  bset 0xfd9a.0x7
096d38  bclr 0xfdf0.0xe
096d3a  LAB_096d3a: movb 0xe376,0xff1c
096d3e  movb 0xe377,0xff1e
096d42  movb RL4,0xe376
096d46  cmpb RL4,#0x0
096d48  jmpr cc_EQ,0x096d4e
096d4a  bset 0xfd9a.0x7
096d4c  bclr 0xfdf0.0xe
096d4e  LAB_096d4e: mov 0xd446,0xff1c
096d52  mov 0xd44a,0xff1e
096d56  mov r4,0xd446
096d5a  cmp r4,#0x0
096d5c  jmpr cc_EQ,0x096d62
096d5e  bset 0xfd9a.0x7
096d60  bclr 0xfdf0.0xe
096d62  LAB_096d62: rets
*/
