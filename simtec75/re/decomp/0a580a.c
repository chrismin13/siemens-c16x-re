// mon_coolant_track @ 0a580a  (170 bytes)

/* WARNING: Removing unreachable block (ram,0x0a588e) */
/* WARNING: Removing unreachable block (ram,0x0a58a4) */
/* slot 0 (40 ms): when 0xFD5C.6, 0xC1F1 tracks 0xCB55 (or substitute 0xCB56 if 0xCB56 >
   0x73A48=59.25 C and 0xCB55 < 0x73A49=-9.75 C) rate-limited by 0x73A47 (13 = 9.75 C) every
   0x73A44+1 (13 passes = 520 ms) */

void mon_coolant_track(void)

{
  byte bVar1;
  
  v_mon_flow_cnt0 = v_mon_flow_cnt0 + '\a';
  if (v_mon_coolant != (byte)~DAT_00c1f3) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_coolant_tmr != (byte)~DAT_00c1f4) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) == 0) {
    v_mon_coolant_tmr = 0;
    v_mon_coolant = v_ect;
  }
  else {
    bVar1 = v_ect;
    if ((c_mon_coolant_sub_min < v_ect_sub) && (bVar1 = v_ect_sub, c_mon_coolant_meas_max <= v_ect))
    {
      bVar1 = v_ect;
    }
    if (v_mon_coolant_tmr == 0) {
      v_mon_coolant = lib_ratelim_u16(bVar1,v_mon_coolant,c_mon_coolant_step);
      v_mon_coolant_tmr = c_mon_coolant_period;
    }
    else {
      v_mon_coolant_tmr = v_mon_coolant_tmr - 1;
    }
  }
  DAT_00c1f4 = ~v_mon_coolant_tmr;
  DAT_00c1f3 = ~v_mon_coolant;
  v_mon_flow_cnt0 = v_mon_flow_cnt0 * '\x02';
  return;
}


/* ---- disassembly ----
0a580a  mov [-r0],r6
0a580c  movb RL1,#0x7
0a580e  addb 0xcf05,RL1
0a5812  movb RL6,0xc1f1
0a5816  movb RL2,0xc1f1
0a581a  movb RL3,0xc1f3
0a581e  cplb RL3
0a5820  cmpb RL2,RL3
0a5822  jmpr cc_EQ,0x0a5828
0a5824  bset 0xfd94.0x7
0a5826  bclr 0xfdfe.0xb
0a5828  LAB_0a5828: movb RL1,0xc1f2
0a582c  movb RL2,0xc1f2
0a5830  movb RL3,0xc1f4
0a5834  cplb RL3
0a5836  cmpb RL2,RL3
0a5838  jmpr cc_EQ,0x0a583e
0a583a  bset 0xfd94.0x7
0a583c  bclr 0xfdfe.0xb
0a583e  LAB_0a583e: jnb 0xfd5c.0x6,0x0a5876
0a5842  movb RL3,0xcb55
0a5846  movb RL2,0xcb56
0a584a  cmpb RL2,0x3a48
0a584e  jmpr cc_ULE,0x0a5858
0a5850  cmpb RL3,0x3a49
0a5854  jmpr cc_NC,0x0a5858
0a5856  movb RL3,RL2
0a5858  LAB_0a5858: cmpb RL1,#0x0
0a585a  jmpr cc_NE,0x0a5872
0a585c  mov r3,r3
0a585e  movbz r12,RL3
0a5860  movbz r13,RL6
0a5862  movbz r14,0x3a47
0a5866  calls 0x0a47b2
0a586a  movb RL6,RL4
0a586c  movb RL1,0x3a44
0a5870  jmpr cc_UC,0x0a587c
0a5872  LAB_0a5872: subb RL1,#0x1
0a5874  jmpr cc_UC,0x0a587c
0a5876  LAB_0a5876: movb RL6,0xcb55
0a587a  movb RL1,#0x0
0a587c  LAB_0a587c: movb 0xc1f2,RL1
0a5880  movb RL2,RL1
0a5882  cplb RL2
0a5884  movb 0xc1f4,RL2
0a5888  cmpb RL1,0xc1f2
0a588c  jmpr cc_EQ,0x0a5892
0a588e  bset 0xfd94.0x7
0a5890  bclr 0xfdfe.0xb
0a5892  LAB_0a5892: movb 0xc1f1,RL6
0a5896  movb RL1,RL6
0a5898  cplb RL1
0a589a  movb 0xc1f3,RL1
0a589e  cmpb RL6,0xc1f1
0a58a2  jmpr cc_EQ,0x0a58a8
0a58a4  bset 0xfd94.0x7
0a58a6  bclr 0xfdfe.0xb
0a58a8  LAB_0a58a8: movb RL6,0xcf05
0a58ac  addb 0xcf05,RL6
0a58b0  mov r6,[r0+]
0a58b2  rets
*/
