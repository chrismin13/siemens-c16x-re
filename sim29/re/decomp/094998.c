// mon_task @ 094998  (262 bytes)

/* scheduler task 0x0F (0d2822, 10 ms): 4-slot dispatcher (0xE28D=0..3 -> 40 ms per check); verifies
   flow counters 0xE3C4-0xE3C7==0xD0 and 0xE3C3/0xE3C9/0xE3CA==3; toggles WDM alive bits
   0xFDBE.0-.4/.6/.7 (S75 0a644c) */

void mon_task(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  cVar1 = v_mon_slot_idx;
  if (cVar1 == '\0') {
    mon_prep();
    mon_ped2_compare();
    mon_coolant_track();
    mon_rpm_check();
    mon_idle_tq_check();
    cVar1 = v_mon_flow_slot0;
    if (cVar1 == -0x30) {
      v_mon_flow_slot0 = 3;
      uVar2 = v_mon_alive_bits;
      uVar3 = v_mon_alive_bits;
      v_mon_alive_bits = uVar3 & 0xfffd | ((uVar2 & 0x200) >> 9 ^ 1) << 1;
    }
    cVar1 = v_mon_slot_idx;
    v_mon_slot_idx = cVar1 + '\x01';
  }
  else if (cVar1 == '\x01') {
    mon_pedal_check();
    mon_load_plaus_check();
    mon_min_tq_check();
    mon_max_tq_check();
    cVar1 = v_mon_flow_slot1;
    if (cVar1 == -0x30) {
      v_mon_flow_slot1 = 3;
      uVar2 = v_mon_alive_bits;
      uVar3 = v_mon_alive_bits;
      v_mon_alive_bits = uVar3 & 0xfffb | ((uVar2 & 0x400) >> 10 ^ 1) << 2;
    }
    cVar1 = v_mon_slot_idx;
    v_mon_slot_idx = cVar1 + '\x01';
  }
  else if (cVar1 == '\x02') {
    mon_limp_rpm_check();
    mon_ext_tq_check();
    mon_cruise_check();
    mon_loss_tq_check();
    cVar1 = v_mon_flow_slot2;
    if (cVar1 == -0x30) {
      v_mon_flow_slot2 = 3;
      uVar2 = v_mon_alive_bits;
      uVar3 = v_mon_alive_bits;
      v_mon_alive_bits = uVar3 & 0xfff7 | ((uVar2 & 0x800) >> 0xb ^ 1) << 3;
    }
    cVar1 = v_mon_slot_idx;
    v_mon_slot_idx = cVar1 + '\x01';
  }
  else if (cVar1 == '\x03') {
    mon_tq_actual();
    mon_perm_tq();
    mon_tq_cmp_check();
    mon_reaction_eval();
    cVar1 = v_mon_flow_slot3;
    if (cVar1 == -0x30) {
      v_mon_flow_slot3 = 3;
      uVar4 = v_mon_alive_bits;
      uVar2 = v_mon_alive_bits;
      uVar3 = v_mon_alive_bits;
      v_mon_alive_bits = uVar3 & 0xffef | ((uVar2 & 0x1000) >> 0xc ^ 1) << 4;
    }
    mon_fault_report();
    v_mon_slot_idx = 0;
    cVar1 = v_mon_flow_aux6;
    if (cVar1 == '\x03') {
      v_mon_flow_aux6 = 3;
      uVar2 = v_mon_alive_bits;
      uVar3 = v_mon_alive_bits;
      v_mon_alive_bits = uVar3 & 0xffbf | ((uVar2 & 0x4000) >> 0xe ^ 1) << 6;
    }
    cVar1 = v_mon_flow_aux7;
    if (cVar1 == '\x03') {
      v_mon_flow_aux7 = 3;
      uVar2 = v_mon_alive_bits;
      uVar3 = v_mon_alive_bits;
      v_mon_alive_bits = uVar3 & 0xff7f | (uVar2 >> 0xf ^ 1) << 7;
    }
  }
  else {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
    v_mon_slot_idx = 0;
  }
  cVar1 = v_mon_flow_main;
  if (cVar1 == '\x03') {
    v_mon_flow_main = 3;
    uVar4 = v_mon_alive_bits;
    uVar2 = v_mon_alive_bits;
    uVar3 = v_mon_alive_bits;
    v_mon_alive_bits = uVar3 & 0xfffe | (uVar2 & 0x100) >> 8 ^ 1;
  }
  return;
}


