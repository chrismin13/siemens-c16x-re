// idle_pd_ctrl @ 0bb648  (650 bytes)

/* task 0x86 (10 ms): idle P/D torque. calls idle_cl_enable; error 0xD3BA = 0xE170 (gain map 0x91B60
   = 1.0); gradient 0xC937 = PT1(0xCADB, cal 0x7053A); in closed loop: not engaged 0xD3C0 = map
   0x91B04(error, gradient*map 0x91B10(coolant, run time)), engaged = map 0x91AF8(error, gradient) *
   gear curve 0x782BA; ramp-out cal 0x70756 (20, engaged) / 0x70758 (5) passes; outputs P 0xD3B4 =
   0xD3C0*curve 0x7AB8C(coolant) (air), D 0xD3B6 = 0xD3C0*curve 0x7AB7C(coolant) (spark) */

void idle_pd_ctrl(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  
  idle_cl_enable();
  v_idle_grad_f16 = lib_lerp_s16(v_idle_grad_f16,(short)v_rpm_grad << 8,c_idle_grad_k);
  v_idle_grad_f = (char)((ushort)v_idle_grad_f16 >> 8);
  uVar1 = lib_map2d_u16_x16y16(0x9b60,v_idle_err + -0x8000,v_air_charge_cyl);
  v_idle_err_f = lib_lerp_s16(v_idle_err_f,v_idle_err,uVar1);
  if (((c_idle_pd_off != '\0') || (c_idle_ctrl_off != '\0')) || ((v_tq_ctrl_flags & 0x4000) != 0)) {
    v_idle_pd_tq = 0;
    v_idle_tq_p = 0;
    v_idle_tq_spark = 0;
    goto LAB_0bb8b8;
  }
  if (v_idle_pd_state == '\0') {
    if ((v_idle_cl_flags & 4) != 0) {
      v_idle_pd_state = '\x01';
      v_cyl_cut_flags = v_cyl_cut_flags & 0xfdff;
    }
LAB_0bb852:
    v_idle_pd_tq = 0;
  }
  else if (v_idle_pd_state == '\x01') {
    if ((v_eng_flags & 1) == 0) {
      if ((v_idle_cl_flags & 4) == 0) {
        v_idle_pd_state = '\x02';
        uVar1 = c_idle_pd_ramp_eng;
        if ((v_drv_flags & 0x2000) == 0) {
          uVar1 = c_idle_pd_ramp_dis;
        }
        uVar2 = lib_sub_sat_s16(0,v_idle_pd_tq);
        v_idle_pd_ramp_step = lib_div_s16_u16_rnd(uVar2,uVar1);
        if ((short)v_idle_pd_tq < 1) {
          if ((short)v_idle_pd_ramp_step < 2) {
            v_idle_pd_ramp_step = 1;
          }
        }
        else if (-2 < (short)v_idle_pd_ramp_step) {
          v_idle_pd_ramp_step = 0xffff;
        }
        v_cyl_cut_flags = v_cyl_cut_flags | 0x100;
      }
    }
    else {
      v_idle_pd_state = '\0';
    }
    if (v_idle_pd_state == '\x01') {
      if (c_idle_pd_raw_grad == '\0') {
        v_idle_pd_grad = v_idle_grad_f;
      }
      else {
        v_idle_pd_grad = v_rpm_grad;
      }
      if ((v_drv_flags & 0x2000) == 0) {
        v_idle_pd_grad_gain = lib_map2d_u8_x8y16(0x9b10,v_ect,v_run_time_100ms);
        v_idle_pd_grad_scaled = lib_mul_s8_u8_shr7_sat((short)v_idle_pd_grad,v_idle_pd_grad_gain);
        sVar3 = lib_map2d_u16_x16y8(0x9b04,v_idle_err_f + -0x8000,v_idle_pd_grad_scaled + -0x80);
        v_idle_pd_tq = sVar3 + 0x8000;
      }
      else {
        sVar3 = lib_map2d_u16_x16y8(0x9af8,v_idle_err_f + -0x8000,v_idle_pd_grad + -0x80);
        lib_axis_idx_a_u8(0x2d0,0x1d,v_gear_copy_a);
        uVar1 = lib_split1d_step_u16(0x2ba,0x1e);
        v_idle_pd_tq_eng = lib_mul_s16_u16_shr15_sat(sVar3 + -0x8000,uVar1);
        if ((short)v_idle_pd_tq < (short)v_idle_pd_tq_eng) {
          v_cyl_cut_flags = v_cyl_cut_flags | 0x200;
        }
        if (((v_cyl_cut_flags & 0x200) != 0) || (c_idle_pd_eng_direct != '\0')) {
          v_idle_pd_tq = v_idle_pd_tq_eng;
        }
      }
    }
  }
  else if (v_idle_pd_state == '\x02') {
    if (((v_eng_flags & 1) == 0) && (v_idle_pd_tq != 0)) {
      if ((v_idle_cl_flags & 4) != 0) {
        v_idle_pd_state = '\x01';
        v_cyl_cut_flags = v_cyl_cut_flags & 0xfcff;
      }
    }
    else {
      v_idle_pd_state = '\0';
      v_cyl_cut_flags = v_cyl_cut_flags & 0xfeff;
    }
    uVar4 = v_idle_pd_ramp_step;
    if ((short)v_idle_pd_ramp_step < 0) {
      uVar4 = -v_idle_pd_ramp_step;
    }
    uVar5 = v_idle_pd_tq;
    if ((short)v_idle_pd_tq < 0) {
      uVar5 = -v_idle_pd_tq;
    }
    if (uVar5 < uVar4) goto LAB_0bb852;
    v_idle_pd_tq = lib_add_sat_s16(v_idle_pd_tq,v_idle_pd_ramp_step);
  }
  lib_axis_set_a_u8(0x428,0x1d,v_ect);
  if (c_idle_p_off == '\0') {
    uVar1 = lib_split1d_u16(0x2b8c,0x1e);
    v_idle_tq_p = lib_mul_s16_u16_shr15_sat(v_idle_pd_tq,uVar1);
  }
  else {
    v_idle_tq_p = 0;
  }
  uVar1 = lib_split1d_u16(0x2b7c,0x1e);
  v_idle_tq_spark = lib_mul_s16_u16_shr15_sat(v_idle_pd_tq,uVar1);
LAB_0bb8b8:
  v_idle_pd_ramp_hist = (v_idle_pd_ramp_hist & 0xf) << 1 | (byte)(v_cyl_cut_flags >> 8) & 1;
  return;
}


