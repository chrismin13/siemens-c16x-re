// mon_loss_tq_check @ 0a7ed8  (666 bytes)

/* WARNING: Removing unreachable block (ram,0x0a803c) */
/* WARNING: Removing unreachable block (ram,0x0a7fe8) */
/* WARNING: Removing unreachable block (ram,0x0a7fa4) */
/* WARNING: Removing unreachable block (ram,0x0a7f64) */
/* WARNING: Removing unreachable block (ram,0x0a7f44) */
/* WARNING: Removing unreachable block (ram,0x0a7f50) */
/* WARNING: Removing unreachable block (ram,0x0a7f78) */
/* WARNING: Removing unreachable block (ram,0x0a7fca) */
/* WARNING: Removing unreachable block (ram,0x0a7ffe) */
/* WARNING: Removing unreachable block (ram,0x0a8142) */
/* WARNING: Removing unreachable block (ram,0x0a815a) */
/* slot 2 (40 ms): copies 0xE646->0xE5BE, 0xE648->0xE5C0; PT1 0xE5C4 (k=0x73A24<<8); fault 0xFD70.2
   (0x73A0D/0x73A1C, sub-code 3) if 0xE5BE < bound 0xE5C6 (0xE13E - 0x90A1A*64 - 0x90A26*64 +
   max(0xD39A,0x73A8E<<6) + max(0xE4EC,0x73A8A) + max(0xD392/94,0x73A8F<<6)) or |0xE5C4-0xE5C0| >
   0x73A4E<<6 */

void mon_loss_tq_check(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  
  v_mon_flow_cnt2 = v_mon_flow_cnt2 + 'O';
  if ((bool)((byte)((v_tq_flags & 4) >> 2) ^ (byte)((DAT_00fdfe & 0x80) >> 7) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_tq_loss != ~DAT_00e5ca) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_tq_loss2 != ~DAT_00e5cc) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar2 = (DAT_00fdfe & 0x100) >> 8 ^ 1;
  PSW = PSW & 0xffbf | uVar2 << 6;
  if ((bool)((byte)((v_tq_flags & 8) >> 3) ^ (byte)uVar2)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) == 0) {
    v_tq_flags = v_tq_flags & 0xfff7;
    DAT_00fdfe = DAT_00fdfe | 0x100;
  }
  else {
    if ((char)((v_tq_flags & 8) >> 3) == '\0') {
      uVar2 = DAT_00fdfe & 0xfeff;
      v_tq_flags = v_tq_flags & 0xfffb | 8;
      if (v_mon_tq_loss_f != ~DAT_00e5ce) {
        v_mon_status = v_mon_status | 0x80;
        uVar2 = DAT_00fdfe & 0xf6ff;
      }
      v_mon_tq_loss_f = v_tq_loss_f;
      DAT_00e5ce = ~v_tq_loss_f;
      if (v_mon_loss_cnt != (byte)~DAT_00cb93) {
        v_mon_status = v_mon_status | 0x80;
        uVar2 = uVar2 & 0xf7ff;
      }
      DAT_00fdfe = uVar2 | 0x80;
      v_mon_loss_cnt = 0;
      DAT_00cb93 = 0xff;
    }
    v_mon_tq_loss = v_tq_loss;
    DAT_00e5ca = ~v_tq_loss;
    v_mon_tq_loss2 = v_tq_loss_f;
    DAT_00e5cc = ~v_tq_loss_f;
    if (v_mon_tq_loss_f != ~DAT_00e5ce) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    v_mon_tq_loss_f = lib_lerp_s16(v_mon_tq_loss_f,v_tq_loss,(ushort)c_mon_loss_filt_k << 8);
    DAT_00e5ce = ~v_mon_tq_loss_f;
    uVar2 = lib_absdiff_s16(v_mon_tq_loss_f,v_mon_tq_loss2);
    DAT_00e5c2 = uVar2;
    bVar1 = lib_map2d_u8_x8y8(0x8a1a,v_mon_rpm,v_mon_load_main);
    uVar3 = lib_sub_s16_u16_sat_s16(v_mon_tq_reserve,(ushort)bVar1 << 6);
    bVar1 = lib_map1d_u8_x8(0x8a26,v_mon_coolant);
    uVar3 = lib_sub_s16_u16_sat_s16(uVar3,(ushort)bVar1 << 6);
    sVar4 = v_idle_adapt_ac_used;
    if (v_idle_adapt_ac_used <= c_mon_loss_ac_adapt_min * 0x40) {
      sVar4 = c_mon_loss_ac_adapt_min * 0x40;
    }
    uVar3 = lib_add_sat_s16(uVar3,sVar4);
    sVar4 = v_tq_loss_aux;
    if (v_tq_loss_aux <= c_mon_loss_e4ec_min) {
      sVar4 = c_mon_loss_e4ec_min;
    }
    DAT_00e5c8 = lib_add_sat_s16(uVar3,sVar4);
    if (((DAT_00fd30 & 8) == 0) ||
       ((sVar4 = v_idle_adapt_1_rpm, v_mon_trans_mode != '\x01' && (v_mon_trans_mode != '\x03')))) {
      sVar4 = v_idle_adapt_0_rpm;
    }
    if (sVar4 <= c_mon_loss_idle_adapt_min * 0x40) {
      sVar4 = c_mon_loss_idle_adapt_min * 0x40;
    }
    v_mon_tq_loss_min = lib_add_sat_s16(DAT_00e5c8,sVar4);
    if (((short)v_mon_tq_loss < v_mon_tq_loss_min) || ((ushort)c_mon_loss_diff_tol * 0x40 < uVar2))
    {
      mon_cnt_inc(0xcb92,0xcb93,c_mon_loss_step,c_mon_loss_limit);
      if ((PSW & 0x40) != 0) {
        v_tq_flags = v_tq_flags | 4;
        DAT_00fdfe = DAT_00fdfe & 0xff7f;
      }
    }
    else {
      mon_cnt_dec(0xcb92,0xcb93);
    }
  }
  v_mon_flow_cnt2 = v_mon_flow_cnt2 << 4;
  return;
}


