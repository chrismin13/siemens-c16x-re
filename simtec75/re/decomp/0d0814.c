// tq_pedal_demand @ 0d0814  (644 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* driver demand 0xE4BE (0..32768) from pedal 0xCB35 and filtered rpm 0xE4C6/0xE4C8: lerp(standstill
   map, moving map, 0xE4C4) per normal/Sport, then lerp(normal, Sport, 0xE4CA); maps by 0xCBBA;
   single map 0x92214 when 0xFD34.8; runs every 20 ms (alternate calls of task 0x81); rpm inputs are
   PT1 copies with k 255/256 */

void tq_pedal_demand(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  
  if ((((DAT_00fda4 & 0x200) == 0) && ((DAT_00fda4 & 0x800) == 0)) && ((DAT_00fda4 & 0x400) == 0)) {
    if ((DAT_00fd32 & 0x4000) == 0) {
      v_sport_blend = lib_sub_sat_u16(v_sport_blend,c_sport_blend_down);
    }
    else {
      v_sport_blend = lib_add_sat_u16(v_sport_blend,c_sport_blend_up);
    }
    if (0x8000 < v_sport_blend) {
      v_tps_start_flags = v_tps_start_flags | 0x8000;
      goto LAB_0d085a;
    }
  }
  else {
    v_sport_blend = 0;
  }
  v_tps_start_flags = v_tps_start_flags & 0x7fff;
LAB_0d085a:
  if (v_vehicle_speed < c_ped_standstill_kmh) {
    v_standstill_blend = lib_sub_sat_u16(v_standstill_blend,c_pedal_standstill_step);
  }
  else if (c_ped_moving_kmh < v_vehicle_speed) {
    v_standstill_blend = lib_add_sat_u16(v_standstill_blend,_c_ped_moving_ramp);
  }
  uVar1 = lib_absdiff_u16(v_rpm,v_rpm_f_pedal_b);
  if (c_ped_rpm_filt_band < uVar1) {
    v_rpm_f_pedal_b = lib_lerp_u16(v_rpm_f_pedal_b,v_rpm,(ushort)c_ped_rpm_filt_k_b << 8);
  }
  else {
    v_rpm_f_pedal_b = lib_lerp_u16(v_rpm_f_pedal_b,v_rpm,(ushort)c_ped_rpm_filt_k_c << 8);
  }
  uVar1 = lib_absdiff_u16(v_rpm,v_rpm_f_pedal_a);
  if (c_ped_rpm_filt_band < uVar1) {
    v_rpm_f_pedal_a = lib_lerp_u16(v_rpm_f_pedal_a,v_rpm,(ushort)c_ped_rpm_filt_k_b << 8);
  }
  else {
    v_rpm_f_pedal_a = lib_lerp_u16(v_rpm_f_pedal_a,v_rpm,(ushort)c_ped_rpm_filt_k_a << 8);
  }
  if ((DAT_00fd34 & 0x100) == 0) {
    if (v_trans_mode == '\0') {
      uVar2 = lib_map2d_u16_x16y8(0xa220,v_rpm_f_pedal_b,v_pedal_pos);
      uVar3 = lib_map2d_u16_x16y8(0xa22c,v_rpm_f_pedal_a,v_pedal_pos);
      uVar1 = lib_lerp_u16(uVar3,uVar2,v_standstill_blend);
      v_pedal_demand_sport = uVar1 >> 1;
      uVar2 = lib_map2d_u16_x16y8(0xa1cc,v_rpm_f_pedal_b,v_pedal_pos);
      uVar3 = lib_map2d_u16_x16y8(0xa1d8,v_rpm_f_pedal_a,v_pedal_pos);
      uVar1 = lib_lerp_u16(uVar3,uVar2,v_standstill_blend);
      v_pedal_demand_normal = uVar1 >> 1;
    }
    if (v_trans_mode == '\x02') {
      uVar2 = lib_map2d_u16_x16y8(0xa250,v_rpm_f_pedal_b,v_pedal_pos);
      uVar3 = lib_map2d_u16_x16y8(0xa25c,v_rpm_f_pedal_a,v_pedal_pos);
      uVar1 = lib_lerp_u16(uVar3,uVar2,v_standstill_blend);
      v_pedal_demand_sport = uVar1 >> 1;
      uVar2 = lib_map2d_u16_x16y8(0xa1fc,v_rpm_f_pedal_b,v_pedal_pos);
      uVar3 = lib_map2d_u16_x16y8(0xa208,v_rpm_f_pedal_a,v_pedal_pos);
      uVar1 = lib_lerp_u16(uVar3,uVar2,v_standstill_blend);
      v_pedal_demand_normal = uVar1 >> 1;
    }
    if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
      uVar2 = lib_map2d_u16_x16y8(0xa238,v_rpm_f_pedal_b,v_pedal_pos);
      uVar3 = lib_map2d_u16_x16y8((short)&m_ve_slp_ex53_b1a0,v_rpm_f_pedal_a,v_pedal_pos);
      uVar1 = lib_lerp_u16(uVar3,uVar2,v_standstill_blend);
      v_pedal_demand_sport = uVar1 >> 1;
      uVar2 = lib_map2d_u16_x16y8(0xa1e4,v_rpm_f_pedal_b,v_pedal_pos);
      uVar3 = lib_map2d_u16_x16y8(0xa1f0,v_rpm_f_pedal_a,v_pedal_pos);
      uVar1 = lib_lerp_u16(uVar3,uVar2,v_standstill_blend);
      v_pedal_demand_normal = uVar1 >> 1;
    }
    v_pedal_demand = lib_lerp_u16(v_pedal_demand_normal,v_pedal_demand_sport,v_sport_blend);
    return;
  }
  uVar1 = lib_map2d_u16_x16y8(0xa214,v_rpm_f_pedal_b,v_pedal_pos);
  v_pedal_demand = uVar1 >> 1;
  return;
}


