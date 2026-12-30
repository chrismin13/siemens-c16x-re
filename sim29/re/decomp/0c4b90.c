// lam_adapt_enable_check @ 0c4b90  (156 bytes)

/* 20 ms (0c4a30) evaluates fault inhibit 0xFD4A.4 and IAT/load/ECT/pulsation window (0xF1C06..8,
   0xF1BEC) -> sets LTFT enable 0xFDAE.1 */

void lam_adapt_enable_check(void)

{
  ushort uVar1;
  byte bVar2;
  
  uVar1 = v_sys_cfg_flags;
  if (((((((uVar1 & 0x2000) == 0) && (uVar1 = DAT_00fd72, (uVar1 & 0x100) == 0)) &&
        (uVar1 = DAT_00fd78, (uVar1 & 2) == 0)) &&
       ((uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) == 0 &&
        (uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) == 0)))) &&
      ((uVar1 = v_sys_cfg_flags, (uVar1 & 0x80) == 0 &&
       (uVar1 = v_cam_flags_a, (uVar1 & 0x4000) == 0)))) &&
     ((uVar1 = v_lam_flags_a, (uVar1 & 8) != 0 ||
      (((uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x200) == 0 &&
        (uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x800) == 0)) &&
       ((uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x1000) == 0 &&
        (uVar1 = v_mon_flags_fd5c, (uVar1 & 0x8000) == 0)))))))) {
    uVar1 = v_lam_flags_a;
    v_lam_flags_a = uVar1 & 0xffef;
  }
  else {
    uVar1 = v_lam_flags_a;
    v_lam_flags_a = uVar1 | 0x10;
  }
  bVar2 = v_iat;
  if (((((bVar2 < DAT_0f1c08) && (uVar1 = v_air_charge, uVar1 < DAT_0f1bec)) &&
       (bVar2 = v_ect, DAT_0f1c07 < bVar2)) &&
      ((bVar2 < DAT_0f1c06 && (uVar1 = v_lam_flags_a, (uVar1 & 0x10) == 0)))) &&
     (((uVar1 = v_air_flags, (uVar1 & 0x4000) == 0 &&
       ((uVar1 = v_mon_reaction_flags, (uVar1 & 0x10) == 0 &&
        (uVar1 = v_lam_flags_a, (uVar1 & 8) == 0)))) && (uVar1 = DAT_00fd76, (uVar1 & 0x4000) == 0))
     )) {
    uVar1 = v_lam_cl_flags;
    v_lam_cl_flags = uVar1 | 2;
  }
  else {
    uVar1 = v_lam_cl_flags;
    v_lam_cl_flags = uVar1 & 0xfffd;
  }
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x400) != 0) {
    DAT_00e246 = DAT_0f1bd9;
    DAT_00e247 = DAT_0f1afd;
    return;
  }
  DAT_00e246 = DAT_0f1bd8;
  DAT_00e247 = DAT_0f1afc;
  return;
}


/* ---- disassembly ----
0c4b90  jb 0xfdf4.0xd,0x0c4bc0
0c4b94  jb 0xfd72.0x8,0x0c4bc0
0c4b98  jb 0xfd78.0x1,0x0c4bc0
0c4b9c  jb 0xfd52.0x4,0x0c4bc0
0c4ba0  jb 0xfd50.0x8,0x0c4bc0
0c4ba4  jb 0xfdf4.0x7,0x0c4bc0
0c4ba8  jb 0xfd40.0xe,0x0c4bc0
0c4bac  jb 0xfd4a.0x3,0x0c4bc4
0c4bb0  jb 0xfdf6.0x9,0x0c4bc0
0c4bb4  jb 0xfd5e.0xb,0x0c4bc0
0c4bb8  jb 0xfd5e.0xc,0x0c4bc0
0c4bbc  jnb 0xfd5c.0xf,0x0c4bc4
0c4bc0  LAB_0c4bc0: bset 0xfd4a.0x4
0c4bc2  jmpr cc_UC,0x0c4bc6
0c4bc4  LAB_0c4bc4: bclr 0xfd4a.0x4
0c4bc6  LAB_0c4bc6: movb RL4,0xe311
0c4bca  cmpb RL4,0x1c08
0c4bce  jmpr cc_NC,0x0c4c02
0c4bd0  mov r4,0xd046
0c4bd4  cmp r4,0x1bec
0c4bd8  jmpr cc_NC,0x0c4c02
0c4bda  movb RL4,0xe30e
0c4bde  cmpb RL4,0x1c07
0c4be2  jmpr cc_ULE,0x0c4c02
0c4be4  cmpb RL4,0x1c06
0c4be8  jmpr cc_NC,0x0c4c02
0c4bea  jb 0xfd4a.0x4,0x0c4c02
0c4bee  jb 0xfd4e.0xe,0x0c4c02
0c4bf2  jb 0xfd34.0x4,0x0c4c02
0c4bf6  jb 0xfd4a.0x3,0x0c4c02
0c4bfa  jb 0xfd76.0xe,0x0c4c02
0c4bfe  bset 0xfdae.0x1
0c4c00  jmpr cc_UC,0x0c4c04
0c4c02  LAB_0c4c02: bclr 0xfdae.0x1
0c4c04  LAB_0c4c04: jnb 0xfd30.0xa,0x0c4c1a
0c4c08  movb RL4,0x1bd9
0c4c0c  movb 0xe246,RL4
0c4c10  movb RL5,0x1afd
0c4c14  movb 0xe247,RL5
0c4c18  rets
0c4c1a  LAB_0c4c1a: movb RL4,0x1bd8
0c4c1e  movb 0xe246,RL4
0c4c22  movb RL5,0x1afc
0c4c26  movb 0xe247,RL5
0c4c2a  rets
*/
