// sys_main @ 0e9882  (308 bytes)

/* Boot-table entry 0x90200 (application C main): checks cal-RAM/dev signature 0xC051/0xC052
   (0xA5->0xFD96.9), initializes
   timers/tick/ADC/SPI/CAN/ports/WDM/ign/inj/crk/PWM/CC17/CC28/CC3/CC14, enables IEN, waits KL15 &
   first 5 ms tick, enters sys_scheduler 09a92c (S75 09796c) */

void sys_main(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  
  uVar2 = DAT_00fd96;
  DAT_00fd96 = uVar2 | 0x400;
  sys_pair8_check(0xc051,0xc052);
  uVar2 = PSW;
  if ((uVar2 & 0x40) == 0) {
    cVar1 = v_calram_sig;
    if (cVar1 == -0x5b) {
      uVar2 = DAT_00fd96;
      DAT_00fd96 = uVar2 | 0x200;
    }
    else {
      cVar1 = v_calram_sig;
      if (cVar1 != 'i') {
        uVar2 = DAT_00c0b6;
        DAT_00c0b6 = uVar2 | 4;
        uVar2 = DAT_00c0b8;
        DAT_00c0b8 = uVar2 | 4;
      }
    }
  }
  else {
    uVar2 = DAT_00c0b6;
    DAT_00c0b6 = uVar2 | 4;
    uVar2 = DAT_00c0b8;
    DAT_00c0b8 = uVar2 | 4;
  }
  uVar2 = DAT_00fd96;
  if ((uVar2 & 0x200) == 0) {
    DAT_00f4f7 = 0;
  }
  else {
    DAT_00f4f7 = 3;
    nvm_cal_flash_to_ram();
    nvm_cal_tail_to_ram();
    nvm_vid_ram_clear();
    can2_init();
  }
  sys_timer_init();
  io_kl15_init();
  sys_tick_init();
  io_adc_init();
  io_adc_lin_tab_init();
  io_spi_init();
  io_dig_inputs_sample();
  can_api_init();
  uVar2 = PSW;
  PSW = uVar2 | 0x800;
  DAT_00f564 = 0xc;
  DAT_00f565 = 0x30;
  io_port_init();
  io_kl15_wait_boot();
  io_adc_mux_prime();
  io_p2_10_output_sync();
  crk_boot_running_detect();
  sys_app_boot_init();
  uVar2 = DAT_00fd0a;
  if ((uVar2 & 0x80) == 0) {
    sVar3 = v_boot_cnt_32;
    v_boot_cnt_32 = sVar3 + 1;
    sVar4 = DAT_00c382;
    DAT_00c382 = (sVar4 + 1) - (ushort)(sVar3 != -1);
  }
  else {
    sVar3 = v_run_reset_cnt;
    v_run_reset_cnt = sVar3 + 1;
  }
  sys_rst_reason_eval();
  sys_wdm_init();
  uVar2 = v_crc_flags;
  v_crc_flags = uVar2 | 0x1084;
  inj_hw_off();
  inj_hw_init();
  ign_coil_fault_decay(0x80);
  ign_hw_off();
  ign_hw_init();
  ign_coil_adc_peak_reset();
  knk_window_hw_init();
  crk_capture_init();
  io_cc17_vss_init();
  io_pwm_init();
  io_odrv_diag_init();
  io_safety_pin_boot_init();
  io_cc3_alt_mon_init();
  io_cc28_app1_init();
  io_cc14_capture_init();
  uVar2 = v_sched_evt_en;
  v_sched_evt_en = uVar2 | 0x1000;
  ign_coil_diag_init();
  uVar2 = DAT_00fd96;
  if ((uVar2 & 0x200) != 0) {
    uVar2 = v_sched_evt_en;
    v_sched_evt_en = uVar2 | 0x10;
    can2_nm_cmd(0);
    uVar2 = v_sched_evt_en;
    v_sched_evt_en = uVar2 | 0x100;
  }
  sys_sched_init();
  uVar2 = DAT_00fd96;
  DAT_00fd96 = uVar2 | 0x800;
  io_ubatt_timer_init();
  uVar2 = DAT_00fd96;
  DAT_00fd96 = uVar2 & 0xffef;
  do {
    uVar2 = DAT_00fd96;
  } while ((uVar2 & 0x10) == 0);
  sys_scheduler();
  return;
}