/* ---- disassembly ----
0a7ed8  mov [-r0],r9
0a7eda  mov [-r0],r8
0a7edc  mov [-r0],r6
0a7ede  sub r0,#0x4
0a7ee0  movb RL1,#0x4f
0a7ee4  addb 0xcf07,RL1
0a7ee8  bmovn 0xff10.0x6,0xfdfe.0x7
0a7eec  bcmp 0xfd70.0x2,0xff10.0x6
0a7ef0  jmpr cc_NN,0x0a7ef6
0a7ef2  bset 0xfd94.0x7
0a7ef4  bclr 0xfdfe.0xb
0a7ef6  LAB_0a7ef6: mov r8,0xe5be
0a7efa  mov r9,0xe5ca
0a7efe  cpl r9
0a7f00  cmp r8,r9
0a7f02  jmpr cc_EQ,0x0a7f08
0a7f04  bset 0xfd94.0x7
0a7f06  bclr 0xfdfe.0xb
0a7f08  LAB_0a7f08: mov r8,0xe5c0
0a7f0c  mov r9,0xe5cc
0a7f10  cpl r9
0a7f12  cmp r8,r9
0a7f14  jmpr cc_EQ,0x0a7f1a
0a7f16  bset 0xfd94.0x7
0a7f18  bclr 0xfdfe.0xb
0a7f1a  LAB_0a7f1a: movb RL6,#0x0
0a7f1c  bmov r6.0x0,0xfd70.0x3
0a7f20  bmovn 0xff10.0x6,0xfdfe.0x8
0a7f24  bcmp 0xfd70.0x3,0xff10.0x6
0a7f28  jmpr cc_NN,0x0a7f2e
0a7f2a  bset 0xfd94.0x7
0a7f2c  bclr 0xfdfe.0xb
0a7f2e  LAB_0a7f2e: jb 0xfd5c.0x6,0x0a7f36
0a7f32  jmpa cc_UC,0x0a8152
0a7f36  LAB_0a7f36: cmpb RL6,#0x0
0a7f38  jmpa cc_NE,0x0a7fce
0a7f3c  bset 0xfd70.0x3
0a7f3e  bclr 0xfdfe.0x8
0a7f40  jb 0xfd70.0x3,0x0a7f48
0a7f44  bset 0xfd94.0x7
0a7f46  bclr 0xfdfe.0xb
0a7f48  LAB_0a7f48: bclr 0xfd70.0x2
0a7f4a  bset 0xfdfe.0x7
0a7f4c  jnb 0xfd70.0x2,0x0a7f54
0a7f50  bset 0xfd94.0x7
0a7f52  bclr 0xfdfe.0xb
0a7f54  LAB_0a7f54: mov 0xe5be,0xff1c
0a7f58  mov 0xe5ca,0xff1e
0a7f5c  mov r8,0xe5be
0a7f60  cmp r8,#0x0
0a7f62  jmpr cc_EQ,0x0a7f68
0a7f64  bset 0xfd94.0x7
0a7f66  bclr 0xfdfe.0xb
0a7f68  LAB_0a7f68: mov 0xe5c0,0xff1c
0a7f6c  mov 0xe5cc,0xff1e
0a7f70  mov r8,0xe5c0
0a7f74  cmp r8,#0x0
0a7f76  jmpr cc_EQ,0x0a7f7c
0a7f78  bset 0xfd94.0x7
0a7f7a  bclr 0xfdfe.0xb
0a7f7c  LAB_0a7f7c: mov r8,0xe5c4
0a7f80  mov r9,0xe5ce
0a7f84  cpl r9
0a7f86  cmp r8,r9
0a7f88  jmpr cc_EQ,0x0a7f8e
0a7f8a  bset 0xfd94.0x7
0a7f8c  bclr 0xfdfe.0xb
0a7f8e  LAB_0a7f8e: mov r12,0xe648
0a7f92  mov 0xe5c4,r12
0a7f96  mov r8,r12
0a7f98  cpl r8
0a7f9a  mov 0xe5ce,r8
0a7f9e  cmp r12,0xe5c4
0a7fa2  jmpr cc_EQ,0x0a7fa8
0a7fa4  bset 0xfd94.0x7
0a7fa6  bclr 0xfdfe.0xb
0a7fa8  LAB_0a7fa8: movb RL6,0xcb92
0a7fac  movb RL1,0xcb93
0a7fb0  cplb RL1
0a7fb2  cmpb RL6,RL1
0a7fb4  jmpr cc_EQ,0x0a7fba
0a7fb6  bset 0xfd94.0x7
0a7fb8  bclr 0xfdfe.0xb
0a7fba  LAB_0a7fba: movb 0xcb92,0xff1c
0a7fbe  movb 0xcb93,0xff1e
0a7fc2  movb RL6,0xcb92
0a7fc6  cmpb RL6,#0x0
0a7fc8  jmpr cc_EQ,0x0a7fce
0a7fca  bset 0xfd94.0x7
0a7fcc  bclr 0xfdfe.0xb
0a7fce  LAB_0a7fce: mov r12,0xe646
0a7fd2  mov r8,0xe648
0a7fd6  mov 0xe5be,r12
0a7fda  mov r9,r12
0a7fdc  cpl r9
0a7fde  mov 0xe5ca,r9
0a7fe2  cmp r12,0xe5be
0a7fe6  jmpr cc_EQ,0x0a7fec
0a7fe8  bset 0xfd94.0x7
0a7fea  bclr 0xfdfe.0xb
0a7fec  LAB_0a7fec: mov 0xe5c0,r8
0a7ff0  mov r9,r8
0a7ff2  cpl r9
0a7ff4  mov 0xe5cc,r9
0a7ff8  cmp r8,0xe5c0
0a7ffc  jmpr cc_EQ,0x0a8002
0a7ffe  bset 0xfd94.0x7
0a8000  bclr 0xfdfe.0xb
0a8002  LAB_0a8002: mov r8,0xe5c4
0a8006  caseD_af: mov r9,0xe5c4
0a800a  mov r6,0xe5ce
0a800e  cpl r6
0a8010  cmp r9,r6
0a8012  caseD_f9: jmpr cc_EQ,0x0a8018
0a8014  bset 0xfd94.0x7
0a8016  bclr 0xfdfe.0xb
0a8018  caseD_df: mov r9,r12
0a801a  mov r12,r8
0a801c  mov r13,r9
0a801e  movbz r14,0x3a24
0a8022  shl r14,#0x8
0a8024  calls 0x0a4352
0a8028  mov r8,r4
0a802a  mov 0xe5c4,r8
0a802e  mov r9,r8
0a8030  cpl r9
0a8032  mov 0xe5ce,r9
0a8036  cmp r8,0xe5c4
0a803a  jmpr cc_EQ,0x0a8040
0a803c  bset 0xfd94.0x7
0a803e  bclr 0xfdfe.0xb
0a8040  LAB_0a8040: mov r12,r8
0a8042  mov r13,0xe5c0
0a8046  calls 0x0a4ebe
0a804a  mov r9,r4
0a804c  mov 0xe5c2,r9
0a8050  mov r12,#0x8a1a
0a8054  movbz r13,0xc1e6
0a8058  movbz r14,0xc1c2
0a805c  calls 0x0a36bc
0a8060  movb RL6,RL4
0a8062  mov r12,0xe13e
0a8066  movbz r13,RL6
0a8068  shl r13,#0x6
0a806a  calls 0x0a4e3a
0a806e  mov r8,r4
0a8070  mov r12,#0x8a26
0a8074  movbz r13,0xc1f1
0a8078  calls 0x0a349a
0a807c  movb RL6,RL4
0a807e  mov r12,r8
0a8080  movbz r13,RL6
0a8082  shl r13,#0x6
0a8084  calls 0x0a4e3a
0a8088  mov r8,r4
0a808a  mov r12,0xd39a
0a808e  mov r6,r12
0a8090  mov r12,r8
0a8092  movbs r12,0x3a8e
0a8096  shl r12,#0x6
0a8098  mov [r0+#0x2],r12
0a809c  cmp r12,r6
0a809e  jmpr cc_SGE,0x0a80a4
0a80a0  mov r13,r6
0a80a2  jmpr cc_UC,0x0a80a8
0a80a4  LAB_0a80a4: mov r13,[r0+#0x2]
0a80a8  LAB_0a80a8: mov r12,r8
0a80aa  calls 0x0a4270
0a80ae  mov r8,r4
0a80b0  mov r12,0xe4ec
0a80b4  mov r6,r12
0a80b6  mov r12,r8
0a80b8  cmp r6,0x3a8a
0a80bc  jmpr cc_SLE,0x0a80c2
0a80be  mov r13,r6
0a80c0  jmpr cc_UC,0x0a80c6
0a80c2  LAB_0a80c2: mov r13,0x3a8a
0a80c6  LAB_0a80c6: mov r12,r8
0a80c8  calls 0x0a4270
0a80cc  mov r8,r4
0a80ce  mov 0xe5c8,r8
0a80d2  jnb 0xfd30.0x3,0x0a80ec
0a80d6  movb RL6,0xcabc
0a80da  cmpb RL6,#0x1
0a80dc  jmpr cc_EQ,0x0a80e6
0a80de  movb RL6,0xcabc
0a80e2  cmpb RL6,#0x3
0a80e4  jmpr cc_NE,0x0a80ec
0a80e6  LAB_0a80e6: mov r12,0xd394
0a80ea  jmpr cc_UC,0x0a80f0
0a80ec  LAB_0a80ec: mov r12,0xd392
0a80f0  LAB_0a80f0: mov r6,r12
0a80f2  mov r12,r8
0a80f4  movbs r12,0x3a8f
0a80f8  shl r12,#0x6
0a80fa  mov [r0],r12
0a80fc  cmp r12,r6
0a80fe  jmpr cc_SGE,0x0a8104
0a8100  mov r13,r6
0a8102  jmpr cc_UC,0x0a8106
0a8104  LAB_0a8104: mov r13,[r0]
0a8106  LAB_0a8106: mov r12,r8
0a8108  calls 0x0a4270
0a810c  mov r8,r4
0a810e  mov 0xe5c6,r8
0a8112  cmp r8,0xe5be
0a8116  jmpr cc_SGT,0x0a8122
0a8118  movbz r6,0x3a4e
0a811c  shl r6,#0x6
0a811e  cmp r6,r9
0a8120  jmpr cc_NC,0x0a8144
0a8122  LAB_0a8122: mov r12,#0xcb92
0a8126  mov r13,#0xcb93
0a812a  movbz r14,0x3a0d
0a812e  movbz r15,0x3a1c
0a8132  calls 0x0a4f16
0a8136  jnb 0xff10.0x6,0x0a815e
0a813a  bset 0xfd70.0x2
0a813c  bclr 0xfdfe.0x7
0a813e  jb 0xfd70.0x2,0x0a815e
0a8142  jmpr cc_UC,0x0a815a
0a8144  LAB_0a8144: mov r12,#0xcb92
0a8148  mov r13,#0xcb93
0a814c  calls 0x0a4f50
0a8150  jmpr cc_UC,0x0a815e
0a8152  LAB_0a8152: bclr 0xfd70.0x3
0a8154  bset 0xfdfe.0x8
0a8156  jnb 0xfd70.0x3,0x0a815e
0a815a  LAB_0a815a: bset 0xfd94.0x7
0a815c  bclr 0xfdfe.0xb
0a815e  LAB_0a815e: movbz r6,0xcf07
0a8162  shl r6,#0x4
0a8164  movb 0xcf07,RL6
0a8168  add r0,#0x4
0a816a  mov r6,[r0+]
0a816c  mov r8,[r0+]
0a816e  mov r9,[r0+]
0a8170  rets
*/
