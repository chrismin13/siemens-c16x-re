// tq_antistall_floor @ 0d911e  (368 bytes)

/* 20 ms idle / 40 ms part-load (via 0d928e): computes min/anti-stall floor v_tq_min (0xD3A2) from
   (0xD35C-0xD3B0)*k(0xF81C4)/4096+0xD35C+idle_I 0xCB24 vs loss+min_comb 0xFEAEE; latches run-up
   0xFD82.1 (S75 0d0a98) */

void tq_antistall_floor(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  short sVar9;
  undefined4 uVar10;
  
  uVar4 = v_eng_state_flags;
  if (((uVar4 & 0x400) == 0) &&
     ((uVar4 = v_eng_state_flags, (uVar4 & 0x400) != 0 || (uVar4 = v_tq_flags_b, (uVar4 & 4) == 0)))
     ) goto LAB_0d9286;
  uVar4 = v_tq_flags_b;
  if (((uVar4 & 2) == 0) || (uVar4 = v_tq_flags_b, (uVar4 & 1) == 0)) {
    uVar8 = v_tq_loss;
    v_tq_antistall_loss = uVar8;
    uVar4 = v_tq_flags_b;
    v_tq_flags_b = uVar4 & 0xfff7;
  }
  else {
    uVar4 = v_tq_flags_b;
    if ((uVar4 & 8) == 0) {
      uVar8 = v_tq_loss;
      v_tq_antistall_loss = uVar8;
      uVar4 = v_tq_flags_b;
      v_tq_flags_b = uVar4 | 8;
    }
    uVar7 = v_tq_antistall_loss_lo;
    uVar2 = v_tq_antistall_loss;
    uVar8 = v_tq_loss;
    uVar10 = lib_pt1_hl32(uVar7,uVar2,uVar8,c_tq_antistall_loss_k);
    v_tq_antistall_loss_lo = (short)uVar10;
    v_tq_antistall_loss = (short)((uint)uVar10 >> 0x10);
  }
  uVar8 = v_idle_rpm_ratio;
  lib_axis_set_a_u16(0x7e6,0x3d,uVar8);
  sVar6 = lib_split1d_u16(0x1c4,0x3e);
  sVar6 = sVar6 + -0x8000;
  if (sVar6 < -0xfff) {
    sVar6 = -0x1000;
  }
  v_tq_antistall_k = sVar6;
  uVar8 = v_at_tc_tq_loss;
  uVar7 = v_tq_antistall_loss;
  uVar7 = lib_sub_sat_s16(uVar8,uVar7);
  uVar8 = v_tq_antistall_k;
  uVar7 = lib_muldiv_s16_trunc_sat(uVar7,uVar8,0x1000);
  uVar8 = v_at_tc_tq_loss;
  uVar7 = lib_add_sat_s16(uVar7,uVar8);
  uVar8 = v_idle_i_tq;
  uVar8 = lib_add_sat_s16(uVar7,uVar8);
  v_tq_antistall_net = uVar8;
  uVar3 = v_rpm_u8;
  lib_axis_set_a_u8(0x131b,0x3d,uVar3);
  uVar3 = v_ect;
  lib_axis_set_b_u8(0x15bc,0x3d,uVar3);
  uVar7 = lib_split2d_u16(0x2aee,0x3f);
  v_tq_min_comb_ind = uVar7;
  uVar8 = v_tq_loss;
  sVar9 = lib_add_sat_s16(uVar8,uVar7);
  v_tq_min_comb_net = sVar9;
  sVar6 = v_tq_antistall_net;
  sVar1 = v_tq_antistall_net;
  if (sVar9 == sVar1 || sVar9 - sVar1 < 0 != SBORROW2(sVar9,sVar6)) {
    uVar8 = v_tq_antistall_net;
  }
  else {
    uVar8 = v_tq_min_comb_net;
  }
  v_tq_min_cand = uVar8;
  uVar4 = v_eng_state_flags;
  if ((uVar4 & 0x100) == 0) {
    sVar6 = v_idle_base_err;
    if (c_tq_runup_err_hi < sVar6) {
LAB_0d9246:
      sVar6 = v_idle_base_err;
      if (c_tq_runup_err_lo < sVar6) goto LAB_0d9256;
    }
    else {
      sVar6 = v_tq_runup_floor;
      sVar1 = v_tq_min_cand;
      sVar9 = v_tq_min_cand;
      if (sVar6 - sVar9 < 0 == SBORROW2(sVar6,sVar1)) goto LAB_0d9246;
    }
    uVar4 = v_tq_flags_b;
    v_tq_flags_b = uVar4 | 2;
  }
  else {
    uVar4 = v_tq_flags_b;
    v_tq_flags_b = uVar4 & 0xfffd;
  }
LAB_0d9256:
  if (((c_tq_overrun_keep_floor == '\0') && (uVar4 = v_eng_state_flags, (uVar4 & 0x1000) != 0)) ||
     (uVar4 = v_eng_state_flags, (uVar4 & 0x2000) != 0)) {
    uVar8 = v_tq_loss;
    v_tq_min = uVar8;
  }
  else {
    uVar4 = v_tq_flags_b;
    if ((uVar4 & 2) == 0) {
      uVar8 = v_tq_runup_floor;
      v_tq_min = uVar8;
    }
    else {
      uVar8 = v_tq_min_cand;
      v_tq_min = uVar8;
    }
  }
LAB_0d9286:
  uVar4 = v_tq_flags_b;
  uVar5 = v_tq_flags_b;
  v_tq_flags_b = uVar5 & 0xfffb | ((uVar4 & 4) >> 2 ^ 1) << 2;
  return;
}


