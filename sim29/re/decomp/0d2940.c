// sys_task_30_10ms_esp_imm @ 0d2940  (64 bytes)

/* Task 0x30 (10 ms Q2 alt/ESP/immo/diag): 09ddba, alt torque 0d7878, 09cb54, ESP gearbox 0d7978,
   0ad5d4, 0d1410, 0ce988, 0c6fe4, immo TX 0b6184, 09d7fa, 09d844, 09c07e, 09ee8e */

void sys_task_30_10ms_esp_imm(void)

{
  undefined2 uVar1;
  
  alt_field_load_10ms();
  tq_alt_load_calc_10ms();
  tq_net_calc_10ms();
  tq_esp_gearbox_10ms();
  diag_io_ctrl_10ms();
  io_main_relay_devctl_10ms();
  lam_o2_down_resp_20ms();
  lam_htr2_task_10ms();
  uVar1 = v_imm_ctrl_flags;
  if (((byte)((ushort)uVar1 >> 8) & 4) == 4) {
    imm_task_10ms_tx();
  }
  ac_press_delta_40ms();
  ac_torque_idx_20ms();
  obd_ubatt_low_inhibit_10ms();
  amb_temp_can_edge_10ms();
  return;
}


/* ---- disassembly ----
0d2940  calls 0x09ddba
0d2944  calls 0x0d7878
0d2948  calls 0x09cb54
0d294c  calls 0x0d7978
0d2950  calls 0x0ad5d4
0d2954  calls 0x0d1410
0d2958  calls 0x0ce988
0d295c  calls 0x0c6fe4
0d2960  movb RL4,#0x0
0d2962  bmov r4.0x0,0xfdec.0xa
0d2966  cmpb RL4,#0x1
0d2968  jmpr cc_NE,0x0d296e
0d296a  calls 0x0b6184
0d296e  LAB_0d296e: calls 0x09d7fa
0d2972  calls 0x09d844
0d2976  calls 0x09c07e
0d297a  calls 0x09ee8e
0d297e  rets
*/
