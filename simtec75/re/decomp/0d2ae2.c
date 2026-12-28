// cat_heat_torque_reserve @ 0d2ae2  (322 bytes)

/* cold-start spark-retard cat heating (0xFDC4.0): 0xE61C/0xE61E = map 0x92510/28 x 0x9251C/34 x
   odometer 0x92540 */

void cat_heat_torque_reserve(void)

{
  undefined1 uVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  if ((v_start_gear_flags & 1) == 0) {
    if ((0 < v_cat_heat_reserve) &&
       (v_cat_heat_reserve = lib_sub_sat_s16(v_cat_heat_reserve,c_cat_heat_retard_ramp_dn),
       v_cat_heat_reserve < 1)) {
      v_cat_heat_reserve = 0;
    }
    if ((0 < v_cat_heat_retard) &&
       (v_cat_heat_retard = lib_sub_sat_s16(v_cat_heat_retard,c_cat_heat_retard_ramp_dn),
       v_cat_heat_retard < 1)) {
      v_cat_heat_retard = 0;
    }
  }
  else {
    if (v_ac_state == '\x01') {
      uVar1 = lib_map2d_u8_x16y8(0xa534,v_run_time_100ms,v_ect_start);
    }
    else {
      uVar1 = lib_map2d_u8_x16y8(0xa51c,v_run_time_100ms,v_ect_start);
    }
    if ((v_eng_flags & 4) == 0) {
      sVar2 = lib_map2d_u16_x8y16(0xa510,v_rpm32,v_tq_ind_req);
      uVar3 = lib_mul_s16_u8_shr8(sVar2 + -0x8000,uVar1);
    }
    else {
      sVar2 = lib_map2d_u16_x8y16(0xa528,v_rpm32,v_tq_ind_req);
      uVar3 = lib_mul_s16_u8_shr8(sVar2 + -0x8000,uVar1);
    }
    uVar4 = lib_u32_to_u16_sat(v_odometer_lo >> 8 | v_odometer_hi << 8,v_odometer_hi >> 8);
    uVar1 = lib_map1d_u8_x16(0xa540,uVar4);
    v_cat_heat_reserve = lib_mul_s16_u8_shr8(uVar3,uVar1);
    v_cat_heat_target = v_cat_heat_reserve;
    if (DAT_00d002 <= v_cat_heat_reserve) {
      v_cat_heat_target = DAT_00d002;
    }
    if (v_cat_heat_retard < v_cat_heat_target) {
      sVar2 = lib_add_sat_s16(v_cat_heat_retard,c_cat_heat_retard_ramp_up);
      v_cat_heat_retard = v_cat_heat_target;
      if (sVar2 <= v_cat_heat_target) {
        v_cat_heat_retard = sVar2;
      }
    }
    else {
      v_cat_heat_retard = v_cat_heat_target;
      if (v_cat_heat_target < 1) {
        v_cat_heat_retard = 0;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0d2ae2  mov [-r0],r8
0d2ae4  mov [-r0],r6
0d2ae6  jb 0xfdc4.0x0,0x0d2aee
0d2aea  jmpa cc_UC,0x0d2bde
0d2aee  LAB_0d2aee: movb RL1,0xc741
0d2af2  cmpb RL1,#0x1
0d2af4  jmpr cc_NE,0x0d2b0a
0d2af6  mov r12,#0xa534
0d2afa  mov r13,0xe742
0d2afe  movbz r14,0xcb57
0d2b02  calls 0x0a390e
0d2b06  movb RL6,RL4
0d2b08  jmpr cc_UC,0x0d2b1c
0d2b0a  LAB_0d2b0a: mov r12,#0xa51c
0d2b0e  mov r13,0xe742
0d2b12  movbz r14,0xcb57
0d2b16  calls 0x0a390e
0d2b1a  movb RL6,RL4
0d2b1c  LAB_0d2b1c: jnb 0xfdbe.0x2,0x0d2b40
0d2b20  mov r12,#0xa528
0d2b24  movbz r13,0xcada
0d2b28  mov r14,0xe588
0d2b2c  calls 0x0a3c84
0d2b30  mov r12,r4
0d2b32  add r12,#0x8000
0d2b36  movbz r13,RL6
0d2b38  calls 0x0a4970
0d2b3c  mov r8,r4
0d2b3e  jmpr cc_UC,0x0d2b5e
0d2b40  LAB_0d2b40: mov r12,#0xa510
0d2b44  movbz r13,0xcada
0d2b48  mov r14,0xe588
0d2b4c  calls 0x0a3c84
0d2b50  mov r12,r4
0d2b52  add r12,#0x8000
0d2b56  movbz r13,RL6
0d2b58  calls 0x0a4970
0d2b5c  mov r8,r4
0d2b5e  LAB_0d2b5e: mov r12,0xe6a6
0d2b62  mov r13,0xe6a8
0d2b66  mov r6,r13
0d2b68  shr r12,#0x8
0d2b6a  shr r13,#0x8
0d2b6c  shl r6,#0x8
0d2b6e  or r12,r6
0d2b70  calls 0x0a4cae
0d2b74  mov r13,r4
0d2b76  mov r12,#0xa540
0d2b7a  calls 0x0a3524
0d2b7e  movbz r13,RL4
0d2b80  mov r12,r8
0d2b82  calls 0x0a4970
0d2b86  mov 0xe61c,r4
0d2b8a  cmp r4,0xd002
0d2b8e  jmpr cc_SGE,0x0d2b96
0d2b90  mov r8,0xe61c
0d2b94  jmpr cc_UC,0x0d2b9a
0d2b96  LAB_0d2b96: mov r8,0xd002
0d2b9a  LAB_0d2b9a: mov 0xe620,r8
0d2b9e  mov r6,0xe61e
0d2ba2  cmp r6,0xe620
0d2ba6  jmpr cc_SGE,0x0d2bc8
0d2ba8  mov r12,r6
0d2baa  mov r13,0x804
0d2bae  calls 0x0a4270
0d2bb2  mov r8,r4
0d2bb4  cmp r8,0xe620
0d2bb8  jmpr cc_SLE,0x0d2bc0
0d2bba  mov r6,0xe620
0d2bbe  jmpr cc_UC,0x0d2bc2
0d2bc0  LAB_0d2bc0: mov r6,r8
0d2bc2  LAB_0d2bc2: mov 0xe61e,r6
0d2bc6  jmpr cc_UC,0x0d2c1e
0d2bc8  LAB_0d2bc8: mov r8,0xe620
0d2bcc  cmp r8,#0x0
0d2bce  jmpr cc_SLE,0x0d2bd6
0d2bd0  mov r8,0xe620
0d2bd4  jmpr cc_UC,0x0d2bd8
0d2bd6  LAB_0d2bd6: mov r8,#0x0
0d2bd8  LAB_0d2bd8: mov 0xe61e,r8
0d2bdc  jmpr cc_UC,0x0d2c1e
0d2bde  LAB_0d2bde: mov r8,0xe61c
0d2be2  cmp r8,#0x0
0d2be4  jmpr cc_SLE,0x0d2bfe
0d2be6  mov r12,r8
0d2be8  mov r13,0x806
0d2bec  calls 0x0a4e2a
0d2bf0  mov r8,r4
0d2bf2  cmp r8,#0x0
0d2bf4  jmpr cc_SLE,0x0d2bf8
0d2bf6  jmpr cc_UC,0x0d2bfa
0d2bf8  LAB_0d2bf8: mov r8,#0x0
0d2bfa  LAB_0d2bfa: mov 0xe61c,r8
0d2bfe  LAB_0d2bfe: mov r8,0xe61e
0d2c02  cmp r8,#0x0
0d2c04  jmpr cc_SLE,0x0d2c1e
0d2c06  mov r12,r8
0d2c08  mov r13,0x806
0d2c0c  calls 0x0a4e2a
0d2c10  mov r8,r4
0d2c12  cmp r8,#0x0
0d2c14  jmpr cc_SLE,0x0d2c18
0d2c16  jmpr cc_UC,0x0d2c1a
0d2c18  LAB_0d2c18: mov r8,#0x0
0d2c1a  LAB_0d2c1a: mov 0xe61e,r8
0d2c1e  LAB_0d2c1e: mov r6,[r0+]
0d2c20  mov r8,[r0+]
0d2c22  rets
*/
