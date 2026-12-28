// mon_tq_cmp_check @ 0a58c2  (166 bytes)

/* WARNING: Removing unreachable block (ram,0x0a5946) */
/* slot 3 (40 ms): core torque check: excess = sat(0xCB6D - 0xE5F1) -> 0xC1FB; tol = 0x73ACE(0xC1E6,
   0xE5F1) -> 0xC1FC (25 normal, 75-100 at <=704 rpm or >=100); excess > tol debounced
   0x73A10/0x73A1F (1/12 = 480 ms) -> fault 0xFD28.15 (light reaction, sub-code 9) */

void mon_tq_cmp_check(void)

{
  ushort uVar1;
  byte bVar2;
  
  v_mon_flow_cnt3 = v_mon_flow_cnt3 + 0xd;
  uVar1 = (v_mon_faults_cpl & 0x1000) >> 0xc ^ 1;
  PSW = PSW & 0xffbf | uVar1 << 6;
  if ((bool)((byte)(v_mon_faults_c >> 0xf) ^ (byte)uVar1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) != 0) {
    bVar2 = lib_sub_sat_u8(v_mon_tq_actual,v_mon_tq_permitted._1_1_);
    v_mon_tq_excess = bVar2;
    lib_axis_set_a_u8((short)&ax_mon_tq_tol_rpm,0x1c,v_mon_rpm);
    lib_axis_set_b_u8((short)&ax_mon_tq_tol_perm,0x1c,v_mon_tq_permitted._1_1_);
    v_mon_tq_excess_tol = lib_split2d_u8((short)&m_mon_tq_tol,0x1c);
    if (v_mon_tq_excess_tol < bVar2) {
      mon_cnt_inc(0xc1fd,0xc1fe,c_mon_tq_cmp_step,c_mon_tq_cmp_limit);
      if ((PSW & 0x40) != 0) {
        v_mon_faults_c = v_mon_faults_c | 0x8000;
        v_mon_faults_cpl = v_mon_faults_cpl & 0xefff;
      }
    }
    else {
      mon_cnt_dec(0xc1fd,0xc1fe);
    }
  }
  v_mon_flow_cnt3 = v_mon_flow_cnt3 >> 2;
  return;
}


/* ---- disassembly ----
0a58c2  mov [-r0],r7
0a58c4  mov [-r0],r6
0a58c6  movb RL1,#0xd
0a58c8  addb 0xcf08,RL1
0a58cc  bmovn 0xff10.0x6,0xfdfa.0xc
0a58d0  bcmp 0xfd28.0xf,0xff10.0x6
0a58d4  jmpr cc_NN,0x0a58da
0a58d6  bset 0xfd94.0x7
0a58d8  bclr 0xfdfe.0xb
0a58da  LAB_0a58da: jnb 0xfd5c.0x6,0x0a5958
0a58de  movbz r12,0xcb6d
0a58e2  movbz r13,0xe5f1
0a58e6  calls 0x0a4e94
0a58ea  movb RL6,RL4
0a58ec  movb 0xc1fb,RL6
0a58f0  mov r12,#0x3a90
0a58f4  mov r13,#0x1c
0a58f8  movbz r14,0xc1e6
0a58fc  calls 0x0a3002
0a5900  mov r12,#0x3a95
0a5904  mov r13,#0x1c
0a5908  movbz r14,0xe5f1
0a590c  calls 0x0a3058
0a5910  mov r12,#0x3ace
0a5914  mov r13,#0x1c
0a5918  calls 0x0a31d8
0a591c  movb RL7,RL4
0a591e  movb 0xc1fc,RL7
0a5922  cmpb RL6,RL7
0a5924  jmpr cc_ULE,0x0a594c
0a5926  mov r12,#0xc1fd
0a592a  mov r13,#0xc1fe
0a592e  movbz r14,0x3a10
0a5932  movbz r15,0x3a1f
0a5936  calls 0x0a4f16
0a593a  jnb 0xff10.0x6,0x0a5958
0a593e  bset 0xfd28.0xf
0a5940  bclr 0xfdfa.0xc
0a5942  jb 0xfd28.0xf,0x0a5958
0a5946  bset 0xfd94.0x7
0a5948  bclr 0xfdfe.0xb
0a594a  jmpr cc_UC,0x0a5958
0a594c  LAB_0a594c: mov r12,#0xc1fd
0a5950  mov r13,#0xc1fe
0a5954  calls 0x0a4f50
0a5958  LAB_0a5958: movbz r6,0xcf08
0a595c  shr r6,#0x2
0a595e  movb 0xcf08,RL6
0a5962  mov r6,[r0+]
0a5964  mov r7,[r0+]
0a5966  rets
*/