/* ---- disassembly ----
094998  movb RL4,0xe28d
09499c  cmpb RL4,#0x0
09499e  jmpr cc_EQ,0x0949ae
0949a0  cmpb RL4,#0x1
0949a2  jmpr cc_EQ,0x0949dc
0949a4  cmpb RL4,#0x2
0949a6  jmpr cc_EQ,0x094a06
0949a8  cmpb RL4,#0x3
0949aa  jmpr cc_EQ,0x094a30
0949ac  jmpr cc_UC,0x094a82
0949ae  LAB_0949ae: calls 0x095332
0949b2  calls 0x094082
0949b6  calls 0x0960ce
0949ba  calls 0x095a22
0949be  calls 0x096590
0949c2  movb RL4,0xe3c4
0949c6  cmpb RL4,#0xd0
0949ca  jmpr cc_NE,0x0949d6
0949cc  movb RL5,#0x3
0949ce  movb 0xe3c4,RL5
0949d2  bmovn 0xfdbe.0x1,0xfdbe.0x9
0949d6  LAB_0949d6: subb 0xe28d,0xff1e
0949da  jmpr cc_UC,0x094a8a
0949dc  LAB_0949dc: calls 0x095c1e
0949e0  calls 0x09464e
0949e4  calls 0x096eac
0949e8  calls 0x096d64
0949ec  movb RL4,0xe3c5
0949f0  cmpb RL4,#0xd0
0949f4  jmpr cc_NE,0x094a00
0949f6  movb RL5,#0x3
0949f8  movb 0xe3c5,RL5
0949fc  bmovn 0xfdbe.0x2,0xfdbe.0xa
094a00  LAB_094a00: subb 0xe28d,0xff1e
094a04  jmpr cc_UC,0x094a8a
094a06  LAB_094a06: calls 0x09597e
094a0a  calls 0x09414a
094a0e  calls 0x0942e6
094a12  calls 0x096c1c
094a16  movb RL4,0xe3c6
094a1a  cmpb RL4,#0xd0
094a1e  jmpr cc_NE,0x094a2a
094a20  movb RL5,#0x3
094a22  movb 0xe3c6,RL5
094a26  bmovn 0xfdbe.0x3,0xfdbe.0xb
094a2a  LAB_094a2a: subb 0xe28d,0xff1e
094a2e  jmpr cc_UC,0x094a8a
094a30  LAB_094a30: calls 0x0961b0
094a34  calls 0x0970d2
094a38  calls 0x096366
094a3c  calls 0x094456
094a40  movb RL4,0xe3c7
094a44  cmpb RL4,#0xd0
094a48  jmpr cc_NE,0x094a54
094a4a  movb RL5,#0x3
094a4c  movb 0xe3c7,RL5
094a50  bmovn 0xfdbe.0x4,0xfdbe.0xc
094a54  LAB_094a54: calls 0x094b90
094a58  movb 0xe28d,0xff1c
094a5c  movb RL4,0xe3c9
094a60  cmpb RL4,#0x3
094a62  jmpr cc_NE,0x094a6e
094a64  movb RL5,#0x3
094a66  movb 0xe3c9,RL5
094a6a  bmovn 0xfdbe.0x6,0xfdbe.0xe
094a6e  LAB_094a6e: movb RL4,0xe3ca
094a72  cmpb RL4,#0x3
094a74  jmpr cc_NE,0x094a8a
094a76  movb RL5,#0x3
094a78  movb 0xe3ca,RL5
094a7c  bmovn 0xfdbe.0x7,0xfdbe.0xf
094a80  jmpr cc_UC,0x094a8a
094a82  LAB_094a82: bset 0xfd9a.0x7
094a84  bclr 0xfdf0.0xe
094a86  movb 0xe28d,0xff1c
094a8a  LAB_094a8a: movb RL4,0xe3c3
094a8e  cmpb RL4,#0x3
094a90  jmpr cc_NE,0x094a9c
094a92  movb RL5,#0x3
094a94  movb 0xe3c3,RL5
094a98  bmovn 0xfdbe.0x0,0xfdbe.0x8
094a9c  LAB_094a9c: rets
*/
