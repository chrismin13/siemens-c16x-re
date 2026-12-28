// sys_hw_shutdown @ 097aea  (226 bytes)

/* WARNING: Removing unreachable block (ram,0x097afc) */
/* WARNING: Removing unreachable block (ram,0x097b28) */
/* WARNING: Removing unreachable block (ram,0x097b4c) */
/* WARNING: Removing unreachable block (ram,0x097b78) */
/* Makes the hardware safe: waits up to 187 ticks for the SPI driver chips, switches all their
   outputs off, interrupts off, then injection, ignition, crank, PWM, SPI, ADC and the clock tick
   off. Through pointer 0x90430; called at power-down (0d4ef4) and before reprogramming (0dfa10) */

void sys_hw_shutdown(void)

{
  do {
  } while ((v_spi_req & 0x2000) != 0);
  v_odrvA_out = 0;
  io_odrvA_init();
  do {
  } while ((v_spi_req & 0x2000) != 0);
  do {
  } while ((v_spi_req & 0x1000) != 0);
  v_odrvB_out = 0;
  io_odrvB_init();
  do {
  } while ((v_spi_req & 0x1000) != 0);
  PSW = PSW & 0xf7ff;
  io_port_init();
  inj_hw_off();
  ign_hw_off();
  crk_capture_stop();
  io_pwm_stop();
  io_cc10_capture_stop();
  drv_vss_capture_stop();
  knk_window_off();
  io_cc23_stop();
  io_pump_test_irq_stop();
  sys_stub_shutdown();
  io_spi_stop();
  io_adc_stop();
  sys_tick_stop();
  can2_nm_cmd(1);
  return;
}


/* ---- disassembly ----
097aea  mov r12,0xfe52
097aee  jnb 0xfdea.0xd,0x097b0e
097af2  mov r13,0xfe52
097af6  sub r13,r12
097af8  cmp r13,#0xbb
097afc  jmpr cc_NC,0x097b0e
097afe  LAB_097afe: jnb 0xfdea.0xd,0x097b0e
097b02  mov r13,0xfe52
097b06  sub r13,r12
097b08  cmp r13,#0xbb
097b0c  jmpr cc_C,0x097afe
097b0e  LAB_097b0e: mov 0xfdca,0xff1c
097b12  calls 0x094404
097b16  mov r12,0xfe52
097b1a  jnb 0xfdea.0xd,0x097b3a
097b1e  mov r13,0xfe52
097b22  sub r13,r12
097b24  cmp r13,#0xbb
097b28  jmpr cc_NC,0x097b3a
097b2a  LAB_097b2a: jnb 0xfdea.0xd,0x097b3a
097b2e  mov r13,0xfe52
097b32  sub r13,r12
097b34  cmp r13,#0xbb
097b38  jmpr cc_C,0x097b2a
097b3a  LAB_097b3a: mov r12,0xfe52
097b3e  jnb 0xfdea.0xc,0x097b5e
097b42  mov r13,0xfe52
097b46  sub r13,r12
097b48  cmp r13,#0xbb
097b4c  jmpr cc_NC,0x097b5e
097b4e  LAB_097b4e: jnb 0xfdea.0xc,0x097b5e
097b52  mov r13,0xfe52
097b56  sub r13,r12
097b58  cmp r13,#0xbb
097b5c  jmpr cc_C,0x097b4e
097b5e  LAB_097b5e: mov 0xfdd0,0xff1c
097b62  calls 0x094ff2
097b66  mov r12,0xfe52
097b6a  jnb 0xfdea.0xc,0x097b8a
097b6e  mov r13,0xfe52
097b72  sub r13,r12
097b74  cmp r13,#0xbb
097b78  jmpr cc_NC,0x097b8a
097b7a  LAB_097b7a: jnb 0xfdea.0xc,0x097b8a
097b7e  mov r13,0xfe52
097b82  sub r13,r12
097b84  cmp r13,#0xbb
097b88  jmpr cc_C,0x097b7a
097b8a  LAB_097b8a: bclr 0xff10.0xb
097b8c  calls 0x0963b8
097b90  calls 0x095f7e
097b94  calls 0x095c94
097b98  calls 0x094396
097b9c  calls 0x097e76
097ba0  calls 0x095bf4
097ba4  calls 0x09b08a
097ba8  calls 0x09b0d8
097bac  calls 0x09b05a
097bb0  calls 0x09c604
097bb4  calls 0x097f1e
097bb8  calls 0x0964b4
097bbc  calls 0x094166
097bc0  calls 0x096558
097bc4  mov r12,#0x1
097bc6  calls 0x09bf90
097bca  rets
*/
