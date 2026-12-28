// diag_ae_save_adaptives @ 0b98a4  (88 bytes)

/* CORRECTS diag_ae_reset_adaptives: tester $AE 40 SAVES the learned values now, it resets nothing.
   The reset masks E776/E778 are set to 0 (= reset nothing) and the present learned values are
   written to flash at once (0e0022), after a 'please wait' answer (NRC 78). Engine stopped. The
   real reset is $3B 41 (0b82d2) */

void diag_ae_save_adaptives(void)

{
  if (((DAT_00fd02 & 4) != 0) && ((DAT_00fd02 & 8) == 0)) {
    sys_wdm_shutdown_req();
    if (v_wdm_shutdown_state == 1) {
      DAT_00fd02 = DAT_00fd02 | 0x40;
      return;
    }
    DAT_00fd16 = DAT_00fd16 | 2;
    PSW = PSW & 0xf7ff;
    io_adc_stop();
    v_nvm_reset_mask_a = 0;
    v_nvm_reset_mask_b = 0;
    nvm_blk_write(0x2dce,0x24,0);
    sys_hw_resume();
    DAT_00fd02 = DAT_00fd02 & 0xfff3;
    return;
  }
  DAT_00fd02 = DAT_00fd02 & 0xfff7 | 4;
  v_diag_nrc = 0x78;
  DAT_00f424 = DAT_00f424 + 4;
  return;
}


/* ---- disassembly ----
0b98a4  jnb 0xfd02.0x2,0x0b98e4
0b98a8  jb 0xfd02.0x3,0x0b98e4
0b98ac  calls 0x09a2be
0b98b0  mov r12,0xf3b2
0b98b4  cmp r12,#0x1
0b98b6  jmpr cc_NE,0x0b98bc
0b98b8  bset 0xfd02.0x6
0b98ba  rets
0b98bc  LAB_0b98bc: bset 0xfd16.0x1
0b98be  bclr 0xff10.0xb
0b98c0  calls 0x094166
0b98c4  mov 0xe776,0xff1c
0b98c8  mov 0xe778,0xff1c
0b98cc  mov r12,#0x2dce
0b98d0  mov r13,#0x24
0b98d4  mov r14,#0x0
0b98d6  calls 0x0e0022
0b98da  calls 0x097ada
0b98de  bclr 0xfd02.0x2
0b98e0  bclr 0xfd02.0x3
0b98e2  rets
0b98e4  LAB_0b98e4: bset 0xfd02.0x2
0b98e6  bclr 0xfd02.0x3
0b98e8  movb RL1,#0x78
0b98ec  movb 0xf435,RL1
0b98f0  mov r12,0xf424
0b98f4  add r12,#0x4
0b98f6  mov 0xf424,r12
0b98fa  rets
*/
