// knk_ctrl_init @ 0c1d5a  (138 bytes)

/* engine-stop/power-on init of knock state, noise floors, thresholds, retards, 0xFDAE=0, sets
   0xFD50.13 */

void knk_ctrl_init(void)

{
  ushort uVar1;
  ushort uVar2;
  
  v_knk_rpm32_hyst = v_rpm32;
  v_knk_load_hyst = v_air_charge_pred._1_1_;
  v_knk_glob_inc_tmr = c_knk_glob_inc_tmr;
  v_knk_glob_dec_tmr = c_knk_glob_dec_tmr;
  v_knk_dyn_avg = 0x80;
  v_knk_retard_avg = 0x80;
  v_knk_init_skip = 4;
  v_knk_diag_hold = 0;
  v_knk_trans_hold_cbdd = 0;
  v_knk_flags = 0;
  v_knk_det_bits = 0;
  v_knk_trans_hold = 0;
  v_cam_flags = v_cam_flags | 0x2000;
  v_knk_ref_cyl_ret = 0x80;
  uVar2 = 0;
  do {
    uVar1 = uVar2 << 1;
    *(ushort *)((int3)&v_knk_noise_floor + (uint3)uVar1) = (ushort)c_knk_thr_max << 8;
    (&v_knk_thr_cyl)[uVar2] = 0xff;
    (&v_knk_retard_cyl)[uVar2] = 0x80;
    *(undefined2 *)((int3)&v_knk_cell_ret_cur + (uint3)uVar1) = 0x8000;
    *(undefined2 *)((int3)&v_knk_adapt_sum_cyl + (uint3)uVar1) = 0x8000;
    *(undefined2 *)((int3)&v_knk_dyn_ret_cyl + (uint3)uVar1) = 0x8000;
    (&v_knk_prev_cell)[uVar2] = 0;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 4);
  return;
}


/* ---- disassembly ----
0c1d5a  movb RL1,0xcada
0c1d5e  movb 0xca6f,RL1
0c1d62  movb RL2,0xd6df
0c1d66  movb 0xca6e,RL2
0c1d6a  mov r12,0x55e
0c1d6e  mov 0xd6a8,r12
0c1d72  mov r13,0x55c
0c1d76  mov 0xd6aa,r13
0c1d7a  movb RL3,#0x80
0c1d7e  movb 0xca5f,RL3
0c1d82  movb 0xca60,RL3
0c1d86  movb RL4,#0x4
0c1d88  movb 0xca67,RL4
0c1d8c  movb 0xca71,0xff1c
0c1d90  movb 0xcbdd,0xff1c
0c1d94  mov 0xfdae,0xff1c
0c1d98  mov 0xd6a6,0xff1c
0c1d9c  movb 0xca70,0xff1c
0c1da0  bset 0xfd50.0xd
0c1da2  movb 0xca74,RL3
0c1da6  mov r12,#0x0
0c1da8  LAB_0c1da8: movbz r14,0x1e1
0c1dac  shl r14,#0x8
0c1dae  mov r13,r12
0c1db0  shl r13,#0x1
0c1db2  mov [r13+#0xd686],r14
0c1db6  movb RL1,#0xff
0c1dba  movb [r12+#0xca6a],RL1
0c1dbe  movb RL2,#0x80
0c1dc2  movb [r12+#0xca5a],RL2
0c1dc6  mov r14,#0x8000
0c1dca  mov [r13+#0xd68e],r14
0c1dce  mov [r13+#0xd69e],r14
0c1dd2  mov [r13+#0xd696],r14
0c1dd6  movb RL3,#0x0
0c1dd8  movb [r12+#0xca63],RL3
0c1ddc  add r12,#0x1
0c1dde  cmp r12,#0x4
0c1de0  jmpr cc_C,0x0c1da8
0c1de2  rets
*/
