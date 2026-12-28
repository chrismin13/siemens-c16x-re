// sys_egas_reset_latch_clr @ 0ce2d6  (18 bytes)

/* called by obd_dtc_clear/sys_pwr_hook_stall/kl15_off: clears warm-reset E-gas limp latch 0xFD66.4
   and pair 0xE7EC/0xE7EE */

void sys_egas_reset_latch_clr(void)

{
  v_ped_start_cat_flags = v_ped_start_cat_flags & 0xffef;
  sys_pair16_write(0xe7ec,0xe7ee,0);
  return;
}


/* ---- disassembly ----
0ce2d6  bclr 0xfd66.0x4
0ce2d8  mov r12,#0xe7ec
0ce2dc  mov r13,#0xe7ee
0ce2e0  mov r14,#0x0
0ce2e2  calls 0x099a4c
0ce2e6  rets
*/
