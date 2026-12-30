// mon_cruise_check @ 0942e6  (306 bytes)

/* slot 2 (40 ms, flow 0xE3C6): gated by 0xFD58.15 & 0xFD88.5; copies 0xE4A8>>8->0xE0F2 while
   0xFD6E.3 (+hold 0xF3F47=15); checks brake/clutch/switches, ubatt 0xE382>=0xF3F5E (10.3 V), gear
   0xE013>=0xF3F24 (3); debounced 0xF3F03/0xF3F12 (1/5=200 ms) -> 0xFD2C.11 sub-code 12 (S75 0a605e)
    */

void mon_cruise_check(void)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  undefined2 uVar5;
  ushort uVar6;
  byte bVar7;
  byte bVar8;
  
  bVar7 = c_mon_cruise_hold_cnt;
  cVar4 = v_mon_flow_slot2;
  v_mon_flow_slot2 = cVar4 + '\r';
  uVar1 = v_mon_enable_flags;
  if (((uVar1 & 0x8000) != 0) && (uVar1 = v_vid_o2_flags, (uVar1 & 0x20) != 0)) {
    bVar2 = v_mon_cruise_req;
    bVar8 = v_mon_cruise_req_cpl;
    if (bVar2 != (byte)~bVar8) {
      uVar1 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar1 | 0x80;
      uVar1 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar1 & 0xbfff;
    }
    uVar5 = v_mon_flags_fd2c;
    uVar1 = v_mon_flags_fd2c;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar1 & 0x1000) >> 0xc ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 1) != 0) {
      uVar1 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar1 | 0x80;
      uVar1 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar1 & 0xbfff;
    }
    bVar2 = v_mon_cruise_hold;
    bVar8 = v_mon_cruise_hold;
    bVar3 = v_mon_cruise_hold_cpl;
    if (bVar8 != (byte)~bVar3) {
      uVar1 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar1 | 0x80;
      uVar1 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar1 & 0xbfff;
    }
    uVar1 = DAT_00fd6e;
    if ((uVar1 & 8) == 0) {
      if (bVar2 == 0) {
        bVar8 = 0;
        bVar7 = bVar2;
      }
      else {
        uVar5 = v_cru_tq_out;
        bVar8 = (byte)((ushort)uVar5 >> 8);
        bVar7 = bVar2 - 1;
      }
    }
    else {
      uVar1 = v_mon_flags_fd2c;
      if ((uVar1 & 0x800) == 0) {
        uVar1 = v_eng_thst_flags;
        if (((((uVar1 & 0x10) == 0) && (uVar1 = v_can_rx_flags_a, (uVar1 & 8) == 0)) &&
            (uVar1 = v_baro_hist_flags, (uVar1 & 0x4000) == 0)) &&
           (((uVar1 = v_can_rx_flags_b, (uVar1 & 0x80) == 0 &&
             (bVar2 = v_ubatt, c_mon_cruise_ubatt_min <= bVar2)) &&
            (bVar2 = v_tq_gear_act, c_mon_cruise_min_gear <= bVar2)))) {
          mon_cnt_dec(0xe0f4,0xe0f7);
        }
        else {
          mon_cnt_inc(0xe0f4,0xe0f7,c_mon_cruise_step,c_mon_cruise_lim);
          uVar5 = PSW;
        }
        uVar5 = v_cru_tq_out;
        bVar8 = (byte)((ushort)uVar5 >> 8);
      }
      else {
        bVar8 = 0;
        bVar7 = bVar2;
      }
    }
    v_mon_cruise_req = bVar8;
    v_mon_cruise_req_cpl = ~bVar8;
    bVar2 = v_mon_cruise_req;
    if (bVar8 != bVar2) {
      uVar1 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar1 | 0x80;
      uVar1 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar1 & 0xbfff;
    }
    v_mon_cruise_hold = bVar7;
    v_mon_cruise_hold_cpl = ~bVar7;
    bVar2 = v_mon_cruise_hold;
    if (bVar7 != bVar2) {
      uVar1 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar1 | 0x80;
      uVar1 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar1 & 0xbfff;
    }
    uVar5 = PSW;
    uVar1 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) != 0) {
      uVar1 = v_mon_flags_fd2c;
      v_mon_flags_fd2c = uVar1 | 0x800;
      uVar1 = v_mon_flags_fd2c;
      v_mon_flags_fd2c = uVar1 & 0xefff;
      uVar1 = v_mon_flags_fd2c;
      if ((uVar1 & 0x800) == 0) {
        uVar1 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar1 | 0x80;
        uVar1 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar1 & 0xbfff;
      }
    }
  }
  bVar7 = v_mon_flow_slot2;
  v_mon_flow_slot2 = bVar7 >> 2;
  return;
}


