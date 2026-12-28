// cool_thst_mode_bounds @ 0a9b12  (524 bytes)

/* CORRECTS cool_thst_diag_cond in 04_0a5.tsv: called by 0d544c slot 7 when FD76.0; computes
   thermostat map-control mode enables FD20.2/.3/.4/.5/.6 (ECT, ECT2, oil 0xCB19, IAT, baro, thst
   err 0xC7F9, A/C pressure) AND target bounds 0xC1AE (min) / 0xC1AF (max) read by 0b559c from
   0x90918/90920/90928/90930(rpm32, gear) */

void cool_thst_mode_bounds(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  undefined1 extraout_RH4;
  
  if ((v_mon_faults_a & 8) == 0) {
    bVar1 = lib_sub_sat_u8(c_thst_ect_min,c_thst_temp_hys);
    if (((v_ect < bVar1) ||
        (bVar1 = lib_sub_sat_u8(c_thst_oil_min,c_thst_oil_hys), v_oil_temp < bVar1)) ||
       (cVar2 = lib_add_u8_s8_sat_s8(c_thst_err_hys,(short)c_thst_err_min_ok), cVar2 < v_thst_err))
    {
      v_mon_faults_a = v_mon_faults_a | 8;
    }
  }
  else if (((c_thst_ect_min < v_ect) && (c_thst_oil_min < v_oil_temp)) &&
          (v_thst_err < c_thst_err_min_ok)) {
    v_mon_faults_a = v_mon_faults_a & 0xfff7;
  }
  if ((v_mon_faults_a & 0x20) == 0) {
    if (((c_thst_ect_max < v_ect) || (c_thst_ect2_max < v_ect2)) ||
       (((c_thst_oil_max < v_oil_temp ||
         ((((c_thst_iat_max < v_iat || (v_air_p_amb < c_thst_baro_min)) ||
           (cVar2 = lib_sub_s8_u8_sat_s8((short)c_thst_err_max_ok,c_thst_err_hys),
           v_thst_err < cVar2)) || ((v_ac_state == '\x01' && (c_thst_ac_p_max < v_ac_pressure))))))
        || ((DAT_00fdaa & 0x80) != 0)))) {
      v_mon_faults_a = v_mon_faults_a | 0x20;
    }
  }
  else {
    bVar1 = lib_sub_sat_u8(c_thst_ect_max,c_thst_temp_hys);
    if (((v_ect < bVar1) &&
        (bVar1 = lib_sub_sat_u8(c_thst_ect2_max,c_thst_temp_hys), v_ect2 < bVar1)) &&
       (((bVar1 = lib_sub_sat_u8(c_thst_oil_max,c_thst_oil_hys), v_oil_temp < bVar1 &&
         (((bVar1 = lib_sub_sat_u8(c_thst_iat_max,c_thst_iat_hys), v_iat < bVar1 &&
           (uVar4 = lib_add_sat_u16(c_thst_baro_min,c_thst_baro_hys), uVar4 < v_air_p_amb)) &&
          (c_thst_err_max_ok < v_thst_err)))) &&
        (((v_ac_state != '\x01' ||
          (bVar1 = lib_sub_sat_u8(c_thst_ac_p_max,c_thst_ac_p_hys), v_ac_pressure < bVar1)) &&
         ((DAT_00fdaa & 0x80) == 0)))))) {
      v_mon_faults_a = v_mon_faults_a & 0xffdf;
    }
  }
  if (((v_mon_faults_a & 8) == 0) && ((v_mon_faults_a & 0x20) == 0)) {
    v_mon_faults_a = v_mon_faults_a | 0x10;
  }
  else {
    v_mon_faults_a = v_mon_faults_a & 0xffef;
  }
  if (((v_flt_present_bits & 0x80) == 0) && ((DAT_00fdaa & 0x100) == 0)) {
    v_mon_faults_a = v_mon_faults_a & 0xfffb;
  }
  else {
    v_mon_faults_a = v_mon_faults_a | 4;
  }
  if (((v_obd_mon_inhibit & 0x1000) == 0) && ((v_obd_mon_inhibit & 0x2000) == 0)) {
    v_mon_faults_a = v_mon_faults_a & 0xffbf;
  }
  else {
    v_mon_faults_a = v_mon_faults_a | 0x40;
  }
  if ((v_thst_amb <= v_amb_temp) ||
     (bVar1 = lib_sub_sat_u8(v_thst_amb,c_thst_min_amb_hys), v_amb_temp < bVar1)) {
    v_thst_amb = v_amb_temp;
  }
  v_thst_target_min = lib_step1d_u8_x8(0x8920,v_thst_amb);
  lib_lerp_u16((ushort)v_thst_ca60_f << 8,(ushort)v_knk_retard_avg << 8,
               (ushort)c_thst_knk_filt_k << 8);
  v_thst_ca60_f = extraout_RH4;
  bVar1 = lib_step1d_u8_x8(0x8918,v_thst_amb);
  bVar3 = lib_map1d_u8_x8(0x8928,v_thst_ca60_f);
  if (bVar3 <= bVar1) {
    bVar1 = bVar3;
  }
  v_thst_target_max = lib_step2d_u8_x8y8(0x8930,v_rpm32,v_gear);
  if (bVar1 <= v_thst_target_max) {
    v_thst_target_max = bVar1;
  }
  return;
}


