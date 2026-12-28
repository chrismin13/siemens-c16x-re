// cam_flush_wave_step @ 0be618  (212 bytes)

/* 10 ms cold-oil cam solenoid flush square-wave generator (FD50.10 -> v_cam_flush_duty) */

void cam_flush_wave_step(void)

{
  undefined1 uVar1;
  
  if (((v_cam_flags & 0x400) == 0) || (c_cam_flush_max_cyc < v_cam_flush_cyc)) {
    if (v_cam_flush_active != '\0') {
      v_idle_cl_flags = v_idle_cl_flags & 0xbfff;
      v_cam_flush_active = '\0';
    }
  }
  else if (v_cam_flush_active == '\0') {
    v_idle_cl_flags = v_idle_cl_flags & 0x7fff;
    v_cam_flush_step = 1;
    v_cam_flush_active = '\x01';
  }
  if (v_cam_flush_active != '\0') {
    if ((v_idle_cl_flags & 0x8000) == 0) {
      v_idle_cl_flags = v_idle_cl_flags | 0x8000;
      DAT_00d3f6 = v_cam_tick_10ms;
    }
    else if ((((v_idle_cl_flags & 0x4000) == 0) && ((v_pwr_flags & 0x800) != 0)) &&
            ((ushort)c_cam_flush_delay <= (ushort)(v_cam_tick_10ms - DAT_00d3f6))) {
      v_idle_cl_flags = v_idle_cl_flags | 0x4000;
    }
    if ((v_idle_cl_flags & 0x4000) != 0) {
      if (c_cam_flush_half_per < v_cam_flush_step) {
        uVar1 = lib_step1d_u8_x8(0x9c2a,v_cam_flush_step);
        v_cam_flush_duty = lib_mul_u8_shr7_sat(uVar1,v_cam_pwm_scale_a);
      }
      else {
        uVar1 = lib_step1d_u8_x8(0x9c2a,v_cam_flush_step);
        v_cam_flush_duty = lib_mul_u8_shr7_sat(uVar1,v_cam_pwm_scale_b);
      }
      if (v_cam_flush_step != 0xff) {
        v_cam_flush_step = v_cam_flush_step + 1;
      }
      if (((ushort)c_cam_flush_half_per * 2 < (ushort)v_cam_flush_step) &&
         (v_cam_flush_step = 1, v_cam_flush_cyc != 0xff)) {
        v_cam_flush_cyc = v_cam_flush_cyc + 1;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0be618  jnb 0xfd50.0xa,0x0be63a
0be61c  movb RL1,0xc945
0be620  cmpb RL1,0x13f
0be624  jmpr cc_UGT,0x0be63a
0be626  movb RL2,0xc947
0be62a  jmpr cc_NE,0x0be646
0be62c  bclr 0xfd4e.0xf
0be62e  movb RL3,#0x1
0be630  movb 0xc946,RL3
0be634  movb 0xc947,RL3
0be638  jmpr cc_UC,0x0be646
0be63a  LAB_0be63a: movb RL1,0xc947
0be63e  jmpr cc_EQ,0x0be646
0be640  bclr 0xfd4e.0xe
0be642  movb 0xc947,0xff1c
0be646  LAB_0be646: movb RL1,0xc947
0be64a  jmpa cc_EQ,0x0be6ea
0be64e  jb 0xfd4e.0xf,0x0be65e
0be652  bset 0xfd4e.0xf
0be654  mov r12,0xd67a
0be658  mov 0xd3f6,r12
0be65c  jmpr cc_UC,0x0be678
0be65e  LAB_0be65e: jb 0xfd4e.0xe,0x0be678
0be662  jnb 0xfd8a.0xb,0x0be678
0be666  mov r12,0xd67a
0be66a  sub r12,0xd3f6
0be66e  movbz r13,0x2f8
0be672  cmp r12,r13
0be674  jmpr cc_C,0x0be678
0be676  bset 0xfd4e.0xe
0be678  LAB_0be678: jnb 0xfd4e.0xe,0x0be6ea
0be67c  movb RL1,0xc946
0be680  cmpb RL1,0x14b
0be684  jmpr cc_UGT,0x0be6a0
0be686  mov r12,#0x9c2a
0be68a  movbz r13,RL1
0be68c  calls 0x0a3fdc
0be690  movbz r12,RL4
0be692  movbz r13,0xc954
0be696  calls 0x0a4ae0
0be69a  movb 0xc944,RL4
0be69e  jmpr cc_UC,0x0be6ba
0be6a0  LAB_0be6a0: mov r12,#0x9c2a
0be6a4  movbz r13,0xc946
0be6a8  calls 0x0a3fdc
0be6ac  movbz r12,RL4
0be6ae  movbz r13,0xc953
0be6b2  calls 0x0a4ae0
0be6b6  movb 0xc944,RL4
0be6ba  LAB_0be6ba: movb RL1,0xc946
0be6be  cmpb RL1,#0xff
0be6c2  jmpr cc_NC,0x0be6c8
0be6c4  subb 0xc946,0xff1e
0be6c8  LAB_0be6c8: movbz r12,0xc946
0be6cc  movbz r13,0x14b
0be6d0  shl r13,#0x1
0be6d2  cmp r12,r13
0be6d4  jmpr cc_ULE,0x0be6ea
0be6d6  movb RL1,#0x1
0be6d8  movb 0xc946,RL1
0be6dc  movb RL2,0xc945
0be6e0  cmpb RL2,#0xff
0be6e4  jmpr cc_NC,0x0be6ea
0be6e6  subb 0xc945,0xff1e
0be6ea  LAB_0be6ea: rets
*/
