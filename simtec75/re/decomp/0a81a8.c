// mon_max_tq_check @ 0a81a8  (184 bytes)

/* WARNING: Removing unreachable block (ram,0x0a8228) */
/* WARNING: Removing unreachable block (ram,0x0a824c) */
/* slot 1 (40 ms): copies 0xE4CC->0xE5D0; 0xE5D2 = 0xE4CC - (m_mon_tq_max_curve(0x90A2E)*64 +
   0xE5C0) > 0 debounced 0x73A0E/0x73A1D (1/12) -> fault 0xFD70.4 (sub-code 13) */

void mon_max_tq_check(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar1 = v_tq_max;
  v_mon_flow_cnt1 = v_mon_flow_cnt1 + 'O';
  if (v_mon_tq_max != ~DAT_00e5d4) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar2 = (DAT_00fdfe & 0x200) >> 9 ^ 1;
  PSW = PSW & 0xffbf | uVar2 << 6;
  if ((bool)((byte)((v_tq_flags & 0x10) >> 4) ^ (byte)uVar2)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) != 0) {
    uVar2 = lib_map1d_u8_x8(0x8a2e,v_mon_rpm);
    uVar3 = lib_add_u16_s16_sat_s16((uVar2 & 0xff) << 6,v_mon_tq_loss2);
    v_mon_tq_max_excess = lib_sub_sat_s16(uVar1,uVar3);
    if (v_mon_tq_max_excess < 1) {
      mon_cnt_dec(0xcb94,0xcb95);
    }
    else {
      mon_cnt_inc(0xcb94,0xcb95,c_mon_max_tq_step,c_mon_max_tq_limit);
      if ((PSW & 0x40) != 0) {
        v_tq_flags = v_tq_flags | 0x10;
        DAT_00fdfe = DAT_00fdfe & 0xfdff;
      }
    }
    v_mon_tq_max = uVar1;
    DAT_00e5d4 = ~uVar1;
  }
  v_mon_flow_cnt1 = v_mon_flow_cnt1 << 4;
  return;
}


/* ---- disassembly ----
0a81a8  mov [-r0],r9
0a81aa  mov [-r0],r8
0a81ac  movb RL1,#0x4f
0a81b0  addb 0xcf06,RL1
0a81b4  mov r12,0xe5d0
0a81b8  mov r13,0xe5d4
0a81bc  cpl r13
0a81be  cmp r12,r13
0a81c0  caseD_9f: jmpr cc_EQ,0x0a81c6
0a81c2  bset 0xfd94.0x7
0a81c4  bclr 0xfdfe.0xb
0a81c6  LAB_0a81c6: bmovn 0xff10.0x6,0xfdfe.0x9
0a81ca  caseD_cf: bcmp 0xfd70.0x4,0xff10.0x6
0a81ce  jmpr cc_NN,0x0a81d4
0a81d0  bset 0xfd94.0x7
0a81d2  bclr 0xfdfe.0xb
0a81d4  caseD_ff: jnb 0xfd5c.0x6,0x0a8250
0a81d8  mov r9,0xe4cc
0a81dc  mov r12,#0x8a2e
0a81e0  movbz r13,0xc1e6
0a81e4  calls 0x0a349a
0a81e8  movbz r12,RL4
0a81ea  shl r12,#0x6
0a81ec  mov r13,0xe5c0
0a81f0  calls 0x0a4280
0a81f4  mov r8,r4
0a81f6  mov r12,r9
0a81f8  mov r13,r8
0a81fa  calls 0x0a4e2a
0a81fe  mov r12,r4
0a8200  mov 0xe5d2,r12
0a8204  cmp r12,#0x0
0a8206  jmpr cc_SLE,0x0a822e
0a8208  mov r12,#0xcb94
0a820c  mov r13,#0xcb95
0a8210  movbz r14,0x3a0e
0a8214  movbz r15,0x3a1d
0a8218  calls 0x0a4f16
0a821c  jnb 0xff10.0x6,0x0a823a
0a8220  bset 0xfd70.0x4
0a8222  bclr 0xfdfe.0x9
0a8224  jb 0xfd70.0x4,0x0a823a
0a8228  bset 0xfd94.0x7
0a822a  bclr 0xfdfe.0xb
0a822c  jmpr cc_UC,0x0a823a
0a822e  LAB_0a822e: mov r12,#0xcb94
0a8232  mov r13,#0xcb95
0a8236  calls 0x0a4f50
0a823a  LAB_0a823a: mov 0xe5d0,r9
0a823e  mov r8,r9
0a8240  cpl r8
0a8242  mov 0xe5d4,r8
0a8246  cmp r9,0xe5d0
0a824a  jmpr cc_EQ,0x0a8250
0a824c  bset 0xfd94.0x7
0a824e  bclr 0xfdfe.0xb
0a8250  LAB_0a8250: movbz r1,0xcf06
0a8254  shl r1,#0x4
0a8256  movb 0xcf06,RL1
0a825a  mov r8,[r0+]
0a825c  mov r9,[r0+]
0a825e  rets
*/
