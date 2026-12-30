// cat_diag_window_check @ 0cdc18  (194 bytes)

/* Called by lam_task_1f_ctrl_adapt (0c4a30): checks catalyst monitor operating window (VSS
   0xF21EB..E2, steady 0xFDB4.8, baro 0xF1804, load 0x93656..5E, cat temp 0xF1FD0..CF, ECT 0xF1F4D)
   -> 0xFDB4.7 */

void cat_diag_window_check(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x100) != 0) {
    return;
  }
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x200) == 0) {
    bVar2 = v_vss_kmh;
    if ((((DAT_0f21eb <= bVar2) && (bVar2 <= DAT_0f21e2)) &&
        (uVar1 = v_lam_purge_flags, (uVar1 & 0x100) != 0)) &&
       (((uVar1 = v_lam_cl_flags, (uVar1 & 1) != 0 &&
         (uVar1 = v_lam_purge_flags, (uVar1 & 0x2000) == 0)) &&
        ((uVar1 = DAT_00fd70, (uVar1 & 0x100) == 0 && (uVar1 = v_air_baro_filt, DAT_0f1804 <= uVar1)
         ))))) {
      uVar3 = v_rpm_u8;
      uVar6 = lib_map1d_u16_x8(0x7656,uVar3);
      uVar1 = v_air_charge;
      if (uVar6 < uVar1) {
        uVar3 = v_rpm_u8;
        uVar7 = lib_map1d_u16_x8(0x765e,uVar3);
        uVar1 = v_air_charge;
        uVar6 = v_air_charge;
        if ((((uVar7 != uVar6 && uVar1 <= uVar7) &&
             ((uVar1 = v_fan_evap_flags_fd28, (uVar1 & 0x2000) == 0 || (DAT_0f2245 == '\0')))) &&
            ((uVar1 = v_fan_evap_flags_fd28, (uVar1 & 0x8000) == 0 || (DAT_0f2245 == '\0')))) &&
           (uVar1 = v_evap_vapor_conc, uVar1 <= DAT_0f1892)) {
          bVar2 = DAT_00d262._1_1_;
          if (((DAT_0f1fd0 < bVar2) && (bVar2 < DAT_0f1fcf)) && (bVar2 = v_ect, DAT_0f1f4d < bVar2))
          {
            uVar1 = v_lam_purge_flags;
            v_lam_purge_flags = uVar1 | 0x80;
            return;
          }
          bVar4 = lib_sub_sat_u8(DAT_0f1fd0,DAT_0f1fce);
          bVar2 = DAT_00d262._1_1_;
          bVar5 = DAT_00d262._1_1_;
          if (bVar4 == bVar5 || bVar4 < bVar2) {
            bVar5 = lib_add_sat_u8(DAT_0f1fcf,DAT_0f1fce);
            bVar2 = DAT_00d262._1_1_;
            if (bVar2 <= bVar5) {
              return;
            }
          }
          uVar1 = v_lam_purge_flags;
          v_lam_purge_flags = uVar1 & 0xff7f;
          return;
        }
      }
    }
    uVar1 = v_lam_purge_flags;
    v_lam_purge_flags = uVar1 & 0xff7f;
    return;
  }
  return;
}


/* ---- disassembly ----
0cdc18  jb 0xfd30.0x8,0x0cdcd8
0cdc1c  jb 0xfd30.0x9,0x0cdcd8
0cdc20  movb RL4,0xe39e
0cdc24  cmpb RL4,0x21eb
0cdc28  jmpr cc_C,0x0cdcd2
0cdc2a  cmpb RL4,0x21e2
0cdc2e  jmpr cc_UGT,0x0cdcd2
0cdc30  jnb 0xfdb4.0x8,0x0cdcd2
0cdc34  jnb 0xfdae.0x0,0x0cdcd2
0cdc38  jb 0xfdb4.0xd,0x0cdcd2
0cdc3c  jb 0xfd70.0x8,0x0cdcd2
0cdc40  mov r4,0xc8ea
0cdc44  cmp r4,0x1804
0cdc48  jmpr cc_C,0x0cdcd2
0cdc4a  mov r12,#0x7656
0cdc4e  movbz r13,0xe2c0
0cdc52  calls 0x09808a
0cdc56  cmp r4,0xd046
0cdc5a  jmpr cc_NC,0x0cdcd2
0cdc5c  mov r12,#0x765e
0cdc60  movbz r13,0xe2c0
0cdc64  calls 0x09808a
0cdc68  cmp r4,0xd046
0cdc6c  jmpr cc_ULE,0x0cdcd2
0cdc6e  jnb 0xfd28.0xd,0x0cdc7a
0cdc72  movb RL4,0x2245
0cdc76  cmpb RL4,#0x0
0cdc78  jmpr cc_NE,0x0cdcd2
0cdc7a  LAB_0cdc7a: jnb 0xfd28.0xf,0x0cdc86
0cdc7e  movb RL4,0x2245
0cdc82  cmpb RL4,#0x0
0cdc84  jmpr cc_NE,0x0cdcd2
0cdc86  LAB_0cdc86: mov r4,0xc9f0
0cdc8a  cmp r4,0x1892
0cdc8e  jmpr cc_UGT,0x0cdcd2
0cdc90  movb RL4,0xd263
0cdc94  cmpb RL4,0x1fd0
0cdc98  jmpr cc_ULE,0x0cdcaa
0cdc9a  cmpb RL4,0x1fcf
0cdc9e  jmpr cc_NC,0x0cdcaa
0cdca0  movb RL5,0xe30e
0cdca4  cmpb RL5,0x1f4d
0cdca8  jmpr cc_UGT,0x0cdcd6
0cdcaa  LAB_0cdcaa: movbz r12,0x1fd0
0cdcae  movbz r13,0x1fce
0cdcb2  calls 0x099064
0cdcb6  cmpb RL4,0xd263
0cdcba  jmpr cc_UGT,0x0cdcce
0cdcbc  movbz r12,0x1fcf
0cdcc0  movbz r13,0x1fce
0cdcc4  calls 0x09853e
0cdcc8  cmpb RL4,0xd263
0cdccc  jmpr cc_NC,0x0cdcd8
0cdcce  LAB_0cdcce: bclr 0xfdb4.0x7
0cdcd0  rets
0cdcd2  LAB_0cdcd2: bclr 0xfdb4.0x7
0cdcd4  rets
0cdcd6  LAB_0cdcd6: bset 0xfdb4.0x7
0cdcd8  LAB_0cdcd8: rets
*/
