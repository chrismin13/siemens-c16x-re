// idle_i_ctrl @ 0bb8d2  (1016 bytes)

/* task 0x81 (20 ms): idle I torque 0xD3B8 (32-bit 0xD3D4:0xD3D2); states 0 off/1 integrate/2
   ramp-out to 0xD3C6(=0)/3 ramp to limit; increment/256 per pass = map 0x91B1C(error, gradient) not
   engaged, curve 0x7DC92(error) engaged; limits engaged [cal 0x70982 = 0, 0x709BC = 800], not
   engaged [0x70984 = -1280, 0x709BE = 1600]; entry value max(0, preload 0bbcca) */

void idle_i_ctrl(void)

{
  undefined2 uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  
  iVar5 = CONCAT22(v_idle_i_acc,v_idle_i_acc_lo);
  if ((v_drv_flags & 0x2000) == 0) {
    v_idle_i_ramp_passes = c_idle_i_ramp_dis;
    uVar4 = c_idle_i_max_dis;
    uVar3 = c_idle_i_min_dis;
  }
  else {
    v_idle_i_ramp_passes = c_idle_i_ramp_eng;
    uVar4 = c_idle_i_max_eng;
    uVar3 = c_idle_i_min_eng;
  }
  if (((c_idle_i_off == '\0') && (c_idle_ctrl_off == '\0')) && ((v_tq_ctrl_flags & 0x4000) == 0)) {
    if (c_idle_i_freeze != '\0') {
      v_idle_i_incr = 0;
      iVar5 = CONCAT22(v_idle_i_acc,v_idle_i_acc_lo);
      goto LAB_0bbcb0;
    }
    if (v_idle_i_state == '\0') {
      if ((v_idle_cl_flags & 4) != 0) {
        v_idle_i_state = '\x01';
      }
      v_idle_i_acc = DAT_00d3c6;
LAB_0bbbc4:
      v_idle_i_acc_lo = 0;
      iVar5 = (uint)v_idle_i_acc << 0x10;
      v_idle_tq_i = v_idle_i_acc;
      if (v_idle_i_state != '\x01') goto LAB_0bbcb0;
      idle_i_preload();
      if ((short)v_idle_tq_i <= (short)v_idle_i_preload) {
        v_idle_tq_i = v_idle_i_preload;
      }
    }
    else {
      if (v_idle_i_state == '\x01') {
        if ((v_eng_flags & 1) == 0) {
          if (((v_idle_cl_flags & 4) == 0) ||
             (((short)v_idle_tq_i <= (short)uVar4 && ((short)uVar3 <= (short)v_idle_tq_i)))) {
            if ((v_idle_cl_flags & 4) == 0) {
              v_idle_i_state = '\x02';
              uVar1 = lib_sub_sat_s16(DAT_00d3c6,v_idle_tq_i);
              v_idle_i_ramp_step = lib_div_s16_u16_rnd(uVar1,v_idle_i_ramp_passes);
              if ((short)DAT_00d3c6 < (short)v_idle_tq_i) {
                if (-2 < (short)v_idle_i_ramp_step) {
                  v_idle_i_ramp_step = 0xffff;
                }
              }
              else if ((short)v_idle_i_ramp_step < 2) {
                v_idle_i_ramp_step = 1;
              }
              v_idle_i_ramp_target = DAT_00d3c6;
              v_cyl_cut_flags = v_cyl_cut_flags | 0x80;
            }
          }
          else {
            v_idle_i_state = '\x03';
            if ((short)uVar4 < (short)v_idle_tq_i) {
              uVar1 = lib_sub_sat_s16(uVar4,v_idle_tq_i);
              v_idle_i_ramp_step = lib_div_s16_u16_rnd(uVar1,v_idle_i_ramp_passes);
              v_idle_i_ramp_bound = uVar4;
              if (-2 < (short)v_idle_i_ramp_step) {
                v_idle_i_ramp_step = 0xffff;
              }
            }
            else {
              uVar1 = lib_sub_sat_s16(uVar3,v_idle_tq_i);
              v_idle_i_ramp_step = lib_div_s16_u16_rnd(uVar1,v_idle_i_ramp_passes);
              v_idle_i_ramp_bound = uVar3;
              if ((short)v_idle_i_ramp_step < 2) {
                v_idle_i_ramp_step = 1;
              }
            }
          }
        }
        else {
          v_idle_i_state = '\0';
        }
        iVar5 = CONCAT22(v_idle_i_acc,v_idle_i_acc_lo);
        if (v_idle_i_state != '\x01') goto LAB_0bbcb0;
        if (c_idle_i_raw_grad == '\0') {
          v_idle_i_grad = v_idle_grad_f;
        }
        else {
          v_idle_i_grad = v_rpm_grad;
        }
        if ((v_drv_flags & 0x2000) == 0) {
          sVar2 = lib_map2d_u16_x16y8(0x9b1c,v_idle_err_f + -0x8000,v_idle_i_grad + -0x80);
        }
        else {
          lib_axis_set_a_u16(0x928,0x1d,v_idle_err_f + -0x8000);
          sVar2 = lib_split1d_u16(0x1c92,0x1f);
        }
        v_idle_i_incr = sVar2 + 0x8000;
        iVar5 = lib_add_sat_s32(v_idle_i_acc_lo,v_idle_i_acc,sVar2 << 8,
                                ((short)v_idle_i_incr >> 0xf) << 8 | v_idle_i_incr >> 8);
        v_idle_tq_i = (ushort)((uint)iVar5 >> 0x10);
        v_idle_i_acc = uVar4;
        if (((short)v_idle_tq_i <= (short)uVar4) &&
           (v_idle_i_acc = uVar3, (short)uVar3 <= (short)v_idle_tq_i)) goto LAB_0bbcb0;
        goto LAB_0bbcac;
      }
      if (v_idle_i_state == '\x02') {
        if (((v_eng_flags & 1) == 0) && (v_idle_tq_i != DAT_00d3c6)) {
          if (((v_idle_cl_flags & 4) != 0) &&
             (((short)uVar4 < (short)v_idle_tq_i || ((short)v_idle_tq_i < (short)uVar3)))) {
            v_idle_i_state = '\x03';
            if ((short)uVar4 < (short)v_idle_tq_i) {
              uVar1 = lib_sub_sat_s16(uVar4,v_idle_tq_i);
              v_idle_i_ramp_step = lib_div_s16_u16_rnd(uVar1,v_idle_i_ramp_passes);
              v_idle_i_ramp_bound = uVar4;
              if (-2 < (short)v_idle_i_ramp_step) {
                v_idle_i_ramp_step = 0xffff;
              }
            }
            else {
              uVar1 = lib_sub_sat_s16(uVar3,v_idle_tq_i);
              v_idle_i_ramp_step = lib_div_s16_u16_rnd(uVar1,v_idle_i_ramp_passes);
              v_idle_i_ramp_bound = uVar3;
              if ((short)v_idle_i_ramp_step < 2) {
                v_idle_i_ramp_step = 1;
              }
            }
            goto LAB_0bbb7a;
          }
          if ((v_idle_cl_flags & 4) != 0) {
            v_idle_i_state = '\x01';
            goto LAB_0bbb7a;
          }
        }
        else {
          v_idle_i_state = '\0';
LAB_0bbb7a:
          v_cyl_cut_flags = v_cyl_cut_flags & 0xff7f;
        }
        uVar3 = lib_absdiff_s16(v_idle_i_ramp_target,v_idle_tq_i);
        uVar4 = v_idle_i_ramp_step;
        if ((short)v_idle_i_ramp_step < 0) {
          uVar4 = -v_idle_i_ramp_step;
        }
        if (uVar4 < uVar3) {
          v_idle_tq_i = lib_add_sat_s16(v_idle_tq_i,v_idle_i_ramp_step);
        }
        else {
          v_idle_tq_i = v_idle_i_ramp_target;
        }
        v_idle_i_acc = v_idle_tq_i;
        goto LAB_0bbbc4;
      }
      if (v_idle_i_state != '\x03') goto LAB_0bbcb0;
      if ((v_eng_flags & 1) == 0) {
        if ((v_idle_cl_flags & 4) == 0) {
          v_idle_i_state = '\x02';
          uVar1 = lib_sub_sat_s16(DAT_00d3c6,v_idle_tq_i);
          v_idle_i_ramp_step = lib_div_s16_u16_rnd(uVar1,v_idle_i_ramp_passes);
          if ((short)DAT_00d3c6 < (short)v_idle_tq_i) {
            if (-2 < (short)v_idle_i_ramp_step) {
              v_idle_i_ramp_step = 0xffff;
            }
          }
          else if ((short)v_idle_i_ramp_step < 2) {
            v_idle_i_ramp_step = 1;
          }
          v_idle_i_ramp_target = DAT_00d3c6;
          v_cyl_cut_flags = v_cyl_cut_flags | 0x80;
        }
        else if ((((v_idle_cl_flags & 4) != 0) && ((short)v_idle_tq_i <= (short)uVar4)) &&
                ((short)uVar3 <= (short)v_idle_tq_i)) {
          v_idle_i_state = '\x01';
        }
      }
      else {
        v_idle_i_state = '\0';
      }
      uVar3 = lib_absdiff_s16(v_idle_i_ramp_bound,v_idle_tq_i);
      uVar4 = v_idle_i_ramp_step;
      if ((short)v_idle_i_ramp_step < 0) {
        uVar4 = -v_idle_i_ramp_step;
      }
      if (uVar4 < uVar3) {
        v_idle_tq_i = lib_add_sat_s16(v_idle_tq_i,v_idle_i_ramp_step);
      }
      else {
        v_idle_tq_i = v_idle_i_ramp_bound;
      }
    }
    v_idle_i_acc = v_idle_tq_i;
  }
  else {
    v_idle_i_acc = 0;
  }
LAB_0bbcac:
  v_idle_tq_i = v_idle_i_acc;
  iVar5 = (uint)v_idle_i_acc << 0x10;
LAB_0bbcb0:
  v_idle_i_acc = (ushort)((uint)iVar5 >> 0x10);
  v_idle_i_acc_lo = (undefined2)iVar5;
  v_idle_i_ramp_hist = (v_idle_i_ramp_hist & 3) << 1 | (byte)((v_cyl_cut_flags & 0x80) >> 7);
  return;
}


