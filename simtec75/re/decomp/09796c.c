// sys_main @ 09796c  (366 bytes)

/* WARNING: Removing unreachable block (ram,0x097a5e) */
/* WARNING: Removing unreachable block (ram,0x097a66) */
/* WARNING: Removing unreachable block (ram,0x097a86) */
/* WARNING: Removing unreachable block (ram,0x097a84) */
/* WARNING: Removing unreachable block (ram,0x097a96) */
/* WARNING: Removing unreachable block (ram,0x097ab6) */
/* WARNING: Removing unreachable block (ram,0x097ab4) */
/* WARNING: Removing unreachable block (ram,0x097ac6) */
/* C main, entered from boot block via entry table 0x90410[0]: stack fill patterns, HW init
   sequence, enable ints, wait KL15, warm/cold start check (E7F4/E7F6), start tick, sync to first
   tick, queue tasks 0x22 and 0x1B (app init), CC60=20, call sys_scheduler (never returns) */

void sys_main(void)

{
  ushort uVar1;
  
  uVar1 = SP;
  do {
    uVar1 = uVar1 - 2;
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0x7d7f;
  } while (uVar1 != 0xf220);
  do {
    register0x0000 = (BADSPACEBASE *)((short)register0x0000 + -2);
    *(undefined2 *)((uint3)((ushort)register0x0000 & 0x3fff) + 0x70000) = 0x7f7d;
  } while ((undefined1 *)register0x0000 != (undefined1 *)0xe012);
  sys_memcfg_probe();
  nvm_calram_init();
  can_api_init();
  io_port_init();
  sys_starter_boot_init();
  sys_timer_init();
  io_kl15_init();
  io_adc_init();
  io_adc_lin_tab_init();
  io_spi_stop();
  io_spi_init();
  sys_stub_init();
  knk_spi_init();
  io_pump_test_irq_init();
  sys_tick_init();
  PSW = PSW | 0x800;
  io_kl15_wait_boot();
  sys_wdm_spi_err_check();
  if (((PSW & 0x40) != 0) || (sys_rstcnt_a_check(), (PSW & 0x40) != 0)) {
    sys_rstcnt_clear_all();
  }
  can2_init();
  io_dig_inputs_sample();
  nvm_app_restore_all();
  io_odrvA_init();
  io_odrvB_init();
  crk_capture_stop();
  ign_hw_off();
  v_ign_dwell_factor = 0x9fff;
  inj_hw_off();
  DAT_00f6ae = 0xffff;
  sys_pair16_check(0xe7f4,0xe7f6);
  if ((PSW & 0x40) == 0) {
    v_sys_flags2 = v_sys_flags2 | 2;
  }
  else {
    sys_pair16_write(0xe7f4,0xe7f6,0x56a9);
    sys_init_e7e0();
  }
  knk_window_off();
  io_cc10_capture_init();
  drv_vss_capture_init(4);
  io_pwm_init();
  v_sched_evt_enable = v_sched_evt_enable | 0x2080;
  can2_nm_cmd(0);
  v_sched_evt_enable = v_sched_evt_enable | 0x1800;
  sys_sched_div_init();
  diag_sec_boot_lock();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* ---- disassembly ----
09796c  mov r2,0xfe12
097970  mov r3,#0x7d7f
097974  LAB_097974: mov [-r2],r3
097976  cmp r2,#0xf220
09797a  jmpr cc_NE,0x097974
09797c  mov r2,r0
09797e  mov r3,#0x7f7d
097982  LAB_097982: mov [-r2],r3
097984  cmp r2,#0xe012
097988  jmpr cc_NE,0x097982
09798a  calls 0x097bcc
09798e  calls 0x09b318
097992  calls 0x0981a4
097996  calls 0x0963b8
09799a  calls 0x0ce338
09799e  calls 0x096566
0979a2  calls 0x0941e8
0979a6  calls 0x094000
0979aa  calls 0x0943e2
0979ae  calls 0x0964b4
0979b2  calls 0x096494
0979b6  calls 0x097f1c
0979ba  calls 0x09b112
0979be  calls 0x09c5f0
0979c2  calls 0x096538
0979c6  bset 0xff10.0xb
0979c8  calls 0x09428a
0979cc  calls 0x099b1c
0979d0  jb 0xff10.0x6,0x0979dc
0979d4  calls 0x099b34
0979d8  jnb 0xff10.0x6,0x0979e0
0979dc  LAB_0979dc: calls 0x099b5c
0979e0  LAB_0979e0: calls 0x09b75c
0979e4  calls 0x096252
0979e8  calls 0x0dcc36
0979ec  calls 0x094404
0979f0  calls 0x094ff2
0979f4  calls 0x094396
0979f8  calls 0x095c94
0979fc  mov r12,#0x9fff
097a00  mov 0xf6ea,r12
097a04  calls 0x095f7e
097a08  mov 0xf6ae,0xff1e
097a0c  mov r12,#0xe7f4
097a10  mov r13,#0xe7f6
097a14  calls 0x099a56
097a18  jnb 0xff10.0x6,0x097a32
097a1c  mov r12,#0xe7f4
097a20  mov r13,#0xe7f6
097a24  mov r14,#0x56a9
097a28  calls 0x099a4c
097a2c  calls 0x095ffe
097a30  jmpr cc_UC,0x097a34
097a32  LAB_097a32: bset 0xfd98.0x1
097a34  LAB_097a34: calls 0x09b0d8
097a38  calls 0x095be0
097a3c  mov r12,#0x4
097a3e  calls 0x09b06a
097a42  calls 0x097c86
097a46  bset 0xfdf6.0xd
097a48  bset 0xfdf6.0x7
097a4a  mov r12,#0x0
097a4c  calls 0x09bf90
097a50  bset 0xfdf6.0xc
097a52  bset 0xfdf6.0xb
097a54  calls 0x097918
097a58  calls 0x0df9d2
097a5c  bclr 0xfd96.0xd
097a5e  jb 0xfd96.0xd,0x097a66
097a62  LAB_097a62: jnb 0xfd96.0xd,0x097a62
097a66  LAB_097a66: movb RL1,#0x22
097a6a  movbz r12,0xce0e
097a6e  movb [r12+#0xce13],RL1
097a72  movb RL2,0xce0e
097a76  addb RL2,#0x1
097a78  andb RL2,#0x3f
097a7c  movb 0xce0e,RL2
097a80  cmpb RL2,0xce0d
097a84  jmpr cc_NE,0x097a96
097a86  bset 0xfd96.0xa
097a88  movb RL3,0xce0d
097a8c  addb RL3,#0x1
097a8e  andb RL3,#0x3f
097a92  movb 0xce0d,RL3
097a96  LAB_097a96: movb RL1,#0x1b
097a9a  movbz r12,0xce0e
097a9e  movb [r12+#0xce13],RL1
097aa2  movb RL2,0xce0e
097aa6  addb RL2,#0x1
097aa8  andb RL2,#0x3f
097aac  movb 0xce0e,RL2
097ab0  cmpb RL2,0xce0d
097ab4  jmpr cc_NE,0x097ac6
097ab6  bset 0xfd96.0xa
097ab8  movb RL3,0xce0d
097abc  addb RL3,#0x1
097abe  andb RL3,#0x3f
097ac2  movb 0xce0d,RL3
097ac6  LAB_097ac6: movb RL1,#0x14
097aca  movb 0xcc60,RL1
097ace  movb RL2,#0x8
097ad0  orb 0xce0c,RL2
097ad4  calls 0x096668
097ad8  rets
*/
