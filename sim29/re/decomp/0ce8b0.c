// lam_diag_inhibit_b_upd @ 0ce8b0  (36 bytes)

/* Called by lam_task_1f_ctrl_adapt (0c4a30): updates downstream O2 heater/Ri diag inhibit 0xFD5E.3
   during 0xFD30.15 */

void lam_diag_inhibit_b_upd(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = v_sens_pwr_flags;
    if (((((uVar1 & 8) != 0) || (uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) != 0)) ||
        (uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) != 0)) ||
       ((uVar1 = v_mon_state_flags, (uVar1 & 0x100) != 0 ||
        (uVar1 = v_can_rx_flags_a, (uVar1 & 0x10) != 0)))) {
      uVar1 = v_obd_lam_psp_flags;
      v_obd_lam_psp_flags = uVar1 | 8;
      return;
    }
    uVar1 = v_obd_lam_psp_flags;
    v_obd_lam_psp_flags = uVar1 & 0xfff7;
  }
  return;
}


/* ---- disassembly ----
0ce8b0  jnb 0xfd30.0xf,0x0ce8d2
0ce8b4  jb 0xfd86.0x3,0x0ce8cc
0ce8b8  jb 0xfd50.0x8,0x0ce8cc
0ce8bc  jb 0xfd52.0x4,0x0ce8cc
0ce8c0  jb 0xfd5a.0x8,0x0ce8cc
0ce8c4  mov r4,0xc946
0ce8c8  jnb r4.0x4,0x0ce8d0
0ce8cc  LAB_0ce8cc: bset 0xfd5e.0x3
0ce8ce  rets
0ce8d0  LAB_0ce8d0: bclr 0xfd5e.0x3
0ce8d2  LAB_0ce8d2: rets
*/
