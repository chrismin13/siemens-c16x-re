// cat_diag_fault_inhibit @ 0cdb90  (136 bytes)

/* Called by lam_task_1f_ctrl_adapt (0c4a30): evaluates fault inhibit bit 0xFDB4.5 for OBD catalyst
   monitor (bypass 0xF226F) and copies 0xFDB4.0 -> 0xFDB4.6 */

void cat_diag_fault_inhibit(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = v_obd_dc_mil_flags;
  if ((uVar1 & 1) != 0) {
    if ((DAT_0f226f == '\0') &&
       (((((uVar1 = DAT_00fd72, (uVar1 & 0x100) != 0 ||
           (uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) != 0)) ||
          (uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) != 0)) ||
         ((((uVar1 = v_vss_tc_flags, (uVar1 & 0x10) != 0 ||
            (uVar1 = DAT_00fd78, (uVar1 & 0x800) != 0)) ||
           ((uVar1 = v_sys_cfg_flags, (uVar1 & 0x2000) != 0 ||
            ((uVar1 = v_can_rx_flags_a, (uVar1 & 0x10) != 0 ||
             (uVar1 = DAT_00fd72, (uVar1 & 0x200) != 0)))))) ||
          (uVar1 = v_thr_misf_flags, (uVar1 & 0x8000) != 0)))) ||
        ((uVar1 = v_misf_flags_b, (uVar1 & 8) != 0 || (uVar1 = v_misf_flags_b, (uVar1 & 0x20) != 0))
        )))) {
      uVar1 = v_lam_purge_flags;
      v_lam_purge_flags = uVar1 | 0x20;
    }
    else {
      uVar1 = v_lam_flags_a;
      if ((uVar1 & 8) == 0) {
        uVar1 = v_ign_coil_fault_flags;
        if (((((((uVar1 & 0x200) == 0) && (uVar1 = v_vid_o2_flags, (uVar1 & 0x4000) == 0)) &&
              (uVar1 = DAT_00fdf8, (uVar1 & 0x40) == 0)) &&
             (((uVar1 = DAT_00fdf8, (uVar1 & 0x80) == 0 &&
               (uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x800) == 0)) &&
              ((uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x1000) == 0 &&
               ((uVar1 = DAT_00fdf8, (uVar1 & 8) == 0 && (uVar1 = DAT_00fdf8, (uVar1 & 4) == 0))))))
             )) && ((uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x80) == 0 &&
                    (((uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x40) == 0 &&
                      (uVar1 = v_mon_flags_fd5c, (uVar1 & 0x200) == 0)) &&
                     (uVar1 = v_lam_flags_a, (uVar1 & 0x2000) != 0)))))) || (DAT_0f226f != '\0')) {
          uVar1 = v_lam_purge_flags;
          v_lam_purge_flags = uVar1 & 0xffdf;
        }
        else {
          uVar1 = v_lam_purge_flags;
          v_lam_purge_flags = uVar1 | 0x20;
        }
      }
    }
    uVar2 = v_lam_purge_flags;
    uVar1 = v_lam_purge_flags;
    uVar3 = v_lam_purge_flags;
    v_lam_purge_flags = uVar3 & 0xffbf | (uVar1 & 1) << 6;
  }
  return;
}


/* ---- disassembly ----
0cdb90  jnb 0xfd36.0x0,0x0cdc16
0cdb94  movb RL4,0x226f
0cdb98  cmpb RL4,#0x0
0cdb9a  jmpr cc_NE,0x0cdbd0
0cdb9c  jb 0xfd72.0x8,0x0cdbcc
0cdba0  jb 0xfd50.0x8,0x0cdbcc
0cdba4  jb 0xfd52.0x4,0x0cdbcc
0cdba8  jb 0xfd8c.0x4,0x0cdbcc
0cdbac  jb 0xfd78.0xb,0x0cdbcc
0cdbb0  jb 0xfdf4.0xd,0x0cdbcc
0cdbb4  mov r4,0xc946
0cdbb8  jb r4.0x4,0x0cdbcc
0cdbbc  jb 0xfd72.0x9,0x0cdbcc
0cdbc0  jb 0xfd0e.0xf,0x0cdbcc
0cdbc4  jb 0xfd56.0x3,0x0cdbcc
0cdbc8  jnb 0xfd56.0x5,0x0cdbd0
0cdbcc  LAB_0cdbcc: bset 0xfdb4.0x5
0cdbce  jmpr cc_UC,0x0cdc12
0cdbd0  LAB_0cdbd0: jb 0xfd4a.0x3,0x0cdc12
0cdbd4  jb 0xfdf6.0x9,0x0cdc04
0cdbd8  jb 0xfd88.0xe,0x0cdc04
0cdbdc  jb 0xfdf8.0x6,0x0cdc04
0cdbe0  jb 0xfdf8.0x7,0x0cdc04
0cdbe4  jb 0xfd5e.0xb,0x0cdc04
0cdbe8  jb 0xfd5e.0xc,0x0cdc04
0cdbec  jb 0xfdf8.0x3,0x0cdc04
0cdbf0  jb 0xfdf8.0x2,0x0cdc04
0cdbf4  jb 0xfd5e.0x7,0x0cdc04
0cdbf8  jb 0xfd5e.0x6,0x0cdc04
0cdbfc  jb 0xfd5c.0x9,0x0cdc04
0cdc00  jb 0xfd4a.0xd,0x0cdc10
0cdc04  LAB_0cdc04: movb RL4,0x226f
0cdc08  cmpb RL4,#0x0
0cdc0a  jmpr cc_NE,0x0cdc10
0cdc0c  bset 0xfdb4.0x5
0cdc0e  jmpr cc_UC,0x0cdc12
0cdc10  LAB_0cdc10: bclr 0xfdb4.0x5
0cdc12  LAB_0cdc12: bmov 0xfdb4.0x6,0xfdb4.0x0
0cdc16  LAB_0cdc16: rets
*/
