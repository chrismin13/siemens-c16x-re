// mon_task @ 0a644c  (286 bytes)

/* scheduler task 0x58 (10 ms Q1 after 200 ms start delay 0xCC60): runs mon_ext_tq_check every call
   + 1 of 4 slots (0xCA9E) -> each check every 40 ms; validates flow counters 0xCF04-0xCF08 (0xD0)
   and toggles alive bits 0xFDEE.0-.7 vs external WDM bits 8-15 */

void mon_task(void)

{
  char cVar1;
  
  cVar1 = v_mon_slot + '\x01';
  if (v_mon_slot == '\0') {
    v_mon_slot = cVar1;
    mon_prep();
    mon_ped2_compare();
    mon_coolant_track();
    mon_rpm_check();
    mon_idle_tq_check();
    if (v_mon_flow_cnt0 == -0x30) {
      v_mon_flow_cnt0 = '\x03';
      v_mon_alive_bits = v_mon_alive_bits & 0xfffd | ((v_mon_alive_bits & 0x200) >> 9 ^ 1) << 1;
    }
  }
  else if (v_mon_slot == '\x01') {
    v_mon_slot = cVar1;
    mon_pedal_check();
    mon_load_plaus_check();
    mon_min_tq_check();
    mon_max_tq_check();
    if (v_mon_flow_cnt1 == -0x30) {
      v_mon_flow_cnt1 = '\x03';
      v_mon_alive_bits = v_mon_alive_bits & 0xfffb | ((v_mon_alive_bits & 0x400) >> 10 ^ 1) << 2;
    }
  }
  else if (v_mon_slot == '\x02') {
    v_mon_slot = cVar1;
    mon_limp_rpm_check();
    v_mon_flow_cnt2 = (v_mon_flow_cnt2 + '\a') * '\x02';
    mon_cruise_check();
    mon_loss_tq_check();
    if (v_mon_flow_cnt2 == -0x30) {
      v_mon_flow_cnt2 = '\x03';
      v_mon_alive_bits = v_mon_alive_bits & 0xfff7 | ((v_mon_alive_bits & 0x800) >> 0xb ^ 1) << 3;
    }
  }
  else if (v_mon_slot == '\x03') {
    v_mon_slot = cVar1;
    mon_ign_ref();
    mon_tq_actual();
    mon_perm_tq();
    mon_tq_cmp_check();
    mon_reaction_eval();
    if (v_mon_flow_cnt3 == -0x30) {
      v_mon_flow_cnt3 = '\x03';
      v_mon_alive_bits = v_mon_alive_bits & 0xffef | ((v_mon_alive_bits & 0x1000) >> 0xc ^ 1) << 4;
    }
    mon_fault_report();
    v_mon_slot = '\0';
    if (DAT_00cf0a == '\x03') {
      DAT_00cf0a = '\x03';
      v_mon_alive_bits = v_mon_alive_bits & 0xffbf | ((v_mon_alive_bits & 0x4000) >> 0xe ^ 1) << 6;
    }
    if (DAT_00cf0b == '\x03') {
      DAT_00cf0b = '\x03';
      v_mon_alive_bits = v_mon_alive_bits & 0xff7f | (v_mon_alive_bits >> 0xf ^ 1) << 7;
    }
  }
  else {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    v_mon_slot = '\0';
  }
  mon_ext_tq_check();
  if (DAT_00cf04 == '\x10') {
    DAT_00cf04 = '\x03';
    v_mon_alive_bits = v_mon_alive_bits & 0xfffe | (v_mon_alive_bits & 0x100) >> 8 ^ 1;
  }
  return;
}