/* ---- disassembly ----
0a9b12  mov [-r0],r7
0a9b14  mov [-r0],r6
0a9b16  jnb 0xfd20.0x3,0x0a9b3c
0a9b1a  movb RL1,0xcb55
0a9b1e  cmpb RL1,0x37c
0a9b22  jmpr cc_ULE,0x0a9b74
0a9b24  movb RL2,0xcb19
0a9b28  cmpb RL2,0x3cc
0a9b2c  jmpr cc_ULE,0x0a9b74
0a9b2e  movb RL3,0xc7f9
0a9b32  cmpb RL3,0x9f2
0a9b36  jmpr cc_SGE,0x0a9b74
0a9b38  bclr 0xfd20.0x3
0a9b3a  jmpr cc_UC,0x0a9b74
0a9b3c  LAB_0a9b3c: movbz r12,0x37c
0a9b40  movbz r13,0x36d
0a9b44  calls 0x0a4e94
0a9b48  cmpb RL4,0xcb55
0a9b4c  jmpr cc_UGT,0x0a9b72
0a9b4e  movbz r12,0x3cc
0a9b52  movbz r13,0x3c1
0a9b56  calls 0x0a4e94
0a9b5a  cmpb RL4,0xcb19
0a9b5e  jmpr cc_UGT,0x0a9b72
0a9b60  movbz r12,0x36a
0a9b64  movbs r13,0x9f2
0a9b68  calls 0x0a4256
0a9b6c  cmpb RL4,0xc7f9
0a9b70  jmpr cc_SGE,0x0a9b74
0a9b72  LAB_0a9b72: bset 0xfd20.0x3
0a9b74  LAB_0a9b74: jb 0xfd20.0x5,0x0a9bd8
0a9b78  movb RL6,0xcb55
0a9b7c  cmpb RL6,0x370
0a9b80  jmpr cc_UGT,0x0a9bd2
0a9b82  movb RL7,0xcb5c
0a9b86  cmpb RL7,0x359
0a9b8a  jmpr cc_UGT,0x0a9bd2
0a9b8c  movb RL1,0xcb19
0a9b90  cmpb RL1,0x3c5
0a9b94  jmpr cc_UGT,0x0a9bd2
0a9b96  movb RL2,0xcb4f
0a9b9a  cmpb RL2,0x3b0
0a9b9e  jmpr cc_UGT,0x0a9bd2
0a9ba0  mov r12,0xd706
0a9ba4  cmp r12,0x510
0a9ba8  jmpr cc_C,0x0a9bd2
0a9baa  movbs r12,0x9f3
0a9bae  movbz r13,0x36a
0a9bb2  calls 0x0a4dec
0a9bb6  cmpb RL4,0xc7f9
0a9bba  jmpr cc_SGT,0x0a9bd2
0a9bbc  movb RL6,0xc741
0a9bc0  cmpb RL6,#0x1
0a9bc2  jmpr cc_NE,0x0a9bce
0a9bc4  movb RL7,0xc74d
0a9bc8  cmpb RL7,0xd6
0a9bcc  jmpr cc_UGT,0x0a9bd2
0a9bce  LAB_0a9bce: jnb 0xfdaa.0x7,0x0a9c5e
0a9bd2  LAB_0a9bd2: bset 0xfd20.0x5
0a9bd4  jmpa cc_UC,0x0a9c5e
0a9bd8  LAB_0a9bd8: movbz r12,0x370
0a9bdc  movbz r13,0x36d
0a9be0  calls 0x0a4e94
0a9be4  cmpb RL4,0xcb55
0a9be8  jmpa cc_ULE,0x0a9c5e
0a9bec  movbz r12,0x359
0a9bf0  movbz r13,0x36d
0a9bf4  calls 0x0a4e94
0a9bf8  cmpb RL4,0xcb5c
0a9bfc  jmpr cc_ULE,0x0a9c5e
0a9bfe  movbz r12,0x3c5
0a9c02  movbz r13,0x3c1
0a9c06  calls 0x0a4e94
0a9c0a  cmpb RL4,0xcb19
0a9c0e  jmpr cc_ULE,0x0a9c5e
0a9c10  movbz r12,0x3b0
0a9c14  movbz r13,0x3ae
0a9c18  calls 0x0a4e94
0a9c1c  cmpb RL4,0xcb4f
0a9c20  jmpr cc_ULE,0x0a9c5e
0a9c22  mov r12,0x510
0a9c26  mov r13,0x504
0a9c2a  calls 0x0a42e6
0a9c2e  cmp r4,0xd706
0a9c32  jmpr cc_NC,0x0a9c5e
0a9c34  movb RL6,0xc7f9
0a9c38  cmpb RL6,0x9f3
0a9c3c  jmpr cc_SLE,0x0a9c5e
0a9c3e  movb RL7,0xc741
0a9c42  cmpb RL7,#0x1
0a9c44  jmpr cc_NE,0x0a9c58
0a9c46  movbz r12,0xd6
0a9c4a  movbz r13,0xd4
0a9c4e  calls 0x0a4e94
0a9c52  cmpb RL4,0xc74d
0a9c56  jmpr cc_ULE,0x0a9c5e
0a9c58  LAB_0a9c58: jb 0xfdaa.0x7,0x0a9c5e
0a9c5c  bclr 0xfd20.0x5
0a9c5e  LAB_0a9c5e: jb 0xfd20.0x3,0x0a9c6a
0a9c62  jb 0xfd20.0x5,0x0a9c6a
0a9c66  bset 0xfd20.0x4
0a9c68  jmpr cc_UC,0x0a9c6c
0a9c6a  LAB_0a9c6a: bclr 0xfd20.0x4
0a9c6c  LAB_0a9c6c: jb 0xfd9e.0x7,0x0a9c78
0a9c70  jb 0xfdaa.0x8,0x0a9c78
0a9c74  bclr 0xfd20.0x2
0a9c76  jmpr cc_UC,0x0a9c7a
0a9c78  LAB_0a9c78: bset 0xfd20.0x2
0a9c7a  LAB_0a9c7a: jb 0xfd44.0xc,0x0a9c82
0a9c7e  jnb 0xfd44.0xd,0x0a9c86
0a9c82  LAB_0a9c82: bset 0xfd20.0x6
0a9c84  jmpr cc_UC,0x0a9c88
0a9c86  LAB_0a9c86: bclr 0xfd20.0x6
0a9c88  LAB_0a9c88: movb RL6,0xcb44
0a9c8c  cmpb RL6,0xc1b0
0a9c90  jmpr cc_NC,0x0a9ca4
0a9c92  movbz r12,0xc1b0
0a9c96  movbz r13,0x34c
0a9c9a  calls 0x0a4e94
0a9c9e  cmpb RL4,0xcb44
0a9ca2  jmpr cc_ULE,0x0a9cac
0a9ca4  LAB_0a9ca4: movb RL6,0xcb44
0a9ca8  movb 0xc1b0,RL6
0a9cac  LAB_0a9cac: mov r12,#0x8920
0a9cb0  movbz r13,0xc1b0
0a9cb4  calls 0x0a3fdc
0a9cb8  movb 0xc1ae,RL4
0a9cbc  movbz r12,0xc1b1
0a9cc0  shl r12,#0x8
0a9cc2  movbz r13,0xca60
0a9cc6  shl r13,#0x8
0a9cc8  movbz r14,0x197
0a9ccc  shl r14,#0x8
0a9cce  calls 0x0a438a
0a9cd2  shr r4,#0x8
0a9cd4  movb 0xc1b1,RL4
0a9cd8  mov r12,#0x8918
0a9cdc  movbz r13,0xc1b0
0a9ce0  calls 0x0a3fdc
0a9ce4  movb RL6,RL4
0a9ce6  mov r12,#0x8928
0a9cea  movbz r13,0xc1b1
0a9cee  calls 0x0a349a
0a9cf2  movb RL7,RL4
0a9cf4  cmpb RL6,RL7
0a9cf6  jmpr cc_NC,0x0a9cfa
0a9cf8  movb RL7,RL6
0a9cfa  LAB_0a9cfa: mov r12,#0x8930
0a9cfe  movbz r13,0xcada
0a9d02  movbz r14,0xcbc5
0a9d06  calls 0x0a4084
0a9d0a  movb RL6,RL4
0a9d0c  cmpb RL6,RL7
0a9d0e  jmpr cc_NC,0x0a9d12
0a9d10  jmpr cc_UC,0x0a9d14
0a9d12  LAB_0a9d12: movb RL6,RL7
0a9d14  LAB_0a9d14: movb 0xc1af,RL6
0a9d18  mov r6,[r0+]
0a9d1a  mov r7,[r0+]
0a9d1c  rets
*/