/* ---- disassembly ----
0d0814  jb 0xfda4.0x9,0x0d0854
0d0818  jb 0xfda4.0xb,0x0d0854
0d081c  jb 0xfda4.0xa,0x0d0854
0d0820  jnb 0xfd32.0xe,0x0d0836
0d0824  mov r12,0xe4ca
0d0828  mov r13,0x5ac
0d082c  calls 0x0a42e6
0d0830  mov 0xe4ca,r4
0d0834  jmpr cc_UC,0x0d0846
0d0836  LAB_0d0836: mov r12,0xe4ca
0d083a  mov r13,0x5ae
0d083e  calls 0x0a4eb2
0d0842  mov 0xe4ca,r4
0d0846  LAB_0d0846: mov r12,0xe4ca
0d084a  cmp r12,#0x8000
0d084e  jmpr cc_ULE,0x0d0858
0d0850  bset 0xfd6a.0xf
0d0852  jmpr cc_UC,0x0d085a
0d0854  LAB_0d0854: mov 0xe4ca,0xff1c
0d0858  LAB_0d0858: bclr 0xfd6a.0xf
0d085a  LAB_0d085a: movb RL1,0xcbc6
0d085e  cmpb RL1,0x45e
0d0862  jmpr cc_NC,0x0d0876
0d0864  mov r12,0xe4c4
0d0868  mov r13,0x5a8
0d086c  calls 0x0a4eb2
0d0870  mov 0xe4c4,r4
0d0874  jmpr cc_UC,0x0d0890
0d0876  LAB_0d0876: movb RL1,0xcbc6
0d087a  cmpb RL1,0x45d
0d087e  jmpr cc_ULE,0x0d0890
0d0880  mov r12,0xe4c4
0d0884  mov r13,0x5aa
0d0888  calls 0x0a42e6
0d088c  mov 0xe4c4,r4
0d0890  LAB_0d0890: mov r12,0xe15a
0d0894  mov r13,0xe4c8
0d0898  calls 0x0a4ea8
0d089c  cmp r4,0x672
0d08a0  jmpr cc_ULE,0x0d08ba
0d08a2  mov r12,0xe4c8
0d08a6  mov r13,0xe15a
0d08aa  movbz r14,0x1b8
0d08ae  shl r14,#0x8
0d08b0  calls 0x0a438a
0d08b4  mov 0xe4c8,r4
0d08b8  jmpr cc_UC,0x0d08d0
0d08ba  LAB_0d08ba: mov r12,0xe4c8
0d08be  mov r13,0xe15a
0d08c2  movbz r14,0x1b9
0d08c6  shl r14,#0x8
0d08c8  calls 0x0a438a
0d08cc  mov 0xe4c8,r4
0d08d0  LAB_0d08d0: mov r12,0xe15a
0d08d4  mov r13,0xe4c6
0d08d8  calls 0x0a4ea8
0d08dc  cmp r4,0x672
0d08e0  jmpr cc_ULE,0x0d08fa
0d08e2  mov r12,0xe4c6
0d08e6  mov r13,0xe15a
0d08ea  movbz r14,0x1b8
0d08ee  shl r14,#0x8
0d08f0  calls 0x0a438a
0d08f4  mov 0xe4c6,r4
0d08f8  jmpr cc_UC,0x0d0910
0d08fa  LAB_0d08fa: mov r12,0xe4c6
0d08fe  mov r13,0xe15a
0d0902  movbz r14,0x1b7
0d0906  shl r14,#0x8
0d0908  calls 0x0a438a
0d090c  mov 0xe4c6,r4
0d0910  LAB_0d0910: jnb 0xfd34.0x8,0x0d0918
0d0914  jmpa cc_UC,0x0d0a80
0d0918  LAB_0d0918: movb RL1,0xcbba
0d091c  jmpr cc_NE,0x0d0986
0d091e  mov r12,#0xa220
0d0922  mov r13,0xe4c8
0d0926  movbz r14,0xcb35
0d092a  calls 0x0a3da2
0d092e  mov [-r0],r4
0d0930  mov r12,#0xa22c
0d0934  mov r13,0xe4c6
0d0938  movbz r14,0xcb35
0d093c  calls 0x0a3da2
0d0940  mov r12,r4
0d0942  mov r14,0xe4c4
0d0946  mov r13,[r0+]
0d0948  calls 0x0a438a
0d094c  shr r4,#0x1
0d094e  mov 0xe4c2,r4
0d0952  mov r12,#0xa1cc
0d0956  mov r13,0xe4c8
0d095a  movbz r14,0xcb35
0d095e  calls 0x0a3da2
0d0962  mov [-r0],r4
0d0964  mov r12,#0xa1d8
0d0968  mov r13,0xe4c6
0d096c  movbz r14,0xcb35
0d0970  calls 0x0a3da2
0d0974  mov r12,r4
0d0976  mov r14,0xe4c4
0d097a  mov r13,[r0+]
0d097c  calls 0x0a438a
0d0980  shr r4,#0x1
0d0982  mov 0xe4c0,r4
0d0986  LAB_0d0986: movb RL1,0xcbba
0d098a  cmpb RL1,#0x2
0d098c  jmpr cc_NE,0x0d09f6
0d098e  mov r12,#0xa250
0d0992  mov r13,0xe4c8
0d0996  movbz r14,0xcb35
0d099a  calls 0x0a3da2
0d099e  mov [-r0],r4
0d09a0  mov r12,#0xa25c
0d09a4  mov r13,0xe4c6
0d09a8  movbz r14,0xcb35
0d09ac  calls 0x0a3da2
0d09b0  mov r12,r4
0d09b2  mov r14,0xe4c4
0d09b6  mov r13,[r0+]
0d09b8  calls 0x0a438a
0d09bc  shr r4,#0x1
0d09be  mov 0xe4c2,r4
0d09c2  mov r12,#0xa1fc
0d09c6  mov r13,0xe4c8
0d09ca  movbz r14,0xcb35
0d09ce  calls 0x0a3da2
0d09d2  mov [-r0],r4
0d09d4  mov r12,#0xa208
0d09d8  mov r13,0xe4c6
0d09dc  movbz r14,0xcb35
0d09e0  calls 0x0a3da2
0d09e4  mov r12,r4
0d09e6  mov r14,0xe4c4
0d09ea  mov r13,[r0+]
0d09ec  calls 0x0a438a
0d09f0  shr r4,#0x1
0d09f2  mov 0xe4c0,r4
0d09f6  LAB_0d09f6: movb RL1,0xcbba
0d09fa  cmpb RL1,#0x1
0d09fc  jmpr cc_EQ,0x0d0a02
0d09fe  cmpb RL1,#0x3
0d0a00  jmpr cc_NE,0x0d0a6a
0d0a02  LAB_0d0a02: mov r12,#0xa238
0d0a06  mov r13,0xe4c8
0d0a0a  movbz r14,0xcb35
0d0a0e  calls 0x0a3da2
0d0a12  mov [-r0],r4
0d0a14  mov r12,#0xa244
0d0a18  mov r13,0xe4c6
0d0a1c  movbz r14,0xcb35
0d0a20  calls 0x0a3da2
0d0a24  mov r12,r4
0d0a26  mov r14,0xe4c4
0d0a2a  mov r13,[r0+]
0d0a2c  calls 0x0a438a
0d0a30  shr r4,#0x1
0d0a32  mov 0xe4c2,r4
0d0a36  mov r12,#0xa1e4
0d0a3a  mov r13,0xe4c8
0d0a3e  movbz r14,0xcb35
0d0a42  calls 0x0a3da2
0d0a46  mov [-r0],r4
0d0a48  mov r12,#0xa1f0
0d0a4c  mov r13,0xe4c6
0d0a50  movbz r14,0xcb35
0d0a54  calls 0x0a3da2
0d0a58  mov r12,r4
0d0a5a  mov r14,0xe4c4
0d0a5e  mov r13,[r0+]
0d0a60  calls 0x0a438a
0d0a64  shr r4,#0x1
0d0a66  mov 0xe4c0,r4
0d0a6a  LAB_0d0a6a: mov r12,0xe4c0
0d0a6e  mov r13,0xe4c2
0d0a72  mov r14,0xe4ca
0d0a76  calls 0x0a438a
0d0a7a  mov 0xe4be,r4
0d0a7e  rets
0d0a80  LAB_0d0a80: mov r12,#0xa214
0d0a84  mov r13,0xe4c8
0d0a88  movbz r14,0xcb35
0d0a8c  calls 0x0a3da2
0d0a90  shr r4,#0x1
0d0a92  mov 0xe4be,r4
0d0a96  rets
*/