/* ---- disassembly ----
0e9882  bset 0xfd96.0xa
0e9884  mov r12,#0xc051
0e9888  mov r13,#0xc052
0e988c  calls 0x09acd8
0e9890  jb 0xff10.0x6,0x0e98b8
0e9894  movb RL4,0xc051
0e9898  cmpb RL4,#0xa5
0e989c  jmpr cc_NE,0x0e98a2
0e989e  bset 0xfd96.0x9
0e98a0  jmpr cc_UC,0x0e98c2
0e98a2  LAB_0e98a2: movb RL4,0xc051
0e98a6  cmpb RL4,#0x69
0e98aa  jmpr cc_EQ,0x0e98c2
0e98ac  mov r4,#0x4
0e98ae  or 0xc0b6,r4
0e98b2  or 0xc0b8,r4
0e98b6  jmpr cc_UC,0x0e98c2
0e98b8  LAB_0e98b8: mov r4,#0x4
0e98ba  or 0xc0b6,r4
0e98be  or 0xc0b8,r4
0e98c2  LAB_0e98c2: jnb 0xfd96.0x9,0x0e98de
0e98c6  movb RL4,#0x3
0e98c8  movb 0xf4f7,RL4
0e98cc  calls 0x099a8a
0e98d0  calls 0x099acc
0e98d4  calls 0x099a68
0e98d8  calls 0x0e31fe
0e98dc  jmpr cc_UC,0x0e98e2
0e98de  LAB_0e98de: movb 0xf4f7,0xff1c
0e98e2  LAB_0e98e2: calls 0x0e87b2
0e98e6  calls 0x0e88c4
0e98ea  calls 0x0e8794
0e98ee  calls 0x0e302a
0e98f2  calls 0x0e6a48
0e98f6  calls 0x0e8764
0e98fa  calls 0x0e68ea
0e98fe  calls 0x0e41a8
0e9902  bset 0xff10.0xb
0e9904  movb RL4,#0xc
0e9906  movb 0xf564,RL4
0e990a  movb RL5,#0x30
0e990e  movb 0xf565,RL5
0e9912  calls 0x0e69c4
0e9916  calls 0x0e699e
0e991a  calls 0x0e3084
0e991e  calls 0x0e8782
0e9922  calls 0x0e8692
0e9926  calls 0x0ddf18
0e992a  jnb 0xfd0a.0x7,0x0e9934
0e992e  sub 0xe778,0xff1e
0e9932  jmpr cc_UC,0x0e993c
0e9934  LAB_0e9934: sub 0xc380,0xff1e
0e9938  subc 0xc382,0xff1e
0e993c  LAB_0e993c: calls 0x09a2ae
0e9940  calls 0x0e787e
0e9944  mov r4,#0x1084
0e9948  or 0xc088,r4
0e994c  calls 0x0e6634
0e9950  calls 0x0e6586
0e9954  mov r12,#0x80
0e9958  calls 0x0e6340
0e995c  calls 0x0e621e
0e9960  calls 0x0e61d6
0e9964  calls 0x0e638a
0e9968  calls 0x0e6896
0e996c  calls 0x0e5dcc
0e9970  calls 0x0e8a9c
0e9974  calls 0x0e839c
0e9978  calls 0x0e5ff0
0e997c  calls 0x0e6fb0
0e9980  calls 0x0e319c
0e9984  calls 0x0e82aa
0e9988  calls 0x0e31e0
0e998c  bset 0xfd02.0xc
0e998e  calls 0x0e639c
0e9992  jnb 0xfd96.0x9,0x0e99a0
0e9996  bset 0xfd02.0x4
0e9998  mov r12,#0x0
0e999a  calls 0x0e3b28
0e999e  bset 0xfd02.0x8
0e99a0  LAB_0e99a0: calls 0x09a6ba
0e99a4  bset 0xfd96.0xb
0e99a6  calls 0x0e89d0
0e99aa  bclr 0xfd96.0x4
0e99ac  LAB_0e99ac: jnb 0xfd96.0x4,0x0e99ac
0e99b0  calls 0x09a92c
0e99b4  rets
*/