/* ---- disassembly ----
0942e6  mov [-r0],r9
0942e8  mov [-r0],r7
0942ea  mov [-r0],r6
0942ec  movb RL4,#0xd
0942ee  addb 0xe3c6,RL4
0942f2  jb 0xfd58.0xf,0x0942fa
0942f6  jmpa cc_UC,0x094406
0942fa  LAB_0942fa: jb 0xfd88.0x5,0x094302
0942fe  jmpa cc_UC,0x094406
094302  LAB_094302: movb RL4,0xe0f2
094306  movb RL4,0xe0f2
09430a  movb RL5,0xe0f5
09430e  cplb RL5
094310  cmpb RL4,RL5
094312  jmpr cc_EQ,0x094318
094314  bset 0xfd9a.0x7
094316  bclr 0xfdf0.0xe
094318  LAB_094318: mov r9,#0x0
09431a  bmov r9.0x0,0xfd2c.0xb
09431e  bmovn 0xff10.0x6,0xfd2c.0xc
094322  bcmp 0xfd2c.0xb,0xff10.0x6
094326  jnb 0xff10.0x0,0x09432e
09432a  bset 0xfd9a.0x7
09432c  bclr 0xfdf0.0xe
09432e  LAB_09432e: movb RL6,0xe0f3
094332  movb RL4,0xe0f3
094336  movb RL5,0xe0f6
09433a  cplb RL5
09433c  cmpb RL4,RL5
09433e  jmpr cc_EQ,0x094344
094340  bset 0xfd9a.0x7
094342  bclr 0xfdf0.0xe
094344  LAB_094344: jnb 0xfd6e.0x3,0x0943b2
094348  jb 0xfd2c.0xb,0x0943ae
09434c  movb RL6,0x3f47
094350  jb 0xfd1e.0x4,0x09437c
094354  mov r4,0xc946
094358  jb r4.0x3,0x09437c
09435c  jb 0xfd1c.0xe,0x09437c
094360  mov r5,0xc948
094364  jb r5.0x7,0x09437c
094368  movb RL4,0xe382
09436c  cmpb RL4,0x3f5e
094370  jmpr cc_C,0x09437c
094372  movb RL5,0xe013
094376  cmpb RL5,0x3f24
09437a  jmpr cc_NC,0x094398
09437c  LAB_09437c: mov r12,#0xe0f4
094380  mov r13,#0xe0f7
094384  movbz r14,0x3f03
094388  movbz r15,0x3f12
09438c  calls 0x094002
094390  mov r9,#0x0
094392  bmov r9.0x0,0xff10.0x6
094396  jmpr cc_UC,0x0943a4
094398  LAB_094398: mov r12,#0xe0f4
09439c  mov r13,#0xe0f7
0943a0  calls 0x094046
0943a4  LAB_0943a4: mov r4,0xe4a8
0943a8  shr r4,#0x8
0943aa  movb RL7,RL4
0943ac  jmpr cc_UC,0x0943c4
0943ae  LAB_0943ae: movb RL7,#0x0
0943b0  jmpr cc_UC,0x0943c4
0943b2  LAB_0943b2: cmpb RL6,#0x0
0943b4  jmpr cc_ULE,0x0943c2
0943b6  subb RL6,#0x1
0943b8  mov r4,0xe4a8
0943bc  shr r4,#0x8
0943be  movb RL7,RL4
0943c0  jmpr cc_UC,0x0943c4
0943c2  LAB_0943c2: movb RL7,#0x0
0943c4  LAB_0943c4: movb 0xe0f2,RL7
0943c8  movb RL4,RL7
0943ca  cplb RL4
0943cc  movb 0xe0f5,RL4
0943d0  cmpb RL7,0xe0f2
0943d4  jmpr cc_EQ,0x0943da
0943d6  bset 0xfd9a.0x7
0943d8  bclr 0xfdf0.0xe
0943da  LAB_0943da: movb 0xe0f3,RL6
0943de  movb RL4,RL6
0943e0  cplb RL4
0943e2  movb 0xe0f6,RL4
0943e6  cmpb RL6,0xe0f3
0943ea  jmpr cc_EQ,0x0943f0
0943ec  bset 0xfd9a.0x7
0943ee  bclr 0xfdf0.0xe
0943f0  LAB_0943f0: cmp r9,#0x0
0943f2  bmovn 0xff10.0x6,0xff10.0x3
0943f6  jnb 0xff10.0x6,0x094406
0943fa  bset 0xfd2c.0xb
0943fc  bclr 0xfd2c.0xc
0943fe  jb 0xfd2c.0xb,0x094406
094402  bset 0xfd9a.0x7
094404  bclr 0xfdf0.0xe
094406  LAB_094406: movbz r4,0xe3c6
09440a  shr r4,#0x2
09440c  movb 0xe3c6,RL4
094410  mov r6,[r0+]
094412  mov r7,[r0+]
094414  mov r9,[r0+]
094416  rets
*/
