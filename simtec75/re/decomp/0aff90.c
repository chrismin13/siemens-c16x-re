// sys_boot_hook_flag @ 0aff90  (12 bytes)

/* CCP (calibration tool protocol): called when a tool asks to unlock an access it does not have
   yet. Sets 0xFD3A.7 and returns the fixed seed 0x54454544 (0a8ca8 at 0a9334) */

undefined4 sys_boot_hook_flag(void)

{
  v_drv_misc_flags = v_drv_misc_flags | 0x80;
  return 0x54454544;
}


/* ---- disassembly ----
0aff90  bset 0xfd3a.0x7
0aff92  mov r4,#0x4544
0aff96  mov r5,#0x5445
0aff9a  rets
*/
