// kwp_bootloader_jump @ 0a26a6  (40 bytes)

/* Bootloader entry helper (0a214e): stops S3 timer, calls sys_hw_shutdown (0e99de),
   sys_cold_counters_reset (0e99e8), sys_warm_reset_init (0e9a18), sets 0xFD06.4 & jumps via 0df536
    */

void kwp_bootloader_jump(void)

{
  ushort uVar1;
  
  DAT_00f818 = 0;
  sys_hw_shutdown();
  sys_cold_counters_reset();
  sys_warm_reset_init();
  uVar1 = v_kwp_flags;
  v_kwp_flags = uVar1 | 0x10;
  sys_call_far_r4r5();
  return;
}


/* ---- disassembly ----
0a26a6  mov 0xf818,0xff1c
0a26aa  calls 0x0e9a18
0a26ae  calls 0x0e99de
0a26b2  calls 0x0e99e8
0a26b6  bset 0xfd06.0x4
0a26b8  extp 0x0, #0x1
0a26bc  mov r4,0x202
0a26c0  extp 0x0, #0x1
0a26c4  mov r5,0x204
0a26c8  calls 0x0df536
0a26cc  rets
*/