/* ---- disassembly ----
0bb648  mov [-r0],r8
0bb64a  calls 0x0bbec6
0bb64e  mov r12,0xd3bc
0bb652  movbs r13,0xcadb
0bb656  shl r13,#0x8
0bb658  mov r14,0x53a
0bb65c  calls 0x0a4352
0bb660  mov 0xd3bc,r4
0bb664  ashr r4,#0x8
0bb666  movb 0xc937,RL4
0bb66a  mov r12,#0x9b60
0bb66e  mov r13,0xe170
0bb672  add r13,#0x8000
0bb676  mov r14,0xd6ea
0bb67a  calls 0x0a3ec4
0bb67e  mov r14,r4
0bb680  mov r12,0xd3ba
0bb684  mov r13,0xe170
0bb688  calls 0x0a4352
0bb68c  mov 0xd3ba,r4
0bb690  movb RL1,0x4cd
0bb694  jmpr cc_NE,0x0bb6a0
0bb696  movb RL2,0x4a4
0bb69a  jmpr cc_NE,0x0bb6a0
0bb69c  jnb 0xfd6c.0xe,0x0bb6b0
0bb6a0  LAB_0bb6a0: mov 0xd3c0,0xff1c
0bb6a4  mov 0xd3b4,0xff1c
0bb6a8  mov 0xd3b6,0xff1c
0bb6ac  jmpa cc_UC,0x0bb8b8
0bb6b0  LAB_0bb6b0: movb RL1,0xc93a
0bb6b4  jmpr cc_EQ,0x0bb6c4
0bb6b6  cmpb RL1,#0x1
0bb6b8  jmpr cc_EQ,0x0bb6d8
0bb6ba  cmpb RL1,#0x2
0bb6bc  jmpa cc_EQ,0x0bb806
0bb6c0  jmpa cc_UC,0x0bb868
0bb6c4  LAB_0bb6c4: jb 0xfd4e.0x2,0x0bb6cc
0bb6c8  jmpa cc_UC,0x0bb852
0bb6cc  LAB_0bb6cc: movb RL1,#0x1
0bb6ce  movb 0xc93a,RL1
0bb6d2  bclr 0xfd4c.0x9
0bb6d4  jmpa cc_UC,0x0bb852
0bb6d8  LAB_0bb6d8: jnb 0xfdbe.0x0,0x0bb6e2
0bb6dc  movb 0xc93a,0xff1c
0bb6e0  jmpr cc_UC,0x0bb736
0bb6e2  LAB_0bb6e2: jb 0xfd4e.0x2,0x0bb736
0bb6e6  movb RL1,#0x2
0bb6e8  movb 0xc93a,RL1
0bb6ec  jnb 0xfd40.0xd,0x0bb6f6
0bb6f0  mov r12,0x756
0bb6f4  jmpr cc_UC,0x0bb6fa
0bb6f6  LAB_0bb6f6: mov r12,0x758
0bb6fa  LAB_0bb6fa: mov r8,r12
0bb6fc  mov r12,#0x0
0bb6fe  mov r13,0xd3c0
0bb702  calls 0x0a4e2a
0bb706  mov r12,r4
0bb708  mov r13,r8
0bb70a  calls 0x0a449e
0bb70e  mov 0xd3be,r4
0bb712  mov r8,0xd3c0
0bb716  cmp r8,#0x0
0bb718  jmpr cc_SLE,0x0bb726
0bb71a  cmp r4,#0xffff
0bb71e  jmpr cc_SLT,0x0bb734
0bb720  mov 0xd3be,0xff1e
0bb724  jmpr cc_UC,0x0bb734
0bb726  LAB_0bb726: mov r8,0xd3be
0bb72a  cmp r8,#0x1
0bb72c  jmpr cc_SGT,0x0bb734
0bb72e  mov r12,#0x1
0bb730  mov 0xd3be,r12
0bb734  LAB_0bb734: bset 0xfd4c.0x8
0bb736  LAB_0bb736: movb RL1,0xc93a
0bb73a  cmpb RL1,#0x1
0bb73c  jmpa cc_NE,0x0bb868
0bb740  movb RL2,0x4af
0bb744  jmpr cc_EQ,0x0bb750
0bb746  movb RL3,0xcadb
0bb74a  movb 0xc938,RL3
0bb74e  jmpr cc_UC,0x0bb758
0bb750  LAB_0bb750: movb RL1,0xc937
0bb754  movb 0xc938,RL1
0bb758  LAB_0bb758: jnb 0xfd40.0xd,0x0bb7c4
0bb75c  mov r12,#0x9af8
0bb760  mov r13,0xd3ba
0bb764  add r13,#0x8000
0bb768  movb RL1,0xc938
0bb76c  addb RL1,#0x80
0bb770  movbz r14,RL1
0bb772  calls 0x0a3da2
0bb776  mov r8,r4
0bb778  add r8,#0x8000
0bb77c  mov r12,#0x2d0
0bb780  mov r13,#0x1d
0bb784  movbz r14,0xcbc2
0bb788  calls 0x0a33a8
0bb78c  mov r12,#0x2ba
0bb790  mov r13,#0x1e
0bb794  calls 0x0a3364
0bb798  mov r13,r4
0bb79a  mov r12,r8
0bb79c  calls 0x0a4a5a
0bb7a0  mov 0xd3c2,r4
0bb7a4  cmp r4,0xd3c0
0bb7a8  jmpr cc_SLE,0x0bb7ac
0bb7aa  bset 0xfd4c.0x9
0bb7ac  LAB_0bb7ac: jb 0xfd4c.0x9,0x0bb7b8
0bb7b0  movb RL1,0x4d8
0bb7b4  jmpa cc_EQ,0x0bb868
0bb7b8  LAB_0bb7b8: mov r8,0xd3c2
0bb7bc  mov 0xd3c0,r8
0bb7c0  jmpa cc_UC,0x0bb868
0bb7c4  LAB_0bb7c4: mov r12,#0x9b10
0bb7c8  movbz r13,0xcb55
0bb7cc  mov r14,0xe742
0bb7d0  calls 0x0a37e4
0bb7d4  movb 0xc93b,RL4
0bb7d8  movbs r12,0xc938
0bb7dc  movbz r13,RL4
0bb7de  calls 0x0a48a4
0bb7e2  movb 0xc939,RL4
0bb7e6  mov r12,#0x9b04
0bb7ea  mov r13,0xd3ba
0bb7ee  add r13,#0x8000
0bb7f2  addb RL4,#0x80
0bb7f6  movbz r14,RL4
0bb7f8  calls 0x0a3da2
0bb7fc  add r4,#0x8000
0bb800  mov 0xd3c0,r4
0bb804  jmpr cc_UC,0x0bb868
0bb806  LAB_0bb806: jb 0xfdbe.0x0,0x0bb810
0bb80a  mov r8,0xd3c0
0bb80e  jmpr cc_NE,0x0bb818
0bb810  LAB_0bb810: movb 0xc93a,0xff1c
0bb814  bclr 0xfd4c.0x8
0bb816  jmpr cc_UC,0x0bb826
0bb818  LAB_0bb818: jnb 0xfd4e.0x2,0x0bb826
0bb81c  movb RL1,#0x1
0bb81e  movb 0xc93a,RL1
0bb822  bclr 0xfd4c.0x8
0bb824  bclr 0xfd4c.0x9
0bb826  LAB_0bb826: mov r8,0xd3be
0bb82a  cmp r8,#0x0
0bb82c  jmpr cc_SGE,0x0bb836
0bb82e  mov r8,0xd3be
0bb832  neg r8
0bb834  jmpr cc_UC,0x0bb83a
0bb836  LAB_0bb836: mov r8,0xd3be
0bb83a  LAB_0bb83a: mov r12,0xd3c0
0bb83e  cmp r12,#0x0
0bb840  jmpr cc_SGE,0x0bb84a
0bb842  mov r12,0xd3c0
0bb846  caseD_f8: neg r12
0bb848  jmpr cc_UC,0x0bb84e
0bb84a  LAB_0bb84a: mov r12,0xd3c0
0bb84e  LAB_0bb84e: cmp r8,r12
0bb850  jmpr cc_ULE,0x0bb858
0bb852  LAB_0bb852: mov 0xd3c0,0xff1c
0bb856  jmpr cc_UC,0x0bb868
0bb858  LAB_0bb858: mov r12,0xd3c0
0bb85c  mov r13,0xd3be
0bb860  calls 0x0a4270
0bb864  mov 0xd3c0,r4
0bb868  LAB_0bb868: mov r12,#0x428
0bb86c  mov r13,#0x1d
0bb870  movbz r14,0xcb55
0bb874  calls 0x0a3002
0bb878  movb RL1,0x4d9
0bb87c  jmpr cc_EQ,0x0bb884
0bb87e  mov 0xd3b4,0xff1c
0bb882  jmpr cc_UC,0x0bb89e
0bb884  LAB_0bb884: mov r12,#0x2b8c
0bb888  mov r13,#0x1e
0bb88c  calls 0x0a31a0
0bb890  mov r13,r4
0bb892  mov r12,0xd3c0
0bb896  calls 0x0a4a5a
0bb89a  mov 0xd3b4,r4
0bb89e  LAB_0bb89e: mov r12,#0x2b7c
0bb8a2  mov r13,#0x1e
0bb8a6  calls 0x0a31a0
0bb8aa  mov r13,r4
0bb8ac  mov r12,0xd3c0
0bb8b0  calls 0x0a4a5a
0bb8b4  mov 0xd3b6,r4
0bb8b8  LAB_0bb8b8: movbz r1,0xc935
0bb8bc  shl r1,#0x1
0bb8be  andb RL1,#0x1f
0bb8c2  movb RL2,#0x0
0bb8c4  bmov r2.0x0,0xfd4c.0x8
0bb8c8  orb RL1,RL2
0bb8ca  movb 0xc935,RL1
0bb8ce  mov r8,[r0+]
0bb8d0  rets
*/