/* ---- disassembly ----
0d911e  mov [-r0],r9
0d9120  jb 0xfd30.0xa,0x0d9134
0d9124  jnb 0xfd30.0xa,0x0d912c
0d9128  jmpa cc_UC,0x0d9286
0d912c  LAB_0d912c: jb 0xfd82.0x2,0x0d9134
0d9130  jmpa cc_UC,0x0d9286
0d9134  LAB_0d9134: jnb 0xfd82.0x1,0x0d9168
0d9138  jnb 0xfd82.0x0,0x0d9168
0d913c  jb 0xfd82.0x3,0x0d914a
0d9140  mov r4,0xd376
0d9144  mov 0xd3b0,r4
0d9148  bset 0xfd82.0x3
0d914a  LAB_0d914a: mov r12,0xd3ae
0d914e  mov r13,0xd3b0
0d9152  mov r14,0xd376
0d9156  mov r15,0x18e8
0d915a  calls 0x0985b8
0d915e  mov 0xd3ae,r4
0d9162  mov 0xd3b0,r5
0d9166  jmpr cc_UC,0x0d9172
0d9168  LAB_0d9168: mov r4,0xd376
0d916c  mov 0xd3b0,r4
0d9170  bclr 0xfd82.0x3
0d9172  LAB_0d9172: mov r12,#0x7e6
0d9176  mov r13,#0x3d
0d917a  mov r14,0xd1ae
0d917e  calls 0x09749e
0d9182  mov r12,#0x1c4
0d9186  mov r13,#0x3e
0d918a  calls 0x0975b4
0d918e  mov r9,r4
0d9190  add r9,#0x8000
0d9194  cmp r9,#0xf000
0d9198  jmpr cc_SLE,0x0d91a0
0d919a  jmpr cc_UC,0x0d919c
0d919c  LAB_0d919c: mov r4,r9
0d919e  jmpr cc_UC,0x0d91a4
0d91a0  LAB_0d91a0: mov r4,#0xf000
0d91a4  LAB_0d91a4: mov 0xd3a4,r4
0d91a8  mov r12,0xd35c
0d91ac  mov r13,0xd3b0
0d91b0  calls 0x09904a
0d91b4  mov r12,r4
0d91b6  mov r13,0xd3a4
0d91ba  mov r14,#0x1000
0d91be  calls 0x098dd2
0d91c2  mov r12,r4
0d91c4  mov r13,0xd35c
0d91c8  calls 0x0984b2
0d91cc  mov r12,r4
0d91ce  mov r13,0xcb24
0d91d2  calls 0x0984b2
0d91d6  mov 0xd3a6,r4
0d91da  mov r12,#0x131b
0d91de  mov r13,#0x3d
0d91e2  movbz r14,0xe2c0
0d91e6  calls 0x0973ea
0d91ea  mov r12,#0x15bc
0d91ee  mov r13,#0x3d
0d91f2  movbz r14,0xe30e
0d91f6  calls 0x09738c
0d91fa  mov r12,#0x2aee
0d91fe  mov r13,#0x3f
0d9202  calls 0x0974f2
0d9206  mov 0xd3aa,r4
0d920a  mov r12,0xd376
0d920e  mov r13,r4
0d9210  calls 0x0984b2
0d9214  mov 0xd3ac,r4
0d9218  cmp r4,0xd3a6
0d921c  jmpr cc_SLE,0x0d9226
0d921e  jmpr cc_UC,0x0d9220
0d9220  LAB_0d9220: mov r4,0xd3ac
0d9224  jmpr cc_UC,0x0d922a
0d9226  LAB_0d9226: mov r4,0xd3a6
0d922a  LAB_0d922a: mov 0xd3a8,r4
0d922e  jb 0xfd30.0x8,0x0d9254
0d9232  mov r5,0xd1b6
0d9236  cmp r5,0x1cba
0d923a  jmpr cc_SGT,0x0d9246
0d923c  mov r2,0xd38a
0d9240  cmp r2,0xd3a8
0d9244  jmpr cc_SLT,0x0d9250
0d9246  LAB_0d9246: mov r4,0xd1b6
0d924a  cmp r4,0x1cbc
0d924e  jmpr cc_SGT,0x0d9256
0d9250  LAB_0d9250: bset 0xfd82.0x1
0d9252  jmpr cc_UC,0x0d9256
0d9254  LAB_0d9254: bclr 0xfd82.0x1
0d9256  LAB_0d9256: movb RL4,0x2274
0d925a  cmpb RL4,#0x0
0d925c  jmpr cc_NE,0x0d9262
0d925e  jb 0xfd30.0xc,0x0d9266
0d9262  LAB_0d9262: jnb 0xfd30.0xd,0x0d9270
0d9266  LAB_0d9266: mov r4,0xd376
0d926a  mov 0xd3a2,r4
0d926e  jmpr cc_UC,0x0d9286
0d9270  LAB_0d9270: jnb 0xfd82.0x1,0x0d927e
0d9274  mov r4,0xd3a8
0d9278  mov 0xd3a2,r4
0d927c  jmpr cc_UC,0x0d9286
0d927e  LAB_0d927e: mov r4,0xd38a
0d9282  mov 0xd3a2,r4
0d9286  LAB_0d9286: bxor 0xfd82.0x2,0xfd1e.0x0
0d928a  mov r9,[r0+]
0d928c  rets
*/
