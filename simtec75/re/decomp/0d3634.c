// tq_loss_model @ 0d3634  (312 bytes)

/* called by 0ce720 (10 ms Q2): computes 0xE658 = D700-D702, 0xE650 = map 0x7DF8A(rpm, dP), 0xE64E =
   0xE650 + 0xE64A + 0xE64C + 0xD39A + 0xD392/D394; 0xE648 = PT1(k=70134/256) of [map(rpm,
   706b8=8442 if nonzero) + non-pump + 0xE4BC*701af/256 + 0xE4EC]; 0xE656 = map 0x92588(rpm, ECT);
   FD72.15 = (0xE654 < 0xE656) */

void tq_loss_model(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  
  v_air_dp_inlet_man = lib_sub_sat_u16(v_air_p_up_nom,v_air_p_man);
  lib_axis_set_a_u16(0x7ce,0x1d,v_rpm);
  lib_axis_set_b_u16(0x7f0,0x1d,v_air_dp_inlet_man);
  sVar1 = lib_split2d_u16(0x1f8a,0x1f);
  v_tq_loss_pump = sVar1 + -0x8000;
  if ((v_trans_mode != '\x01') || (uVar3 = v_idle_adapt_1_rpm, (DAT_00fd30 & 8) == 0)) {
    uVar3 = v_idle_adapt_0_rpm;
  }
  uVar2 = lib_add_sat_s16(v_tq_loss_coolant,v_tq_loss_start);
  uVar2 = lib_add_sat_s16(uVar2,v_idle_adapt_ac_used);
  uVar3 = lib_add_sat_s16(uVar2,uVar3);
  v_tq_loss_raw = lib_add_sat_s16(v_tq_loss_pump,uVar3);
  lib_axis_set_b_u16(0x7f0,0x1d,c_tq_loss_dp_fixed);
  sVar1 = lib_split2d_u16(0x1f8a,0x1f);
  DAT_00e652 = sVar1 + -0x8000;
  if (c_tq_loss_dp_fixed == 0) {
    uVar3 = lib_mul_s16_u8_shr8(v_tq_load_sum,c_tq_loss_e4bc_gain);
    uVar3 = lib_add3_sat_s16(v_tq_loss_raw,uVar3,v_tq_loss_aux);
  }
  else {
    uVar2 = lib_mul_s16_u8_shr8(v_tq_load_sum,c_tq_loss_e4bc_gain);
    uVar3 = lib_add_sat_s16(DAT_00e652,uVar3);
    uVar3 = lib_add3_sat_s16(uVar3,uVar2,v_tq_loss_aux);
  }
  v_tq_loss_f = lib_lerp_s16(v_tq_loss_f,uVar3,(ushort)c_tq_loss_filt_k << 8);
  sVar1 = lib_map2d_u16_x16y8(0xa588,v_rpm,v_ect);
  v_tq_loss_floor = sVar1 + -0x8000;
  if (v_tq_loss_sum < sVar1 + -0x8000) {
    v_tq_interv_flags = v_tq_interv_flags | 0x8000;
  }
  else {
    v_tq_interv_flags = v_tq_interv_flags & 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0d3634  mov [-r0],r8
0d3636  mov r12,0xd700
0d363a  mov r13,0xd702
0d363e  calls 0x0a4eb2
0d3642  mov 0xe658,r4
0d3646  mov r12,#0x7ce
0d364a  mov r13,#0x1d
0d364e  mov r14,0xe15a
0d3652  calls 0x0a30b6
0d3656  mov r12,#0x7f0
0d365a  mov r13,#0x1d
0d365e  mov r14,0xe658
0d3662  calls 0x0a310a
0d3666  mov r12,#0x1f8a
0d366a  mov r13,#0x1f
0d366e  calls 0x0a3296
0d3672  add r4,#0x8000
0d3676  mov 0xe650,r4
0d367a  movb RL1,0xcbba
0d367e  cmpb RL1,#0x1
0d3680  jmpr cc_NE,0x0d368c
0d3682  jnb 0xfd30.0x3,0x0d368c
0d3686  mov r8,0xd394
0d368a  jmpr cc_UC,0x0d3690
0d368c  LAB_0d368c: mov r8,0xd392
0d3690  LAB_0d3690: mov r12,0xe64a
0d3694  mov r13,0xe64c
0d3698  calls 0x0a4270
0d369c  mov r12,r4
0d369e  mov r13,0xd39a
0d36a2  calls 0x0a4270
0d36a6  mov r12,r4
0d36a8  mov r13,r8
0d36aa  calls 0x0a4270
0d36ae  mov r8,r4
0d36b0  mov r12,0xe650
0d36b4  mov r13,r8
0d36b6  calls 0x0a4270
0d36ba  mov 0xe64e,r4
0d36be  mov r12,#0x7f0
0d36c2  mov r13,#0x1d
0d36c6  mov r14,0x6b8
0d36ca  calls 0x0a310a
0d36ce  mov r12,#0x1f8a
0d36d2  mov r13,#0x1f
0d36d6  calls 0x0a3296
0d36da  add r4,#0x8000
0d36de  mov 0xe652,r4
0d36e2  mov r12,0x6b8
0d36e6  jmpr cc_NE,0x0d3706
0d36e8  mov r12,0xe4bc
0d36ec  movbz r13,0x1af
0d36f0  calls 0x0a4970
0d36f4  mov r13,r4
0d36f6  mov r12,0xe64e
0d36fa  mov r14,0xe4ec
0d36fe  calls 0x0a432e
0d3702  mov r8,r4
0d3704  jmpr cc_UC,0x0d372c
0d3706  LAB_0d3706: mov r12,0xe4bc
0d370a  movbz r13,0x1af
0d370e  calls 0x0a4970
0d3712  mov [-r0],r4
0d3714  mov r12,0xe652
0d3718  mov r13,r8
0d371a  calls 0x0a4270
0d371e  mov r12,r4
0d3720  mov r14,0xe4ec
0d3724  mov r13,[r0+]
0d3726  calls 0x0a432e
0d372a  mov r8,r4
0d372c  LAB_0d372c: mov r12,0xe648
0d3730  mov r13,r8
0d3732  movbz r14,0x134
0d3736  shl r14,#0x8
0d3738  calls 0x0a4352
0d373c  mov 0xe648,r4
0d3740  mov r12,#0xa588
0d3744  mov r13,0xe15a
0d3748  movbz r14,0xcb55
0d374c  calls 0x0a3da2
0d3750  add r4,#0x8000
0d3754  mov 0xe656,r4
0d3758  mov r8,0xe654
0d375c  cmp r8,0xe656
0d3760  jmpr cc_SGE,0x0d3766
0d3762  bset 0xfd72.0xf
0d3764  jmpr cc_UC,0x0d3768
0d3766  LAB_0d3766: bclr 0xfd72.0xf
0d3768  LAB_0d3768: mov r8,[r0+]
0d376a  rets
*/
