// mon_load_plaus_init @ 0945a8  (166 bytes)

/* clears TPS/load faults 0xFD52.2/.3 (~0xFDEE.7/.8), PT1 load 0xE474, counters 0xE262/0xE263,
   copies 0xE25E-0xE261 (S75 0a517e) */

void mon_load_plaus_init(void)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  
  uVar3 = v_mon_flags_fd52;
  v_mon_flags_fd52 = uVar3 & 0xfffb;
  uVar3 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar3 | 0x80;
  uVar3 = v_mon_flags_fd52;
  if ((uVar3 & 4) != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_load_model_filt = 0;
  v_mon_load_model_filt_cpl = 0xffff;
  sVar2 = v_mon_load_model_filt;
  if (sVar2 != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_load_plaus_cnt = 0;
  v_mon_load_plaus_cnt_cpl = 0xff;
  cVar1 = v_mon_load_plaus_cnt;
  if (cVar1 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_load_copy = 0;
  v_mon_load_copy_cpl = 0xff;
  cVar1 = v_mon_load_copy;
  if (cVar1 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  uVar3 = v_mon_flags_fd52;
  v_mon_flags_fd52 = uVar3 & 0xfff7;
  uVar3 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar3 | 0x100;
  uVar3 = v_mon_flags_fd52;
  if ((uVar3 & 8) != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_tps_diff_cnt = 0;
  v_mon_tps_diff_cnt_cpl = 0xff;
  cVar1 = v_mon_tps_diff_cnt;
  if (cVar1 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_tps1 = 0;
  v_mon_tps1_cpl = 0xff;
  cVar1 = v_mon_tps1;
  if (cVar1 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_tps2 = 0;
  v_mon_tps2_cpl = 0xff;
  cVar1 = v_mon_tps2;
  if (cVar1 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_load_raw = 0;
  v_mon_load_raw_cpl = 0xff;
  cVar1 = v_mon_load_raw;
  if (cVar1 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
0945a8  bclr 0xfd52.0x2
0945aa  bset 0xfdee.0x7
0945ac  jnb 0xfd52.0x2,0x0945b4
0945b0  bset 0xfd9a.0x7
0945b2  bclr 0xfdf0.0xe
0945b4  LAB_0945b4: mov 0xe474,0xff1c
0945b8  mov 0xe476,0xff1e
0945bc  mov r4,0xe474
0945c0  cmp r4,#0x0
0945c2  jmpr cc_EQ,0x0945c8
0945c4  bset 0xfd9a.0x7
0945c6  bclr 0xfdf0.0xe
0945c8  LAB_0945c8: movb 0xe262,0xff1c
0945cc  movb 0xe265,0xff1e
0945d0  movb RL4,0xe262
0945d4  cmpb RL4,#0x0
0945d6  jmpr cc_EQ,0x0945dc
0945d8  bset 0xfd9a.0x7
0945da  bclr 0xfdf0.0xe
0945dc  LAB_0945dc: movb 0xe260,0xff1c
0945e0  movb 0xe264,0xff1e
0945e4  movb RL4,0xe260
0945e8  cmpb RL4,#0x0
0945ea  jmpr cc_EQ,0x0945f0
0945ec  bset 0xfd9a.0x7
0945ee  bclr 0xfdf0.0xe
0945f0  LAB_0945f0: bclr 0xfd52.0x3
0945f2  bset 0xfdee.0x8
0945f4  jnb 0xfd52.0x3,0x0945fc
0945f8  bset 0xfd9a.0x7
0945fa  bclr 0xfdf0.0xe
0945fc  LAB_0945fc: movb 0xe263,0xff1c
094600  movb 0xe266,0xff1e
094604  movb RL4,0xe263
094608  cmpb RL4,#0x0
09460a  jmpr cc_EQ,0x094610
09460c  bset 0xfd9a.0x7
09460e  bclr 0xfdf0.0xe
094610  LAB_094610: movb 0xe25e,0xff1c
094614  movb 0xe267,0xff1e
094618  movb RL4,0xe25e
09461c  cmpb RL4,#0x0
09461e  jmpr cc_EQ,0x094624
094620  bset 0xfd9a.0x7
094622  bclr 0xfdf0.0xe
094624  LAB_094624: movb 0xe25f,0xff1c
094628  movb 0xe268,0xff1e
09462c  movb RL4,0xe25f
094630  cmpb RL4,#0x0
094632  jmpr cc_EQ,0x094638
094634  bset 0xfd9a.0x7
094636  bclr 0xfdf0.0xe
094638  LAB_094638: movb 0xe261,0xff1c
09463c  movb 0xe269,0xff1e
094640  movb RL4,0xe261
094644  cmpb RL4,#0x0
094646  jmpr cc_EQ,0x09464c
094648  bset 0xfd9a.0x7
09464a  bclr 0xfdf0.0xe
09464c  LAB_09464c: rets
*/
