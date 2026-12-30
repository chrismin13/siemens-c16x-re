// lam_o2_down_inhibit_100ms @ 0cef58  (158 bytes)

/* Task 0x27 (100 ms): sets/clears downstream O2 response diag inhibit bit 0xCFCE.7 from 30
   engine/sensor/O2/misfire/injector fault flags */

void lam_o2_down_inhibit_100ms(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((((((uVar1 & 0x8000) != 0) && (uVar1 = DAT_00fd78, (uVar1 & 0x800) == 0)) &&
       (uVar1 = v_sys_cfg_flags, (uVar1 & 0x2000) == 0)) &&
      (((uVar1 = DAT_00fd72, (uVar1 & 0x100) == 0 && (uVar1 = v_cam_flags_a, (uVar1 & 0x4000) == 0))
       && ((uVar1 = DAT_00fd72, (uVar1 & 0x200) == 0 &&
           ((uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) == 0 &&
            (uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) == 0)))))))) &&
     (((uVar1 = v_mon_flags_fd2c, (uVar1 & 0x40) == 0 &&
       (((uVar1 = v_sys_cfg_flags, (uVar1 & 0x80) == 0 &&
         (uVar1 = v_vss_tc_flags, (uVar1 & 0x10) == 0)) &&
        (uVar1 = v_thr_misf_flags, (uVar1 & 0x8000) == 0)))) &&
      (((uVar1 = v_misf_flags_b, (uVar1 & 8) == 0 && (uVar1 = v_misf_flags_b, (uVar1 & 0x20) == 0))
       && (uVar1 = v_can_rx_flags_a, (uVar1 & 0x10) == 0)))))) {
    uVar1 = v_inj_cut_flags;
    if ((((((uVar1 & 0x100) == 0) && (uVar1 = v_inj_cut_flags, (uVar1 & 0x200) == 0)) &&
         ((uVar1 = v_inj_cut_flags, (uVar1 & 0x400) == 0 &&
          ((((uVar1 = v_inj_cut_flags, (uVar1 & 0x800) == 0 &&
             (uVar1 = v_mon_flags_fd5c, (uVar1 & 0x200) == 0)) &&
            (uVar1 = v_vid_o2_flags, (uVar1 & 0x100) == 0)) &&
           ((uVar1 = DAT_00fdf8, (uVar1 & 0x40) == 0 && (uVar1 = DAT_00fdf8, (uVar1 & 0x80) == 0))))
          )))) && ((uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x800) == 0 &&
                   ((uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x1000) == 0 &&
                    (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x400) == 0)))))) &&
       (((uVar1 = DAT_00fdf8, (uVar1 & 8) == 0 &&
         (((uVar1 = v_vid_o2_flags, (uVar1 & 0x4000) == 0 &&
           (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x200) == 0)) &&
          (uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x80) == 0)))) &&
        (uVar1 = DAT_00fdf8, (uVar1 & 4) == 0)))) {
      uVar1 = DAT_00cfce;
      DAT_00cfce = uVar1 & 0xff7f;
      return;
    }
    uVar1 = DAT_00cfce;
    DAT_00cfce = uVar1 | 0x80;
    return;
  }
  uVar1 = DAT_00cfce;
  DAT_00cfce = uVar1 | 0x80;
  return;
}


/* ---- disassembly ----
0cef58  jnb 0xfd30.0xf,0x0cef98
0cef5c  jb 0xfd78.0xb,0x0cef98
0cef60  jb 0xfdf4.0xd,0x0cef98
0cef64  jb 0xfd72.0x8,0x0cef98
0cef68  jb 0xfd40.0xe,0x0cef98
0cef6c  jb 0xfd72.0x9,0x0cef98
0cef70  jb 0xfd52.0x4,0x0cef98
0cef74  jb 0xfd50.0x8,0x0cef98
0cef78  jb 0xfd2c.0x6,0x0cef98
0cef7c  jb 0xfdf4.0x7,0x0cef98
0cef80  jb 0xfd8c.0x4,0x0cef98
0cef84  jb 0xfd0e.0xf,0x0cef98
0cef88  jb 0xfd56.0x3,0x0cef98
0cef8c  jb 0xfd56.0x5,0x0cef98
0cef90  mov r4,0xc946
0cef94  jnb r4.0x4,0x0cefa2
0cef98  LAB_0cef98: mov r4,#0x80
0cef9c  or 0xcfce,r4
0cefa0  rets
0cefa2  LAB_0cefa2: jb 0xfd3e.0x8,0x0cefe2
0cefa6  jb 0xfd3e.0x9,0x0cefe2
0cefaa  jb 0xfd3e.0xa,0x0cefe2
0cefae  jb 0xfd3e.0xb,0x0cefe2
0cefb2  jb 0xfd5c.0x9,0x0cefe2
0cefb6  jb 0xfd88.0x8,0x0cefe2
0cefba  jb 0xfdf8.0x6,0x0cefe2
0cefbe  jb 0xfdf8.0x7,0x0cefe2
0cefc2  jb 0xfd5e.0xb,0x0cefe2
0cefc6  jb 0xfd5e.0xc,0x0cefe2
0cefca  jb 0xfdf6.0xa,0x0cefe2
0cefce  jb 0xfdf8.0x3,0x0cefe2
0cefd2  jb 0xfd88.0xe,0x0cefe2
0cefd6  jb 0xfdf6.0x9,0x0cefe2
0cefda  jb 0xfd5e.0x7,0x0cefe2
0cefde  jnb 0xfdf8.0x2,0x0cefec
0cefe2  LAB_0cefe2: mov r4,#0x80
0cefe6  or 0xcfce,r4
0cefea  rets
0cefec  LAB_0cefec: mov r4,#0xff7f
0ceff0  and 0xcfce,r4
0ceff4  rets
*/
