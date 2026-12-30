// mon_tq_cmp_check @ 096366  (222 bytes)

/* slot 3 (40 ms, flow 0xE3C7): CORE torque comparison: excess 0xE361 = sat(actual 0xE350 - perm_hi
   0xD46B); tol 0xE360 = split2d 0xFF76E(rpm 0xFF57B, perm 0xFF5DF); excess>tol debounced
   0xF3F0F/0xF3F1E (1/12=480 ms) -> 0xFD84.4 -> light reaction + DTC 0x24 (S75 0a58c2) */

void mon_tq_cmp_check(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  char cVar4;
  ushort uVar5;
  ushort uVar6;
  byte bVar7;
  byte bVar8;
  
  cVar4 = v_mon_flow_slot3;
  v_mon_flow_slot3 = cVar4 + '\r';
  uVar5 = v_mon_cpl_bits_b;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | ((uVar5 & 0x20) >> 5 ^ 1) << 6;
  uVar5 = PSW;
  if ((uVar5 & 1) != 0) {
    uVar5 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar5 | 0x80;
    uVar5 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar5 & 0xbfff;
  }
  bVar3 = v_mon_tq_cmp_cnt;
  bVar7 = v_mon_tq_cmp_cnt_cpl;
  if (bVar3 != (byte)~bVar7) {
    uVar5 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar5 | 0x80;
    uVar5 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar5 & 0xbfff;
  }
  bVar3 = v_mon_tq_tol;
  bVar7 = v_mon_tq_tol_cpl;
  if (bVar3 != (byte)~bVar7) {
    uVar5 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar5 | 0x80;
    uVar5 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar5 & 0xbfff;
  }
  uVar5 = v_mon_enable_flags;
  if ((uVar5 & 0x8000) != 0) {
    uVar2 = v_mon_tq_actual;
    uVar1 = v_mon_perm_tq._1_1_;
    bVar7 = lib_sub_sat_u8(uVar2,uVar1);
    v_mon_tq_excess = bVar7;
    uVar1 = v_mon_rpm;
    lib_axis_set_a_u8(0x357b,0x3f,uVar1);
    uVar1 = v_mon_perm_tq._1_1_;
    lib_axis_set_b_u8(0x35df,0x3f,uVar1);
    bVar8 = lib_split2d_u8(0x376e,0x3f);
    v_mon_tq_tol = bVar8;
    v_mon_tq_tol_cpl = ~bVar8;
    bVar3 = v_mon_tq_tol;
    if (bVar8 != bVar3) {
      uVar5 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar5 | 0x80;
      uVar5 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar5 & 0xbfff;
    }
    if (bVar8 < bVar7) {
      mon_cnt_inc(0xe35f,0xe362,c_mon_tq_cmp_step,c_mon_tq_cmp_lim);
      uVar5 = PSW;
      if ((uVar5 & 0x40) != 0) {
        uVar5 = v_mon_tq_flags;
        v_mon_tq_flags = uVar5 | 0x10;
        uVar5 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar5 & 0xffdf;
        uVar5 = v_mon_tq_flags;
        if ((uVar5 & 0x10) == 0) {
          uVar5 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar5 | 0x80;
          uVar5 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar5 & 0xbfff;
        }
      }
    }
    else {
      mon_cnt_dec(0xe35f,0xe362);
    }
  }
  bVar3 = v_mon_flow_slot3;
  v_mon_flow_slot3 = bVar3 >> 2;
  return;
}


/* ---- disassembly ----
096366  mov [-r0],r7
096368  mov [-r0],r6
09636a  movb RL4,#0xd
09636c  addb 0xe3c7,RL4
096370  bmovn 0xff10.0x6,0xfdf0.0x5
096374  bcmp 0xfd84.0x4,0xff10.0x6
096378  jnb 0xff10.0x0,0x096380
09637c  bset 0xfd9a.0x7
09637e  bclr 0xfdf0.0xe
096380  LAB_096380: movb RL4,0xe35f
096384  movb RL5,0xe362
096388  cplb RL5
09638a  cmpb RL4,RL5
09638c  jmpr cc_EQ,0x096392
09638e  bset 0xfd9a.0x7
096390  bclr 0xfdf0.0xe
096392  LAB_096392: movb RL4,0xe360
096396  movb RL5,0xe363
09639a  cplb RL5
09639c  cmpb RL4,RL5
09639e  jmpr cc_EQ,0x0963a4
0963a0  bset 0xfd9a.0x7
0963a2  bclr 0xfdf0.0xe
0963a4  LAB_0963a4: jnb 0xfd58.0xf,0x096434
0963a8  movbz r12,0xe350
0963ac  movbz r13,0xd46b
0963b0  calls 0x099064
0963b4  movb RL7,RL4
0963b6  movb 0xe361,RL4
0963ba  mov r12,#0x357b
0963be  mov r13,#0x3f
0963c2  movbz r14,0xe2ce
0963c6  calls 0x0973ea
0963ca  mov r12,#0x35df
0963ce  mov r13,#0x3f
0963d2  movbz r14,0xd46b
0963d6  calls 0x09738c
0963da  mov r12,#0x376e
0963de  mov r13,#0x3f
0963e2  calls 0x097624
0963e6  movb RL6,RL4
0963e8  movb 0xe360,RL6
0963ec  movb RL4,RL6
0963ee  cplb RL4
0963f0  movb 0xe363,RL4
0963f4  cmpb RL6,0xe360
0963f8  jmpr cc_EQ,0x0963fe
0963fa  bset 0xfd9a.0x7
0963fc  bclr 0xfdf0.0xe
0963fe  LAB_0963fe: cmpb RL7,RL6
096400  jmpr cc_ULE,0x096428
096402  mov r12,#0xe35f
096406  mov r13,#0xe362
09640a  movbz r14,0x3f0f
09640e  movbz r15,0x3f1e
096412  calls 0x094002
096416  jnb 0xff10.0x6,0x096434
09641a  bset 0xfd84.0x4
09641c  bclr 0xfdf0.0x5
09641e  jb 0xfd84.0x4,0x096434
096422  bset 0xfd9a.0x7
096424  bclr 0xfdf0.0xe
096426  jmpr cc_UC,0x096434
096428  LAB_096428: mov r12,#0xe35f
09642c  mov r13,#0xe362
096430  calls 0x094046
096434  LAB_096434: movbz r4,0xe3c7
096438  shr r4,#0x2
09643a  movb 0xe3c7,RL4
09643e  mov r6,[r0+]
096440  mov r7,[r0+]
096442  rets
*/
