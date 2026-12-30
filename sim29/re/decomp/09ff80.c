// obd_inh_ac_press_diag @ 09ff80  (22 bytes)

/* Inhibit helper (0a4d32): when running & c_ac_tq_mode==1, copies VREF fault 0xFD86.12 into A/C
   pressure diag inhibit 0xFD22.2 */

void obd_inh_ac_press_diag(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fdaa;
  if ((((uVar2 & 0x4000) != 0) && (uVar2 = v_diag_hist_flags, (uVar2 & 1) != 0)) &&
     (c_ac_tq_mode == '\x01')) {
    uVar1 = v_mon_flags_fd22;
    uVar3 = v_sens_pwr_flags;
    uVar2 = v_mon_flags_fd22;
    v_mon_flags_fd22 = uVar2 & 0xfffb | ((uVar3 & 0x1000) >> 0xc) << 2;
  }
  return;
}


/* ---- disassembly ----
09ff80  jnb 0xfdaa.0xe,0x09ff94
09ff84  jnb 0xfdf2.0x0,0x09ff94
09ff88  movb RL4,0x2225
09ff8c  cmpb RL4,#0x1
09ff8e  jmpr cc_NE,0x09ff94
09ff90  bmov 0xfd22.0x2,0xfd86.0xc
09ff94  LAB_09ff94: rets
*/
