// lam_diag_inhibit_a_upd @ 0ce87c  (48 bytes)

/* Called by lam_task_1e_diag_trim (0c49ce): updates upstream O2 heater/Ri diag inhibit 0xFD5E.2
   during 0xFD30.15 */

void lam_diag_inhibit_a_upd(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = v_sens_pwr_flags;
    if (((((uVar1 & 8) != 0) || (uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) != 0)) ||
        (uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) != 0)) ||
       ((uVar1 = v_mon_state_flags, (uVar1 & 0x100) != 0 ||
        (uVar1 = v_can_rx_flags_a, (uVar1 & 0x10) != 0)))) {
      uVar1 = v_vid_o2_flags;
      if (((uVar1 & 0x4000) == 0) && (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x200) == 0)) {
        uVar1 = v_obd_lam_psp_flags;
        v_obd_lam_psp_flags = uVar1 & 0xfffb;
        return;
      }
      uVar1 = v_obd_lam_psp_flags;
      v_obd_lam_psp_flags = uVar1 | 4;
      return;
    }
    uVar1 = v_obd_lam_psp_flags;
    v_obd_lam_psp_flags = uVar1 & 0xfffb;
  }
  return;
}


/* ---- disassembly ----
0ce87c  jnb 0xfd30.0xf,0x0ce8aa
0ce880  jb 0xfd86.0x3,0x0ce898
0ce884  jb 0xfd50.0x8,0x0ce898
0ce888  jb 0xfd52.0x4,0x0ce898
0ce88c  jb 0xfd5a.0x8,0x0ce898
0ce890  mov r4,0xc946
0ce894  jnb r4.0x4,0x0ce8a8
0ce898  LAB_0ce898: jb 0xfd88.0xe,0x0ce8a0
0ce89c  jnb 0xfdf6.0x9,0x0ce8a4
0ce8a0  LAB_0ce8a0: bset 0xfd5e.0x2
0ce8a2  rets
0ce8a4  LAB_0ce8a4: bclr 0xfd5e.0x2
0ce8a6  rets
0ce8a8  LAB_0ce8a8: bclr 0xfd5e.0x2
0ce8aa  LAB_0ce8aa: rets
*/