/* ---- disassembly ----
0bb8d2  mov [-r0],r9
0bb8d4  mov [-r0],r8
0bb8d6  jnb 0xfd40.0xd,0x0bb8ec
0bb8da  mov r8,0x9bc
0bb8de  mov r9,0x982
0bb8e2  mov r12,0x752
0bb8e6  mov 0xd3c4,r12
0bb8ea  jmpr cc_UC,0x0bb8fc
0bb8ec  LAB_0bb8ec: mov r8,0x9be
0bb8f0  mov r9,0x984
0bb8f4  mov r12,0x754
0bb8f8  mov 0xd3c4,r12
0bb8fc  LAB_0bb8fc: movb RL1,0x4cc
0bb900  jmpr cc_NE,0x0bb90c
0bb902  movb RL2,0x4a4
0bb906  jmpr cc_NE,0x0bb90c
0bb908  jnb 0xfd6c.0xe,0x0bb918
0bb90c  LAB_0bb90c: mov 0xd3b8,0xff1c
0bb910  mov 0xd3d4,0xff1c
0bb914  jmpa cc_UC,0x0bbcac
0bb918  LAB_0bb918: movb RL1,0x4cb
0bb91c  jmpr cc_EQ,0x0bb926
0bb91e  mov 0xd3ca,0xff1c
0bb922  jmpa cc_UC,0x0bbcb0
0bb926  LAB_0bb926: movb RL1,0xc93c
0bb92a  jmpr cc_EQ,0x0bb940
0bb92c  cmpb RL1,#0x1
0bb92e  jmpr cc_EQ,0x0bb95a
0bb930  cmpb RL1,#0x2
0bb932  jmpa cc_EQ,0x0bbaee
0bb936  cmpb RL1,#0x3
0bb938  jmpa cc_EQ,0x0bbbee
0bb93c  jmpa cc_UC,0x0bbcb0
0bb940  LAB_0bb940: jnb 0xfd4e.0x2,0x0bb94a
0bb944  movb RL1,#0x1
0bb946  movb 0xc93c,RL1
0bb94a  LAB_0bb94a: mov r8,0xd3c6
0bb94e  mov 0xd3b8,r8
0bb952  mov 0xd3d4,r8
0bb956  jmpa cc_UC,0x0bbbc4
0bb95a  LAB_0bb95a: jnb 0xfdbe.0x0,0x0bb966
0bb95e  movb 0xc93c,0xff1c
0bb962  jmpa cc_UC,0x0bba26
0bb966  LAB_0bb966: jnb 0xfd4e.0x2,0x0bb9d4
0bb96a  cmp r8,0xd3b8
0bb96e  jmpr cc_SLT,0x0bb976
0bb970  cmp r9,0xd3b8
0bb974  jmpr cc_SLE,0x0bb9d4
0bb976  LAB_0bb976: movb RL1,#0x3
0bb978  movb 0xc93c,RL1
0bb97c  cmp r8,0xd3b8
0bb980  jmpr cc_SGE,0x0bb9ac
0bb982  mov r12,r8
0bb984  mov r13,0xd3b8
0bb988  calls 0x0a4e2a
0bb98c  mov r12,r4
0bb98e  mov r13,0xd3c4
0bb992  calls 0x0a449e
0bb996  mov 0xd3cc,r4
0bb99a  cmp r4,#0xffff
0bb99e  jmpr cc_SLT,0x0bb9a4
0bb9a0  mov 0xd3cc,0xff1e
0bb9a4  LAB_0bb9a4: mov 0xd3ce,r8
0bb9a8  jmpa cc_UC,0x0bba26
0bb9ac  LAB_0bb9ac: mov r12,r9
0bb9ae  mov r13,0xd3b8
0bb9b2  calls 0x0a4e2a
0bb9b6  mov r12,r4
0bb9b8  mov r13,0xd3c4
0bb9bc  calls 0x0a449e
0bb9c0  mov 0xd3cc,r4
0bb9c4  cmp r4,#0x1
0bb9c6  jmpr cc_SGT,0x0bb9ce
0bb9c8  mov r12,#0x1
0bb9ca  mov 0xd3cc,r12
0bb9ce  LAB_0bb9ce: mov 0xd3ce,r9
0bb9d2  jmpr cc_UC,0x0bba26
0bb9d4  LAB_0bb9d4: jb 0xfd4e.0x2,0x0bba26
0bb9d8  movb RL1,#0x2
0bb9da  movb 0xc93c,RL1
0bb9de  mov r12,0xd3c6
0bb9e2  mov r13,0xd3b8
0bb9e6  calls 0x0a4e2a
0bb9ea  mov r12,r4
0bb9ec  mov r13,0xd3c4
0bb9f0  calls 0x0a449e
0bb9f4  mov 0xd3cc,r4
0bb9f8  mov r12,0xd3b8
0bb9fc  cmp r12,0xd3c6
0bba00  jmpr cc_SLE,0x0bba0e
0bba02  cmp r4,#0xffff
0bba06  jmpr cc_SLT,0x0bba1c
0bba08  mov 0xd3cc,0xff1e
0bba0c  jmpr cc_UC,0x0bba1c
0bba0e  LAB_0bba0e: mov r12,0xd3cc
0bba12  cmp r12,#0x1
0bba14  jmpr cc_SGT,0x0bba1c
0bba16  mov r13,#0x1
0bba18  mov 0xd3cc,r13
0bba1c  LAB_0bba1c: mov r12,0xd3c6
0bba20  mov 0xd3c8,r12
0bba24  bset 0xfd4c.0x7
0bba26  LAB_0bba26: movb RL1,0xc93c
0bba2a  cmpb RL1,#0x1
0bba2c  jmpa cc_NE,0x0bbcb0
0bba30  movb RL2,0x4ae
0bba34  jmpr cc_EQ,0x0bba40
0bba36  movb RL3,0xcadb
0bba3a  movb 0xc93d,RL3
0bba3e  jmpr cc_UC,0x0bba48
0bba40  LAB_0bba40: movb RL1,0xc937
0bba44  movb 0xc93d,RL1
0bba48  LAB_0bba48: jnb 0xfd40.0xd,0x0bba76
0bba4c  mov r12,#0x928
0bba50  mov r13,#0x1d
0bba54  mov r14,0xd3ba
0bba58  add r14,#0x8000
0bba5c  calls 0x0a30b6
0bba60  mov r12,#0x1c92
0bba64  mov r13,#0x1f
0bba68  calls 0x0a31a0
0bba6c  add r4,#0x8000
0bba70  mov 0xd3ca,r4
0bba74  jmpr cc_UC,0x0bba98
0bba76  LAB_0bba76: mov r12,#0x9b1c
0bba7a  mov r13,0xd3ba
0bba7e  add r13,#0x8000
0bba82  movb RL1,0xc93d
0bba86  addb RL1,#0x80
0bba8a  movbz r14,RL1
0bba8c  calls 0x0a3da2
0bba90  add r4,#0x8000
0bba94  mov 0xd3ca,r4
0bba98  LAB_0bba98: mov r12,0xd3d2
0bba9c  mov r13,0xd3d4
0bbaa0  mov r14,0xd3ca
0bbaa4  mov r15,r14
0bbaa6  ashr r15,#0xf
0bbaa8  mov r1,r14
0bbaaa  shl r14,#0x8
0bbaac  shl r15,#0x8
0bbaae  shr r1,#0x8
0bbab0  or r15,r1
0bbab2  calls 0x0a4290
0bbab6  mov 0xd3d2,r4
0bbaba  mov 0xd3d4,r5
0bbabe  cmp r8,0xd3d4
0bbac2  jmpr cc_SGE,0x0bbad0
0bbac4  mov 0xd3b8,r8
0bbac8  mov 0xd3d4,r8
0bbacc  jmpa cc_UC,0x0bbcac
0bbad0  LAB_0bbad0: cmp r9,0xd3d4
0bbad4  jmpr cc_SLE,0x0bbae2
0bbad6  mov 0xd3b8,r9
0bbada  mov 0xd3d4,r9
0bbade  jmpa cc_UC,0x0bbcac
0bbae2  LAB_0bbae2: mov r8,0xd3d4
0bbae6  mov 0xd3b8,r8
0bbaea  jmpa cc_UC,0x0bbcb0
0bbaee  LAB_0bbaee: jb 0xfdbe.0x0,0x0bbafc
0bbaf2  mov r12,0xd3b8
0bbaf6  cmp r12,0xd3c6
0bbafa  jmpr cc_NE,0x0bbb04
0bbafc  LAB_0bbafc: movb 0xc93c,0xff1c
0bbb00  jmpa cc_UC,0x0bbb7a
0bbb04  LAB_0bbb04: jnb 0xfd4e.0x2,0x0bbb70
0bbb08  cmp r8,0xd3b8
0bbb0c  jmpr cc_SLT,0x0bbb14
0bbb0e  cmp r9,0xd3b8
0bbb12  jmpr cc_SLE,0x0bbb70
0bbb14  LAB_0bbb14: movb RL1,#0x3
0bbb16  movb 0xc93c,RL1
0bbb1a  cmp r8,0xd3b8
0bbb1e  jmpr cc_SGE,0x0bbb48
0bbb20  mov r12,r8
0bbb22  mov r13,0xd3b8
0bbb26  calls 0x0a4e2a
0bbb2a  mov r12,r4
0bbb2c  mov r13,0xd3c4
0bbb30  calls 0x0a449e
0bbb34  mov 0xd3cc,r4
0bbb38  cmp r4,#0xffff
0bbb3c  jmpr cc_SLT,0x0bbb42
0bbb3e  mov 0xd3cc,0xff1e
0bbb42  LAB_0bbb42: mov 0xd3ce,r8
0bbb46  jmpr cc_UC,0x0bbb7a
0bbb48  LAB_0bbb48: mov r12,r9
0bbb4a  mov r13,0xd3b8
0bbb4e  calls 0x0a4e2a
0bbb52  mov r12,r4
0bbb54  mov r13,0xd3c4
0bbb58  calls 0x0a449e
0bbb5c  mov 0xd3cc,r4
0bbb60  cmp r4,#0x1
0bbb62  jmpr cc_SGT,0x0bbb6a
0bbb64  mov r8,#0x1
0bbb66  mov 0xd3cc,r8
0bbb6a  LAB_0bbb6a: mov 0xd3ce,r9
0bbb6e  jmpr cc_UC,0x0bbb7a
0bbb70  LAB_0bbb70: jnb 0xfd4e.0x2,0x0bbb7c
0bbb74  movb RL1,#0x1
0bbb76  movb 0xc93c,RL1
0bbb7a  LAB_0bbb7a: bclr 0xfd4c.0x7
0bbb7c  LAB_0bbb7c: mov r12,0xd3c8
0bbb80  mov r13,0xd3b8
0bbb84  calls 0x0a4ebe
0bbb88  mov r8,r4
0bbb8a  mov r9,0xd3cc
0bbb8e  cmp r9,#0x0
0bbb90  jmpr cc_SGE,0x0bbb9a
0bbb92  mov r9,0xd3cc
0bbb96  neg r9
0bbb98  jmpr cc_UC,0x0bbb9e
0bbb9a  LAB_0bbb9a: mov r9,0xd3cc
0bbb9e  LAB_0bbb9e: cmp r8,r9
0bbba0  jmpr cc_UGT,0x0bbbac
0bbba2  mov r8,0xd3c8
0bbba6  mov 0xd3b8,r8
0bbbaa  jmpr cc_UC,0x0bbbbc
0bbbac  LAB_0bbbac: mov r12,0xd3b8
0bbbb0  mov r13,0xd3cc
0bbbb4  calls 0x0a4270
0bbbb8  mov 0xd3b8,r4
0bbbbc  LAB_0bbbbc: mov r8,0xd3b8
0bbbc0  mov 0xd3d4,r8
0bbbc4  LAB_0bbbc4: mov 0xd3d2,0xff1c
0bbbc8  movb RL1,0xc93c
0bbbcc  cmpb RL1,#0x1
0bbbce  jmpa cc_NE,0x0bbcb0
0bbbd2  calls 0x0bbcca
0bbbd6  mov r8,0xd3b8
0bbbda  cmp r8,0xd3d0
0bbbde  jmpa cc_SGT,0x0bbca4
0bbbe2  mov r9,0xd3d0
0bbbe6  mov 0xd3b8,r9
0bbbea  jmpa cc_UC,0x0bbca4
0bbbee  LAB_0bbbee: jnb 0xfdbe.0x0,0x0bbbfa
0bbbf2  movb 0xc93c,0xff1c
0bbbf6  jmpa cc_UC,0x0bbc64
0bbbfa  LAB_0bbbfa: jb 0xfd4e.0x2,0x0bbc4e
0bbbfe  movb RL1,#0x2
0bbc00  movb 0xc93c,RL1
0bbc04  mov r12,0xd3c6
0bbc08  mov r13,0xd3b8
0bbc0c  calls 0x0a4e2a
0bbc10  mov r12,r4
0bbc12  mov r13,0xd3c4
0bbc16  calls 0x0a449e
0bbc1a  mov 0xd3cc,r4
0bbc1e  mov r8,0xd3b8
0bbc22  cmp r8,0xd3c6
0bbc26  jmpr cc_SLE,0x0bbc34
0bbc28  cmp r4,#0xffff
0bbc2c  jmpr cc_SLT,0x0bbc42
0bbc2e  mov 0xd3cc,0xff1e
0bbc32  jmpr cc_UC,0x0bbc42
0bbc34  LAB_0bbc34: mov r8,0xd3cc
0bbc38  cmp r8,#0x1
0bbc3a  jmpr cc_SGT,0x0bbc42
0bbc3c  mov r9,#0x1
0bbc3e  mov 0xd3cc,r9
0bbc42  LAB_0bbc42: mov r8,0xd3c6
0bbc46  mov 0xd3c8,r8
0bbc4a  bset 0xfd4c.0x7
0bbc4c  jmpr cc_UC,0x0bbc64
0bbc4e  LAB_0bbc4e: jnb 0xfd4e.0x2,0x0bbc64
0bbc52  cmp r8,0xd3b8
0bbc56  jmpr cc_SLT,0x0bbc64
0bbc58  cmp r9,0xd3b8
0bbc5c  jmpr cc_SGT,0x0bbc64
0bbc5e  movb RL1,#0x1
0bbc60  movb 0xc93c,RL1
0bbc64  LAB_0bbc64: mov r12,0xd3ce
0bbc68  mov r13,0xd3b8
0bbc6c  calls 0x0a4ebe
0bbc70  mov r8,r4
0bbc72  mov r9,0xd3cc
0bbc76  cmp r9,#0x0
0bbc78  jmpr cc_SGE,0x0bbc82
0bbc7a  mov r9,0xd3cc
0bbc7e  neg r9
0bbc80  jmpr cc_UC,0x0bbc86
0bbc82  LAB_0bbc82: mov r9,0xd3cc
0bbc86  LAB_0bbc86: cmp r8,r9
0bbc88  jmpr cc_UGT,0x0bbc94
0bbc8a  mov r8,0xd3ce
0bbc8e  mov 0xd3b8,r8
0bbc92  jmpr cc_UC,0x0bbca4
0bbc94  LAB_0bbc94: mov r12,0xd3b8
0bbc98  mov r13,0xd3cc
0bbc9c  calls 0x0a4270
0bbca0  mov 0xd3b8,r4
0bbca4  LAB_0bbca4: mov r8,0xd3b8
0bbca8  mov 0xd3d4,r8
0bbcac  LAB_0bbcac: mov 0xd3d2,0xff1c
0bbcb0  LAB_0bbcb0: movbz r1,0xc936
0bbcb4  shl r1,#0x1
0bbcb6  andb RL1,#0x7
0bbcb8  movb RL2,#0x0
0bbcba  bmov r2.0x0,0xfd4c.0x7
0bbcbe  orb RL1,RL2
0bbcc0  movb 0xc936,RL1
0bbcc4  mov r8,[r0+]
0bbcc6  mov r9,[r0+]
0bbcc8  rets
*/
