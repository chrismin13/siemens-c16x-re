// sys_task_27_100ms_ctrl @ 0d29d4  (106 bytes)

/* Task 0x27 (100 ms Q2 idle/tq/cru/immo): idle adapt 0b6fda, tq loss model 0d8d36, cat-heat reserve
   0d81a6, cruise PI 0d1e7e, immo 0b6248, fuel timers 0dc6fa, +16 diag/ctrl calls */

void sys_task_27_100ms_ctrl(void)

{
  char cVar1;
  
  idle_adapt_100ms();
  tq_loss_model();
  mon_limp_rpm_cap_100ms();
  io_fpump_fb_mon_100ms();
  io_fpump_fb_diag_100ms();
  obd_task_100ms_group();
  misf_gear_ect_enable_100ms();
  misf_roughroad_flag_100ms();
  obd_pid03_04_calc_100ms();
  cool_fan_ctrl_100ms();
  lam_o2_down_inhibit_100ms();
  tq_cat_heat_reserve_100ms();
  misf_cut_recover_100ms();
  cru_pi_ctrl_100ms();
  diag_proc_fault_100ms();
  cVar1 = DAT_00d7f6;
  if ((cVar1 != '\0') || (cVar1 = DAT_00d7f7, cVar1 != '\0')) {
    imm_task_100ms_timeout();
  }
  diag_hist_low_fuel_100ms();
  ac_press_diag_100ms();
  ac_press_autodetect_100ms();
  ac_press_sensor_100ms();
  fuel_tc_timers_100ms();
  lam_o2_dn_ready_rst_100ms();
  return;
}


/* ---- disassembly ----
0d29d4  calls 0x0b6fda
0d29d8  calls 0x0d8d36
0d29dc  calls 0x0cd7e6
0d29e0  calls 0x0ac98a
0d29e4  calls 0x0aca88
0d29e8  calls 0x0b03d2
0d29ec  calls 0x0cc4fc
0d29f0  calls 0x0cc570
0d29f4  calls 0x0b1394
0d29f8  calls 0x0a7b84
0d29fc  calls 0x0cef58
0d2a00  calls 0x0d81a6
0d2a04  calls 0x09c026
0d2a08  calls 0x0d1e7e
0d2a0c  calls 0x09f37e
0d2a10  movb RL4,0xd7f6
0d2a14  cmpb RL4,#0x0
0d2a16  jmpr cc_NE,0x0d2a20
0d2a18  movb RL5,0xd7f7
0d2a1c  cmpb RL5,#0x0
0d2a1e  jmpr cc_EQ,0x0d2a24
0d2a20  LAB_0d2a20: calls 0x0b6248
0d2a24  LAB_0d2a24: calls 0x09f63e
0d2a28  calls 0x0a4d32
0d2a2c  calls 0x0a4dec
0d2a30  calls 0x09d750
0d2a34  calls 0x0dc6fa
0d2a38  calls 0x0c682c
0d2a3c  rets
*/