/* ---- disassembly ----
0a644c  movb RL1,0xca9e
0a6450  subb 0xca9e,0xff1e
0a6454  cmpb RL1,#0x0
0a6456  jmpr cc_EQ,0x0a646a
0a6458  cmpb RL1,#0x1
0a645a  jmpr cc_EQ,0x0a6498
0a645c  cmpb RL1,#0x2
0a645e  jmpr cc_EQ,0x0a64c2
0a6460  cmpb RL1,#0x3
0a6462  jmpa cc_EQ,0x0a64f2
0a6466  jmpa cc_UC,0x0a6548
0a646a  LAB_0a646a: calls 0x0a6a92
0a646e  calls 0x0a4f88
0a6472  calls 0x0a580a
0a6476  calls 0x0a5506
0a647a  calls 0x0a78ca
0a647e  movb RL1,0xcf05
0a6482  cmpb RL1,#0xd0
0a6486  jmpa cc_NE,0x0a6550
0a648a  movb RL2,#0x3
0a648c  movb 0xcf05,RL2
0a6490  bmovn 0xfdee.0x1,0xfdee.0x9
0a6494  jmpa cc_UC,0x0a6550
0a6498  LAB_0a6498: calls 0x0a560c
0a649c  calls 0x0a51e8
0a64a0  calls 0x0a82d2
0a64a4  calls 0x0a81a8
0a64a8  movb RL1,0xcf06
0a64ac  cmpb RL1,#0xd0
0a64b0  jmpa cc_NE,0x0a6550
0a64b4  movb RL2,#0x3
0a64b6  movb 0xcf06,RL2
0a64ba  bmovn 0xfdee.0x2,0xfdee.0xa
0a64be  jmpa cc_UC,0x0a6550
0a64c2  LAB_0a64c2: calls 0x0a5460
0a64c6  movb RL1,#0x7
0a64c8  addb 0xcf07,RL1
0a64cc  movb RL2,0xcf07
0a64d0  addb 0xcf07,RL2
0a64d4  calls 0x0a605e
0a64d8  calls 0x0a7ed8
0a64dc  movb RL1,0xcf07
0a64e0  cmpb RL1,#0xd0
0a64e4  jmpr cc_NE,0x0a6550
0a64e6  movb RL2,#0x3
0a64e8  movb 0xcf07,RL2
0a64ec  bmovn 0xfdee.0x3,0xfdee.0xb
0a64f0  jmpr cc_UC,0x0a6550
0a64f2  LAB_0a64f2: calls 0x0a7398
0a64f6  calls 0x0a755e
0a64fa  calls 0x0a8634
0a64fe  calls 0x0a58c2
0a6502  calls 0x0a5040
0a6506  movb RL1,0xcf08
0a650a  cmpb RL1,#0xd0
0a650e  jmpr cc_NE,0x0a651a
0a6510  movb RL2,#0x3
0a6512  movb 0xcf08,RL2
0a6516  bmovn 0xfdee.0x4,0xfdee.0xc
0a651a  LAB_0a651a: calls 0x0a657c
0a651e  movb 0xca9e,0xff1c
0a6522  movb RL1,0xcf0a
0a6526  cmpb RL1,#0x3
0a6528  jmpr cc_NE,0x0a6534
0a652a  movb RL2,#0x3
0a652c  movb 0xcf0a,RL2
0a6530  bmovn 0xfdee.0x6,0xfdee.0xe
0a6534  LAB_0a6534: movb RL1,0xcf0b
0a6538  cmpb RL1,#0x3
0a653a  jmpr cc_NE,0x0a6550
0a653c  movb RL2,#0x3
0a653e  movb 0xcf0b,RL2
0a6542  bmovn 0xfdee.0x7,0xfdee.0xf
0a6546  jmpr cc_UC,0x0a6550
0a6548  LAB_0a6548: bset 0xfd94.0x7
0a654a  bclr 0xfdfe.0xb
0a654c  movb 0xca9e,0xff1c
0a6550  LAB_0a6550: calls 0x0a5a72
0a6554  movb RL1,0xcf04
0a6558  cmpb RL1,#0x10
0a655c  jmpr cc_NE,0x0a6568
0a655e  movb RL2,#0x3
0a6560  movb 0xcf04,RL2
0a6564  bmovn 0xfdee.0x0,0xfdee.0x8
0a6568  LAB_0a6568: rets
*/
