// sys_powerdown_reset @ 0d4ef4  (174 bytes)

/* WARNING: Removing unreachable block (ram,0x0d4f74) */
/* WARNING: Removing unreachable block (ram,0x0d4f8a) */
/* power-down: requests WDM shutdown (09a2be), calls 097aea, if !0xCE0C.0 copies 0x7011F..0x70122 to
   0xE776/0xE778 and calls nvm_blk_write (0e0022), calls nvm_calram_writeback (09b334), waits ~1.87
   ms then SRST */

void sys_powerdown_reset(void)

{
  if (DAT_00cbd4 != '\0') {
    v_afterrun_tmr = 1;
    return;
  }
  sys_wdm_shutdown_req();
  if ((v_wdm_shutdown_state != 2) && (v_wdm_shutdown_state != 3)) {
    v_afterrun_tmr = 1;
    v_sys_flags = v_sys_flags | 0x100;
    return;
  }
  sys_hw_shutdown();
  if ((v_sys_mode & 1) == 0) {
    v_nvm_reset_mask_a =
         CONCAT11(c_nvm_pwrdown_reset_mask._1_1_,(undefined1)c_nvm_pwrdown_reset_mask);
    v_nvm_reset_mask_b =
         CONCAT11(c_nvm_pwrdown_reset_mask_b2._1_1_,(undefined1)c_nvm_pwrdown_reset_mask_b2);
    nvm_blk_write(0x2dce,0x24,0x53ac);
  }
  nvm_calram_writeback();
  sys_hw_resume();
  __atomic(3);
  do {
    __service_watchdog();
  } while( true );
}


/* ---- disassembly ----
0d4ef4  movb RL1,0xcbd4
0d4ef8  jmpa cc_NE,0x0d4f9a
0d4efc  calls 0x09a2be
0d4f00  mov r12,0xf3b2
0d4f04  cmp r12,#0x2
0d4f06  jmpr cc_EQ,0x0d4f0e
0d4f08  cmp r12,#0x3
0d4f0a  jmpa cc_NE,0x0d4f90
0d4f0e  LAB_0d4f0e: calls 0x097aea
0d4f12  movb RL1,0xce0c
0d4f16  jb r1.0x0,0x0d4f4e
0d4f1a  movbz r12,0x11f
0d4f1e  mov 0xe776,r12
0d4f22  movbz r13,0x120
0d4f26  shl r13,#0x8
0d4f28  or 0xe776,r13
0d4f2c  movbz r12,0x121
0d4f30  mov 0xe778,r12
0d4f34  movbz r13,0x122
0d4f38  shl r13,#0x8
0d4f3a  or 0xe778,r13
0d4f3e  mov r12,#0x2dce
0d4f42  mov r13,#0x24
0d4f46  mov r14,#0x53ac
0d4f4a  calls 0x0e0022
0d4f4e  LAB_0d4f4e: calls 0x09b334
0d4f52  calls 0x097ada
0d4f56  bclr 0xfd06.0x7
0d4f58  atomic #0x3
0d4f5a  mov r12,0xfd06
0d4f5e  extp 0x2, #0x1
0d4f62  mov 0x2000,r12
0d4f66  mov r12,0xfe52
0d4f6a  mov r13,0xfe52
0d4f6e  sub r13,r12
0d4f70  cmp r13,#0x753
0d4f74  jmpr cc_UGT,0x0d4f8a
0d4f76  LAB_0d4f76: mov 0xffae,#0xea01
0d4f7a  srvwdt
0d4f7e  mov r13,0xfe52
0d4f82  sub r13,r12
0d4f84  cmp r13,#0x753
0d4f88  jmpr cc_ULE,0x0d4f76
0d4f8a  LAB_0d4f8a: srst
0d4f8e  rets
0d4f90  LAB_0d4f90: mov r12,#0x1
0d4f92  mov 0xf628,r12
0d4f96  bset 0xfd96.0x8
0d4f98  rets
0d4f9a  LAB_0d4f9a: mov r12,#0x1
0d4f9c  mov 0xf628,r12
0d4fa0  rets
*/
