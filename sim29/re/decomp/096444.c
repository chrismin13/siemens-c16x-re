// mon_idle_tq_init @ 096444  (332 bytes)

/* inits idle err 0xE364=0x80 (~0xE36B), clears idle P/I faults 0xFD84.5-.9 (~0xFDF0.6-.10), state
   0xE365-0xE36A, torques/bounds 0xD428-0xD43E (S75 0a7772) */

void mon_idle_tq_init(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  
  v_mon_idle_err = 0x80;
  v_mon_idle_err_cpl = 0x7f;
  cVar2 = v_mon_idle_err;
  if (cVar2 != -0x80) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  uVar3 = v_mon_tq_flags;
  v_mon_tq_flags = uVar3 & 0xffdf;
  uVar3 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar3 | 0x40;
  uVar3 = v_mon_tq_flags;
  if ((uVar3 & 0x20) != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  uVar3 = v_mon_tq_flags;
  v_mon_tq_flags = uVar3 & 0xff7f;
  uVar3 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar3 | 0x80;
  uVar3 = v_mon_tq_flags;
  if ((uVar3 & 0x80) != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  uVar3 = v_mon_tq_flags;
  v_mon_tq_flags = uVar3 & 0xffbf;
  uVar3 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar3 | 0x100;
  uVar3 = v_mon_tq_flags;
  if ((uVar3 & 0x40) != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_p_cnt = 0;
  v_mon_idle_p_cnt_cpl = 0xff;
  cVar2 = v_mon_idle_p_cnt;
  if (cVar2 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_i_cnt = 0;
  v_mon_idle_i_cnt_cpl = 0xff;
  cVar2 = v_mon_idle_i_cnt;
  if (cVar2 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_p_tq = 0;
  v_mon_idle_p_tq_cpl = 0xffff;
  sVar1 = v_mon_idle_p_tq;
  if (sVar1 != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_i_tq = 0;
  v_mon_idle_i_tq_cpl = 0xffff;
  sVar1 = v_mon_idle_i_tq;
  if (sVar1 != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_i_allow = 0;
  v_mon_idle_i_allow_cpl = 0xffff;
  sVar1 = v_mon_idle_i_allow;
  if (sVar1 != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_p_allow = 0;
  v_mon_idle_p_allow_cpl = 0xffff;
  sVar1 = v_mon_idle_p_allow;
  if (sVar1 != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_i_ramp_step = 0;
  v_mon_idle_i_ramp_step_cpl = 0xffff;
  sVar1 = v_mon_idle_i_ramp_step;
  if (sVar1 != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_p_ramp_step = 0;
  v_mon_idle_p_ramp_step_cpl = 0xffff;
  sVar1 = v_mon_idle_p_ramp_step;
  if (sVar1 != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_p_excess = 0;
  v_mon_idle_p_excess_cpl = 0xff;
  cVar2 = v_mon_idle_p_excess;
  if (cVar2 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_i_excess = 0;
  v_mon_idle_i_excess_cpl = 0xff;
  cVar2 = v_mon_idle_i_excess;
  if (cVar2 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_p_reason = 0;
  v_mon_idle_p_reason_cpl = 0xff;
  cVar2 = v_mon_idle_p_reason;
  if (cVar2 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  v_mon_idle_i_reason = 0;
  v_mon_idle_i_reason_cpl = 0xff;
  cVar2 = v_mon_idle_i_reason;
  if (cVar2 != '\0') {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  uVar3 = v_mon_tq_flags;
  v_mon_tq_flags = uVar3 & 0xfeff;
  uVar3 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar3 | 0x200;
  uVar3 = v_mon_tq_flags;
  if ((uVar3 & 0x100) != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  uVar3 = v_mon_tq_flags;
  v_mon_tq_flags = uVar3 & 0xfdff;
  uVar3 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar3 | 0x400;
  uVar3 = v_mon_tq_flags;
  if ((uVar3 & 0x200) != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
096444  movb RL4,#0x80
096448  movb 0xe364,RL4
09644c  movb RL4,#0x7f
096450  movb 0xe36b,RL4
096454  movb RL5,0xe364
096458  cmpb RL5,#0x80
09645c  jmpr cc_EQ,0x096462
09645e  bset 0xfd9a.0x7
096460  bclr 0xfdf0.0xe
096462  LAB_096462: bclr 0xfd84.0x5
096464  bset 0xfdf0.0x6
096466  jnb 0xfd84.0x5,0x09646e
09646a  bset 0xfd9a.0x7
09646c  bclr 0xfdf0.0xe
09646e  LAB_09646e: bclr 0xfd84.0x7
096470  bset 0xfdf0.0x7
096472  jnb 0xfd84.0x7,0x09647a
096476  bset 0xfd9a.0x7
096478  bclr 0xfdf0.0xe
09647a  LAB_09647a: bclr 0xfd84.0x6
09647c  bset 0xfdf0.0x8
09647e  jnb 0xfd84.0x6,0x096486
096482  bset 0xfd9a.0x7
096484  bclr 0xfdf0.0xe
096486  LAB_096486: movb 0xe366,0xff1c
09648a  movb 0xe36c,0xff1e
09648e  movb RL4,0xe366
096492  cmpb RL4,#0x0
096494  jmpr cc_EQ,0x09649a
096496  bset 0xfd9a.0x7
096498  bclr 0xfdf0.0xe
09649a  LAB_09649a: movb 0xe369,0xff1c
09649e  movb 0xe36f,0xff1e
0964a2  movb RL4,0xe369
0964a6  cmpb RL4,#0x0
0964a8  jmpr cc_EQ,0x0964ae
0964aa  bset 0xfd9a.0x7
0964ac  bclr 0xfdf0.0xe
0964ae  LAB_0964ae: mov 0xd428,0xff1c
0964b2  mov 0xd434,0xff1e
0964b6  mov r4,0xd428
0964ba  cmp r4,#0x0
0964bc  jmpr cc_EQ,0x0964c2
0964be  bset 0xfd9a.0x7
0964c0  bclr 0xfdf0.0xe
0964c2  LAB_0964c2: mov 0xd42a,0xff1c
0964c6  mov 0xd43a,0xff1e
0964ca  mov r4,0xd42a
0964ce  cmp r4,#0x0
0964d0  jmpr cc_EQ,0x0964d6
0964d2  bset 0xfd9a.0x7
0964d4  bclr 0xfdf0.0xe
0964d6  LAB_0964d6: mov 0xd42e,0xff1c
0964da  mov 0xd43c,0xff1e
0964de  mov r4,0xd42e
0964e2  cmp r4,#0x0
0964e4  jmpr cc_EQ,0x0964ea
0964e6  bset 0xfd9a.0x7
0964e8  bclr 0xfdf0.0xe
0964ea  LAB_0964ea: mov 0xd42c,0xff1c
0964ee  mov 0xd436,0xff1e
0964f2  mov r4,0xd42c
0964f6  cmp r4,#0x0
0964f8  jmpr cc_EQ,0x0964fe
0964fa  bset 0xfd9a.0x7
0964fc  bclr 0xfdf0.0xe
0964fe  LAB_0964fe: mov 0xd432,0xff1c
096502  mov 0xd43e,0xff1e
096506  mov r4,0xd432
09650a  cmp r4,#0x0
09650c  jmpr cc_EQ,0x096512
09650e  bset 0xfd9a.0x7
096510  bclr 0xfdf0.0xe
096512  LAB_096512: mov 0xd430,0xff1c
096516  mov 0xd438,0xff1e
09651a  mov r4,0xd430
09651e  cmp r4,#0x0
096520  jmpr cc_EQ,0x096526
096522  bset 0xfd9a.0x7
096524  bclr 0xfdf0.0xe
096526  LAB_096526: movb 0xe365,0xff1c
09652a  movb 0xe36d,0xff1e
09652e  movb RL4,0xe365
096532  cmpb RL4,#0x0
096534  jmpr cc_EQ,0x09653a
096536  bset 0xfd9a.0x7
096538  bclr 0xfdf0.0xe
09653a  LAB_09653a: movb 0xe368,0xff1c
09653e  movb 0xe370,0xff1e
096542  movb RL4,0xe368
096546  cmpb RL4,#0x0
096548  jmpr cc_EQ,0x09654e
09654a  bset 0xfd9a.0x7
09654c  bclr 0xfdf0.0xe
09654e  LAB_09654e: movb 0xe367,0xff1c
096552  movb 0xe36e,0xff1e
096556  movb RL4,0xe367
09655a  cmpb RL4,#0x0
09655c  jmpr cc_EQ,0x096562
09655e  bset 0xfd9a.0x7
096560  bclr 0xfdf0.0xe
096562  LAB_096562: movb 0xe36a,0xff1c
096566  movb 0xe371,0xff1e
09656a  movb RL4,0xe36a
09656e  cmpb RL4,#0x0
096570  jmpr cc_EQ,0x096576
096572  bset 0xfd9a.0x7
096574  bclr 0xfdf0.0xe
096576  LAB_096576: bclr 0xfd84.0x8
096578  bset 0xfdf0.0x9
09657a  jnb 0xfd84.0x8,0x096582
09657e  bset 0xfd9a.0x7
096580  bclr 0xfdf0.0xe
096582  LAB_096582: bclr 0xfd84.0x9
096584  bset 0xfdf0.0xa
096586  jnb 0xfd84.0x9,0x09658e
09658a  bset 0xfd9a.0x7
09658c  bclr 0xfdf0.0xe
09658e  LAB_09658e: rets
*/
